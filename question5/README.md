# Huffman Log Compression Utility

## Overview

A lossless compression tool for machine diagnostic logs using Huffman coding. The tool compresses text files to `compressed.log`, decompresses to `decompressed.log`, and verifies that the output matches the original exactly. Industrial machines generate text-based diagnostic logs; this utility compresses and decompresses them without losing any information.

## Key Features

- Lossless compression (decompressed matches original exactly)
- Accurate file size reporting
- Data integrity verification
- Modular API: huffman_compress(), huffman_decompress(), huffman_verify()
- Creates sample_log.txt automatically if no input file exists

## Operations Implemented

| Operation                   | Description                                      |
|-----------------------------|--------------------------------------------------|
| `huffman_compress(path)`    | Compress file → compressed.log                   |
| `huffman_decompress()`      | Decompress compressed.log → decompressed.log     |
| `huffman_verify(original)`  | Byte-wise compare original vs decompressed       |

## Algorithms Implemented

- **Huffman coding**: Variable-length encoding; frequent characters get shorter codes
  1. Frequency analysis of input bytes
  2. Build tree: min-heap, merge two smallest until one root
  3. Generate codes via DFS (0 = left, 1 = right)
  4. Encode input, decode by traversing tree
- **Min-heap operations**: heap_insert(), heap_extract() for O(log n) tree construction
- **Time complexity**: O(n log k) for n bytes, k unique characters

## Program Workflow

1. Start → Accept optional input filename (default: sample_log.txt)
2. Create sample log if file does not exist
3. **Compression**: Count frequencies → build Huffman tree → encode → write compressed.log
4. **Decompression**: Read frequency table → rebuild tree → decode → write decompressed.log
5. **Verification**: Byte-by-byte compare original vs decompressed

## Data Structure Used

- **Huffman tree**: Binary tree where leaves hold characters and frequencies; internal nodes hold combined frequencies
- **Min-heap (priority queue)**: Used to build the Huffman tree by repeatedly extracting the two smallest-frequency nodes

## Sample Output (Excerpt)

```
Huffman Log Compression Utility

Input file: sample_log.txt

--- Compression ---
Original size: 114 bytes
Compressed size: 1099 bytes

--- Decompression ---
Decompressed to decompressed.log

--- Verification ---
Data integrity OK: decompressed matches original exactly.
```

## Compile & Run

```bash
gcc -o huffman huffman.c
./huffman         
./huffman my_log.txt
```

## Code Explanation

1. **make_leaf() / make_internal()** – Build Huffman tree nodes
2. **build_tree()** – Min-heap of (char, freq); extract two smallest, merge, re-insert until one root
3. **gen_codes()** – DFS from root: record 0/1 path to each leaf as that character's code
4. **huffman_compress()** – Count frequencies, build tree, generate codes, encode, write header + bit stream
5. **huffman_decompress()** – Read frequencies, rebuild tree, decode bit stream
6. **huffman_verify()** – Byte-by-byte comparison of original and decompressed files
