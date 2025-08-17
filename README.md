# Huffman Coding File Compression Tool

A C++ implementation of a file compression tool using Huffman coding algorithm for lossless data compression.

## Features

- Compress any file type using Huffman coding algorithm
- Decompress previously compressed files
- Efficient compression for text and binary files
- Command-line interface for easy use

## Quick Start

### Windows
```
build.bat
huffman compress myfile.txt myfile.huff
```

### Linux/macOS
```
chmod +x build.sh
./build.sh
./huffman compress myfile.txt myfile.huff
```

## Usage

### Compilation

```
g++ huffman.cpp -o huffman
```

### Compress a file

```
huffman compress input_file output_file
```

Example:
```
huffman compress myfile.txt myfile.huff
```

### Decompress a file

```
huffman decompress input_file output_file
```

Example:
```
huffman decompress myfile.huff restored.txt
```

## How It Works

The Huffman coding algorithm works by:
1. Counting the frequency of each character in the input file
2. Building a Huffman tree based on these frequencies
3. Creating shorter codes for more frequent characters
4. Encoding the data using these codes
5. Storing the frequency table in the compressed file for decompression

## License

MIT License
