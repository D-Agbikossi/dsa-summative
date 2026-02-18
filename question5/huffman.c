#include "huffman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_BITS 32
#define COMPRESSED_FILE HUFFMAN_COMPRESSED_FILE
#define DECOMPRESSED_FILE HUFFMAN_DECOMPRESSED_FILE

typedef struct Node {
    unsigned char ch;
    int freq;
    struct Node* left;
    struct Node* right;
} Node;

typedef struct {
    int freq[MAX_CHARS];
    char code[MAX_CHARS][MAX_BITS];
    int code_len[MAX_CHARS];
    Node* root;
} Huffman;

static Huffman h;
#define HEAP_CAP 512
static Node* heap[HEAP_CAP];
static int heap_size;

static Node* make_leaf(unsigned char ch, int freq) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) return NULL;
    n->ch = ch;
    n->freq = freq;
    n->left = n->right = NULL;
    return n;
}

static Node* make_internal(int freq, Node* left, Node* right) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) return NULL;
    n->ch = 0;
    n->freq = freq;
    n->left = left;
    n->right = right;
    return n;
}

static void heap_insert(Node* n) {
    int i = heap_size++;
    heap[i] = n;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p]->freq <= heap[i]->freq) break;
        Node* t = heap[p]; heap[p] = heap[i]; heap[i] = t;
        i = p;
    }
}

static Node* heap_extract(void) {
    if (heap_size == 0) return NULL;
    Node* min = heap[0];
    heap[0] = heap[--heap_size];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, smallest = i;
        if (l < heap_size && heap[l]->freq < heap[smallest]->freq) smallest = l;
        if (r < heap_size && heap[r]->freq < heap[smallest]->freq) smallest = r;
        if (smallest == i) break;
        Node* t = heap[i]; heap[i] = heap[smallest]; heap[smallest] = t;
        i = smallest;
    }
    return min;
}

static Node* build_tree(void) {
    heap_size = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (h.freq[i] > 0)
            heap_insert(make_leaf((unsigned char)i, h.freq[i]));
    }
    if (heap_size == 0) return NULL;
    if (heap_size == 1) return heap_extract();
    while (heap_size > 1) {
        Node* a = heap_extract();
        Node* b = heap_extract();
        heap_insert(make_internal(a->freq + b->freq, a, b));
    }
    return heap_extract();
}

static void gen_codes(Node* n, char* path, int len) {
    if (!n) return;
    if (!n->left && !n->right) {
        for (int i = 0; i < len; i++) h.code[n->ch][i] = path[i];
        h.code_len[n->ch] = len;
        return;
    }
    if (n->left) {
        path[len] = '0';
        gen_codes(n->left, path, len + 1);
    }
    if (n->right) {
        path[len] = '1';
        gen_codes(n->right, path, len + 1);
    }
}

