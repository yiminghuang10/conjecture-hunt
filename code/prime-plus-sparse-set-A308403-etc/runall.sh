#!/bin/bash
for m in 1 5 3 4 2 8 9 6 7 10 11; do OMP_NUM_THREADS=2 ./gs 10000000000 $m >> gs_1e10.txt 2>>gs_1e10.err; done
