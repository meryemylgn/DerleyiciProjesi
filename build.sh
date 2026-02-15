#!/bin/bash

echo "C Compiler Build Script"
echo "======================"

# Gerekli araçların kontrolü
echo "Checking required tools..."

if ! command -v yacc &> /dev/null; then
    echo "Error: yacc not found. Installing..."
    sudo apt-get update
    sudo apt-get install -y bison
fi

if ! command -v lex &> /dev/null; then
    echo "Error: lex not found. Installing..."
    sudo apt-get update
    sudo apt-get install -y flex
fi

if ! command -v gcc &> /dev/null; then
    echo "Error: gcc not found. Installing..."
    sudo apt-get update
    sudo apt-get install -y gcc
fi

echo "All tools are available."
echo ""

# Derleme işlemi
echo "Building compiler..."
echo "==================="

# Önceki dosyaları temizle
make clean 2>/dev/null

# Yacc dosyasını derle
echo "1. Generating parser from yacc file..."
yacc -d parser.y
if [ $? -ne 0 ]; then
    echo "Error: Failed to generate parser"
    exit 1
fi

# Lex dosyasını derle
echo "2. Generating lexer from lex file..."
lex lexer.l
if [ $? -ne 0 ]; then
    echo "Error: Failed to generate lexer"
    exit 1
fi

# C kodunu derle
echo "3. Compiling C code..."
gcc -o compiler y.tab.c lex.yy.c -lfl
if [ $? -ne 0 ]; then
    echo "Error: Failed to compile"
    exit 1
fi

echo "Build successful!"
echo ""

# Test çalıştırma
echo "Running test..."
echo "==============="
echo "Input file content:"
echo "-------------------"
cat test_input.c
echo ""
echo "Compiler output:"
echo "----------------"
./compiler < test_input.c

echo ""
echo "Build and test completed!"
echo ""
echo "Usage:"
echo "  ./compiler < your_input_file.c"
echo "  OR"
echo "  ./compiler  (then type your code and press Ctrl+D)"
