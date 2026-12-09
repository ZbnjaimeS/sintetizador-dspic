#!/usr/bin/env python3
"""Monitor de la prueba del CTMU.

Lee por el puerto serie las medidas que envia el dsPIC (un numero por linea),
las dibuja en tiempo real y muestra la media y la desviacion tipica de las
ultimas muestras. Opcionalmente las guarda en un CSV.

Uso:
    python ctmu_monitor.py COM5
    python ctmu_monitor.py COM5 --baudios 115200 --csv prueba_1tecla.csv

Requisitos:
    pip install pyserial matplotlib

Relacion senal/ruido (SNR):
    1. Sin tocar, anota la media y la desviacion (media_reposo, desv_reposo).
    2. Tocando, anota la media (media_tocando).
    3. SNR = (media_reposo - media_tocando) / desv_reposo   -> objetivo >= 5
"""
import argparse
import collections
import csv
import statistics
import time

import matplotlib.pyplot as plt
import serial
from matplotlib.animation import FuncAnimation

parser = argparse.ArgumentParser(description="Monitor de la prueba del CTMU")
parser.add_argument("puerto", help="Puerto serie, por ejemplo COM5")
parser.add_argument("--baudios", type=int, default=115200)
parser.add_argument("--visibles", type=int, default=1000,
                    help="Muestras visibles en la grafica")
parser.add_argument("--ventana", type=int, default=200,
                    help="Muestras para calcular media y desviacion")
parser.add_argument("--csv", help="Archivo CSV donde guardar las medidas")
args = parser.parse_args()

datos = collections.deque(maxlen=args.visibles)
puerto = serial.Serial(args.puerto, args.baudios, timeout=0.1)
archivo = open(args.csv, "w", newline="") if args.csv else None
escritor = csv.writer(archivo) if archivo else None
if escritor:
    escritor.writerow(["tiempo_s", "adc"])
t0 = time.monotonic()

fig, ax = plt.subplots()
linea, = ax.plot([], [])
texto = ax.text(0.02, 0.95, "", transform=ax.transAxes, va="top",
                family="monospace")
ax.set_xlabel("Muestra")
ax.set_ylabel("ADC (0-4095)")
ax.set_title(f"CTMU - {args.puerto}")


def actualizar(_):
    while puerto.in_waiting:
        try:
            valor = int(puerto.readline().strip())
        except ValueError:
            continue  # linea incompleta al conectar o ruido
        datos.append(valor)
        if escritor:
            escritor.writerow([f"{time.monotonic() - t0:.4f}", valor])
    if datos:
        linea.set_data(range(len(datos)), datos)
        ax.set_xlim(0, args.visibles)
        ax.set_ylim(min(datos) - 20, max(datos) + 20)
        ultimos = list(datos)[-args.ventana:]
        if len(ultimos) > 1:
            texto.set_text(f"media {statistics.mean(ultimos):8.1f}\n"
                           f"desv. {statistics.stdev(ultimos):8.2f}")
    return linea, texto


animacion = FuncAnimation(fig, actualizar, interval=50,
                          cache_frame_data=False)
try:
    plt.show()
finally:
    puerto.close()
    if archivo:
        archivo.close()
