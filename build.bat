@echo off
:: Build script for Huffman Compression Tool

echo Building Huffman Compression Tool...
g++ huffman.cpp -o huffman -std=c++11

if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b %ERRORLEVEL%
)

echo Build successful! Created huffman.exe
echo.
echo Usage:
echo huffman compress input_file output_file
echo huffman decompress input_file output_file
