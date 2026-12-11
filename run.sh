#!/bin/sh
set -eu

input=$1
build_dir=$(mktemp -d)
trap 'rm -rf "$build_dir"' EXIT

bison --defines="$build_dir/parser.tab.h" -o "$build_dir/parser.cpp" parser.y
flex -o "$build_dir/lexer.cpp" lexer.l

c++ -std=c++17 -I. -I"$build_dir" \
    main.cpp "$build_dir/parser.cpp" "$build_dir/lexer.cpp" ast/*.cpp \
    -o "$build_dir/zig-parser"

"$build_dir/zig-parser" < "$input" > "$build_dir/ast.dot" 2>/dev/null

dot -Tsvg "$build_dir/ast.dot" -o ast.svg