static void free_tree(Node* n) {
    if (!n) return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

int huffman_compress(const char* input_path) {
    FILE* f = fopen(input_path, "rb");
    if (!f) {
        printf("Error: Cannot open %s\n", input_path);
        return -1;
    }
    memset(h.freq, 0, sizeof(h.freq));
    int c;
    long orig_size = 0;
    while ((c = fgetc(f)) != EOF) {
        h.freq[c & 0xFF]++;
        orig_size++;
    }
    fclose(f);

    h.root = build_tree();
    if (!h.root) {
        printf("Error: Empty file or build failed\n");
        return -1;
    }
    char path[MAX_BITS];
    memset(h.code_len, 0, sizeof(h.code_len));
    gen_codes(h.root, path, 0);

    FILE* out = fopen(COMPRESSED_FILE, "wb");
    if (!out) {
        printf("Error: Cannot create %s\n", COMPRESSED_FILE);
        free_tree(h.root);
        return -1;
    }
    fwrite(h.freq, sizeof(h.freq[0]), MAX_CHARS, out);
    fwrite(&orig_size, sizeof(orig_size), 1, out);

    f = fopen(input_path, "rb");
    unsigned char buf = 0;
    int bits = 0;
    while ((c = fgetc(f)) != EOF) {
        unsigned char ch = (unsigned char)c;
        for (int i = 0; i < h.code_len[ch]; i++) {
            buf = (buf << 1) | (h.code[ch][i] == '1');
            bits++;
            if (bits == 8) {
                fputc(buf, out);
                buf = 0;
                bits = 0;
            }
        }
    }
    if (bits > 0) {
        buf <<= (8 - bits);
        fputc(buf, out);
    }
    long comp_size = ftell(out);
    fclose(f);
    fclose(out);
    free_tree(h.root);

    printf("Original size: %ld bytes\n", orig_size);
    printf("Compressed size: %ld bytes\n", comp_size);
    return 0;
}

int huffman_decompress(void) {
    FILE* f = fopen(COMPRESSED_FILE, "rb");
    if (!f) {
        printf("Error: Cannot open %s\n", COMPRESSED_FILE);
        return -1;
    }
    if (fread(h.freq, sizeof(h.freq[0]), MAX_CHARS, f) != MAX_CHARS) {
        fclose(f);
        printf("Error: Invalid compressed file\n");
        return -1;
    }
    long orig_size = 0;
    if (fread(&orig_size, sizeof(orig_size), 1, f) != 1) {
        fclose(f);
        printf("Error: Invalid compressed file header\n");
        return -1;
    }
    h.root = build_tree();
    if (!h.root) {
        fclose(f);
        printf("Error: Invalid tree\n");
        return -1;
    }

    FILE* out = fopen(DECOMPRESSED_FILE, "wb");
    if (!out) {
        fclose(f);
        free_tree(h.root);
        return -1;
    }

    Node* cur = h.root;
    long decoded = 0;
    int c;
    while (decoded < orig_size && (c = fgetc(f)) != EOF) {
        unsigned char byte = (unsigned char)c;
        for (int b = 0; b < 8 && decoded < orig_size; b++) {
            int bit = (byte >> (7 - b)) & 1;
            if (bit)
                cur = cur->right;
            else
                cur = cur->left;
            if (!cur->left && !cur->right) {
                fputc(cur->ch, out);
                decoded++;
                cur = h.root;
            }
        }
    }
    fclose(f);
    fclose(out);
    free_tree(h.root);
    return 0;
}

int huffman_verify(const char* original) {
    FILE* a = fopen(original, "rb");
    FILE* b = fopen(DECOMPRESSED_FILE, "rb");
    if (!a || !b) {
        if (a) fclose(a);
        if (b) fclose(b);
        return 0;
    }
    int ca, cb;
    int ok = 1;
    while (1) {
        ca = fgetc(a);
        cb = fgetc(b);
        if (ca != cb) { ok = 0; break; }
        if (ca == EOF) break;
    }
    fclose(a);
    fclose(b);
    return ok;
}

int main(int argc, char* argv[]) {
    printf("Huffman Log Compression Utility\n\n");

    const char* input = (argc >= 2) ? argv[1] : "sample_log.txt";
    printf("Input file: %s\n", input);

    FILE* check = fopen(input, "r");
    if (!check) {
        printf("Creating sample_log.txt...\n");
        FILE* s = fopen(input, "w");
        if (s) {
            fprintf(s, "Sensor Reading: temp=45.2, pressure=101.3\n");
            fprintf(s, "Status: OK | Error codes: 0\n");
            fprintf(s, "Machine ID: M001 | Timestamp: 2025-02-16\n");
            fclose(s);
        }
    } else {
        fclose(check);
    }

    printf("\n--- Compression ---\n");
    if (huffman_compress(input) != 0) return 1;

    printf("\n--- Decompression ---\n");
    if (huffman_decompress() != 0) return 1;
    printf("Decompressed to %s\n", DECOMPRESSED_FILE);

    printf("\n--- Verification ---\n");
    if (huffman_verify(input))
        printf("Data integrity OK: decompressed matches original exactly.\n");
    else
        printf("WARNING: Decompressed does NOT match original!\n");

    return 0;
}
