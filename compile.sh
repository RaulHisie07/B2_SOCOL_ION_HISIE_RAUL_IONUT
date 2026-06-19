#!/bin/bash
set -e 

flex limbaj.l
bison -d limbaj.y
g++ lex.yy.c limbaj.tab.c -std=c++11 -o proiect

if [ -f "input.txt" ]; then
    ./proiect input.txt
fi