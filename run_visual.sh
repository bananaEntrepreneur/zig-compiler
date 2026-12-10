#!/bin/sh
set -eu

if [ "$#" -ne 1 ]; then
    echo "Использование: ./run.sh <input_file>"
    exit 1
fi

input="$1"

if [ ! -f "$input" ]; then
    echo "Файл не найден: $input"
    exit 1
fi

build_dir=$(mktemp -d)
trap 'rm -rf "$build_dir"' EXIT

echo "[1/4] Генерация парсера..."
bison --defines="$build_dir/parser.tab.h" -o "$build_dir/parser.cpp" parser.y

echo "[2/4] Генерация лексера..."
flex -o "$build_dir/lexer.cpp" lexer.l

echo "[3/4] Компиляция..."
g++ -std=c++17 -I. -I"$build_dir" \
    main.cpp "$build_dir/parser.cpp" "$build_dir/lexer.cpp" ast/*.cpp \
    -o "$build_dir/zig-parser"

echo "[4/4] Построение дерева разбора..."
parse_status=0
"$build_dir/zig-parser" < "$input" > /dev/null 2> "$build_dir/parsing.txt" || parse_status=$?
[ "$parse_status" -le 1 ] || exit "$parse_status"

python3 bivi.py "$build_dir/parsing.txt" > "$build_dir/parse_tree.dot"

dot -Tsvg "$build_dir/parse_tree.dot" -o parse_tree.svg

echo "Готово! Результат: parse_tree.svg"
exit "$parse_status"
