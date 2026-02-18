#ifndef HUFFMAN_H
#define HUFFMAN_H

#define HUFFMAN_COMPRESSED_FILE "compressed.log"
#define HUFFMAN_DECOMPRESSED_FILE "decompressed.log"

/* Compress input file to compressed.log.
   Returns 0 on success, -1 on error.
   Prints original and compressed sizes. */
int huffman_compress(const char* input_path);

/* Decompress compressed.log to decompressed.log.
   Returns 0 on success, -1 on error. */
int huffman_decompress(void);

/* Verify that decompressed.log matches the original file exactly.
   Returns 1 if match, 0 otherwise. */
int huffman_verify(const char* original_path);

#endif
