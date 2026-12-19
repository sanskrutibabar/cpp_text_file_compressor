# cpp_text_file_compressor
A simple C++ text compression and decompression tool using frequency-based binary encoding.
C++ Text File Compression & Decompression Tool

A lightweight, lossless text compression and decompression command-line program written in standard C++. Built from scratch using frequency analysis, Bubble Sort, and prefix-free binary encoding, this tool compresses user-entered text into a binary code file (compressed.txt) and accurately reconstructs the original message.

Key Features

• Character Frequency Analysis: Scans any ASCII text input (uppercase, lowercase, digits, spaces, and symbols) using a 256-slot unsigned char array.
• Frequency-Based Ranking: Uses Bubble Sort to order characters from highest to lowest occurrence so frequent characters receive the shortest binary codes (0, 10, 110, 1110, etc.).
• Lossless Compression & Decompression: Saves compressed bit sequences to compressed.txt and restores the exact original text without data loss.
• Space Savings Report: Automatically calculates and displays original bit size, compressed bit size, and total percentage of space saved.
• Edge-Case Safe: Handles empty inputs and single-character inputs (e.g., "aaaaa") safely without crashing.
• Portable Standard C++: Built using only <iostream>, <fstream>, and <string>, running smoothly on both desktop compilers (g++) and Android mobile environments (Cxxdroid).

How It Works

1. Count Frequencies: Reads the full user sentence via getline() and counts each character's ASCII frequency.
2. Sort by Frequency: Ranks unique characters in descending order of occurrence using Bubble Sort.
3. Generate Prefix-Free Codes: Assigns unique variable-length bit codes (0, 10, 110...) so no code is a prefix of another.
4. Compress to File: Converts the input text into its compressed bit string and writes it to compressed.txt.
5. Decompress from File: Reads compressed.txt back and decodes the bit stream into the original sentence.

Example Output


Input

text
=== C++ Text File Compression & Decompression Tool ===
Enter any sentence to compress: mississippi river is in india
Use code with caution.

Output

text
--- Compression Summary ---
Original Size   : 232 bits
Compressed Size : 96 bits
Space Saved     : 58%
Saved File      : compressed.txt

--- Decompression Summary ---
Recovered Text  : mississippi river is in india
Use code with caution.

How to Run


On Desktop (Linux / Windows / macOS)

bash
g++ compressor.cpp -o compressor
./compressor
Use code with caution.

On Android (Cxxdroid)

1. Open compressor.cpp in Cxxdroid (Console mode).
2. Tap Play (▶) to compile and run.