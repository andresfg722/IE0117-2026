#!/bin/bash

if [ $# -lt 1 ]; then
    echo "Uso: $0 \"comando\" [intervalo]"
    exit 1
fi

CMD=$1
INTERVAL=${2:-2}

eval $CMD &
PID=$!

echo "Monitoreando PID: $PID"

LOG="monitor_${PID}.log"
echo "#TIME CPU MEM RSS" > $LOG

trap "echo 'Interrumpido'; kill -SIGTERM $PID" SIGINT

while kill -0 $PID 2>/dev/null
do
    TIMESTAMP=$(date "+%Y-%m-%d %H:%M:%S")
    read CPU MEM RSS <<< $(ps -p $PID -o %cpu,%mem,rss --no-headers)
    echo "$TIMESTAMP $CPU $MEM $RSS" >> $LOG
    sleep $INTERVAL
done

DATA="data_${PID}.dat"

awk 'NR>1 {
    cmd="date -d \""$1" "$2"\" +%s"
    cmd | getline t
    close(cmd)
    if (NR==2) start=t
    print t-start, $3, $5
}' $LOG > $DATA

PLOT="plot_${PID}.plt"

cat <<EOF > $PLOT
set terminal png
set output "monitor_${PID}.png"

set title "Proceso: $CMD (PID $PID)"
set xlabel "Tiempo (s)"
set ylabel "CPU (%)"
set y2label "Memoria RSS (KB)"
set y2tics

plot "$DATA" using 1:2 with lines title "CPU", \
     "$DATA" using 1:3 axes x1y2 with lines title "RSS"
EOF

gnuplot $PLOT

echo "Gráfica generada: monitor_${PID}.png"
