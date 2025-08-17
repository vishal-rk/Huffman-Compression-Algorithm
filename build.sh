#!/bin/bash
# Build script for Huffman Compression Tool

echo "Building Huffman Compression Tool..."
g++ huffman.cpp -o huffman -std=c++11

if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

echo "Build successful! Created huffman executable"
echo ""
echo "Usage:"
echo "./huffman compress input_file output_file"
echo "./huffman decompress input_file output_file"
