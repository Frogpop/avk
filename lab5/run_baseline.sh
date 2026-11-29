#!/bin/bash
set -e
OUT="times_baseline.txt"
> $OUT

echo "Запуск 10 итераций baseline (n=2048, steps=200)..."
for i in $(seq 1 10); do
    sleep $((3 + RANDOM % 5))
    
    START=$(date +%s.%N)
    ./heat.exe --n 2048 --steps 200 > /dev/null
    END=$(date +%s.%N)
    
    ELAPSED=$(echo "$END - $START" | bc)
    echo "$ELAPSED" >> $OUT
    echo "  Run $i: ${ELAPSED}s"
done

echo "Готово. Результаты в $OUT"