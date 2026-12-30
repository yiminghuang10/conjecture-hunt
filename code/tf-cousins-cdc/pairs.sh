#!/bin/bash
n=$1
nauty-geng -c -q $n | nauty-pickg -q -b -X > g$n.g6
./cdc < g$n.g6 | nauty-labelg -q > c$n.g6
paste -d' ' c$n.g6 g$n.g6 | LC_ALL=C sort -S 4G > s$n.txt
awk '{ if($1==prev){ if(!printed){print prevline; printed=1} print $0 } else {printed=0} prev=$1; prevline=$0 }' s$n.txt > dup$n.txt
echo "n=$n nonbip=$(wc -l < g$n.g6) classes_with_dups=$(cut -d' ' -f1 dup$n.txt | uniq | wc -l) graphs_in_dups=$(wc -l < dup$n.txt)"
