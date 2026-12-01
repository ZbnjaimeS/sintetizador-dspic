# Sintetizador dsPIC — resumen técnico

Proyecto final de Sistemas Embebidos (MUIIR, UEx).

Es un pequeño sintetizador de estilo "8 bits": se tocan notas sobre un teclado táctil hecho de cobre, el dsPIC33EP256GP502 de la placa de prácticas genera el sonido por PWM y un transistor lo lleva a un altavoz. No hay DAC ni chips de audio: todo sale de los periféricos del propio dsPIC.

## Qué hace

- **16 teclas táctiles:** 12 notas (una octava completa, de Do a Si, con sostenidos) y 4 teclas de función: subir octava, bajar octava, cambiar timbre y activar el arpegio.
- **Rango:** de Do3 (131 Hz) a Si6 (1976 Hz).
- **Tres timbres,** los mismos que el canal de pulsos de la NES.
- **Arpegio:** alterna las notas de un acorde cada ~30 ms, y el oído lo percibe como un acorde aunque solo suene una nota a la vez.
- **Segunda voz** para el bajo y **modo secuenciador** para reproducir melodías guardadas en memoria.
- **Volumen** con un potenciómetro y **estado** (octava, timbre) enviado al PC por el USB de la placa.

## Diagrama de bloques

```mermaid
flowchart LR
    T["Teclado capacitivo<br/>16 electrodos de cobre"] --> M["2 × 74HC4051<br/>multiplexores"]
    M --> A["CTMU + ADC<br/>(dsPIC33EP)"]
    A -->|DMA| F["Firmware<br/>detección de teclas"]
    F --> O1["OC1: voz 1"]
    F --> O2["OC2: voz 2"]
    O1 --> X["Mezcla y volumen"]
    O2 --> X
    X --> Q["Transistor<br/>seguidor de emisor"]
    Q --> S["Altavoz"]
    F -->|UART / USB| P["PC"]
```

## Módulos del dsPIC que se usan

| Módulo | Para qué se usa |
| --- | --- |
| Oscilador + PLL | Reloj del sistema: resonador de 4 MHz → 70 MIPS |
| Output Compare (OC1, OC2) | Generación de las notas: voz principal con tres timbres (OC1) y bajo (OC2) |
| Output Compare (OC3, opcional) | Temporización exacta de la carga del CTMU, sin pin de salida |
| CTMU | Fuente de corriente para medir la capacidad de las teclas |
| ADC1 | Conversión de la tensión de cada tecla (12 bits) |
| DMA | Adquisición del teclado, envío por UART y arpegio |
| UART1 | Comunicación con el PC por el USB de la placa |
| Timer1 | Tick de 1 ms: barrido del teclado y tareas periódicas |
| Timer2 | Reloj de los Output Compare |
| Timer3 (opcional) | Paso del arpegio |
| PPS | Asignación de OC1, OC2 y UART1 a sus pines |
| Puertos de E/S | Selección de los multiplexores y LED1 |
| Controlador de interrupciones | Prioridades del tick, el DMA y la UART |
| Memoria flash (PSV) | Tablas de periodos de las notas y melodías |
| Watchdog | Recuperación ante bloqueos en la versión final |

No se usan I2C, SPI, CAN ni los amplificadores operacionales internos.

## Cómo se genera el sonido: PWM modulado en frecuencia

El dsPIC no tiene DAC, así que en lugar de "dibujar" una onda se aprovecha el PWM de otra forma: **el periodo del PWM es directamente el periodo de la nota.** Lo que sale por el pin ya es la nota, como una onda de pulsos.

- El módulo Output Compare (OC1) funciona en modo PWM con el reloj de Timer2 a 70 MHz / 64 ≈ 1,09 MHz. Do3 necesita unas 8360 cuentas de periodo y Si6 unas 553. Redondear a una cuenta entera da como mucho unos 3 cents de error, por debajo de lo que distingue el oído (unos 5 cents).
- Los periodos de todas las notas están precalculados en una tabla en flash (leída mediante PSV). A partir de la nota MIDI, f = 440 · 2^((n − 69) / 12), y las cuentas son 1,09 MHz / f.
- **El ciclo de trabajo es el timbre.** Con la misma frecuencia, cambiar el ancho del pulso cambia los armónicos:
  - 50 % (onda cuadrada): solo armónicos impares; suena hueco, parecido a un clarinete.
  - 25 %: más brillante y algo nasal.
  - 12,5 %: fino y chillón.
  
  En el firmware basta con desplazar el periodo 1, 2 o 3 bits a la derecha.
- Mientras suena una nota, la CPU no hace nada: el hardware genera la onda solo.

## Cómo se toca: teclado capacitivo con el CTMU

Cada tecla es un rectángulo de cobre recortado en una PCB virgen y cubierto con cinta. Un dedo cerca de la tecla añade unos pocos picofaradios a su capacidad, y eso es lo que se detecta.

**La medida.** El CTMU (*Charge Time Measurement Unit*) es una fuente de corriente constante dentro del dsPIC, conectada al condensador de muestreo del ADC. Para medir una tecla se descarga, se carga con la corriente I durante un tiempo t fijo y se convierte la tensión:

V = I · t / (C_parásita + C_dedo)

Sin dedo, la tensión es alta; con el dedo, la capacidad aumenta y la tensión baja.

**El multiplexado.** El CTMU siempre carga el pin que el ADC está muestreando, así que se multiplexa en dos niveles:

- El multiplexor interno del ADC elige la entrada AN1 o AN2.
- A cada una de esas entradas llega un 74HC4051, un interruptor analógico de 8 canales que conecta uno de sus 8 electrodos. Los dos chips comparten las 3 líneas de selección.

Con solo 5 pines del conector de la placa se leen las 16 teclas, una detrás de otra: 4 teclas cada milisegundo, el teclado completo cada 4 ms.

**La fiabilidad** es la parte difícil, porque la señal es pequeña (un cambio de un pequeño porcentaje) y hay mucho ruido alrededor:

- **Autocalibración al arrancar:** ajusta la corriente y el tiempo de carga y mide la línea base y el ruido de cada tecla.
- **Umbral por tecla:** de 5 a 8 veces su propio ruido, con histéresis para que la nota no parpadee.
- **Promedio de 20 ms:** cancela el zumbido de 50 Hz de la red que capta el cuerpo.
- **Prioridad a la tecla con más señal:** resuelve el caso de un dedo entre dos teclas.
- **Masa:** la cara trasera de la PCB va a masa como blindaje, y una tira de cobre conectada a masa sirve para apoyar la mano. Así la persona queda unida a la masa del circuito, y la señal es mucho mayor y no depende de si el portátil está enchufado.

La respuesta total ronda los 30 ms, suficiente para tocar.

## DMA: tres usos

| Uso | Qué hace | Ventaja |
| --- | --- | --- |
| Adquisición del teclado | Cada resultado del ADC va a un buffer en RAM | La CPU solo interviene al completarse cada barrido de 16 teclas |
| Envío por UART | Mensajes de estado y datos de diagnóstico al PC | El envío no bloquea el programa |
| Arpegio | Copia periodos de una tabla a los registros del OC cada ~30 ms, disparado por un timer | El arpegio funciona sin ninguna intervención de la CPU |

## Interrupciones y organización del programa

| Fuente | Prioridad | Qué hace |
| --- | --- | --- |
| Timer1 (tick de 1 ms) | 5 | Mide 4 teclas y lleva los tiempos del secuenciador |
| DMA (barrido completo) | 4 | Avisa de que hay un barrido nuevo del teclado |
| UART1 RX | 2 | Guarda los comandos que llegan del PC |
| DMA (fin de envío UART) | 1 | Libera el buffer de transmisión |

El bucle principal nunca se bloquea: procesa cada barrido, decide qué tecla está pulsada, calcula la nota, actualiza el PWM y atiende la UART. La detección de cada tecla, el secuenciador y la autocalibración son máquinas de estados. La ventana de carga del CTMU, de unos pocos microsegundos, se ejecuta con las interrupciones deshabilitadas para que dure siempre lo mismo; si no, cada variación sería ruido en la medida.

## Etapa de salida

Las dos voces (OC1 y OC2) se mezclan con dos resistencias y pasan por un potenciómetro que hace de divisor. La tensión del cursor controla un transistor bipolar en **seguidor de emisor**, que alimenta el altavoz desde los 5 V del USB.

- **¿Por qué un BJT y no un MOSFET?** En seguidor, el BJT solo pierde unos 0,7 V. Un MOSFET perdería su tensión umbral (de 1 a 2,5 V, muy variable entre unidades) y con los 3,3 V del dsPIC apenas quedaría margen.
- La corriente se limita a unos 120 mA de pico con una resistencia en serie, y un diodo protege frente al pico inductivo del altavoz.
- La masa del audio y la del teclado van por cables separados hasta un único punto. Así los ~120 mA que conmuta el altavoz no pasan por la masa de los sensores capacitivos.

## Temas de la asignatura que se ven en el proyecto

| Tema | Dónde aparece |
| --- | --- |
| DSC y bloque DSP | Filtros de línea base y promediado en aritmética fraccional |
| Memoria y PSV | Tablas de periodos y melodías en flash |
| Oscilador | Resonador + PLL a 70 MIPS |
| E/S y PPS | Selección de multiplexores, LED, salidas OC y UART remapeadas |
| Interrupciones | Prioridades y anidamiento |
| Timers | Base del PWM, tick de 1 ms y paso del arpegio |
| Máquinas de estados | Detección de teclas, autocalibración y secuenciador |
| Reset | Watchdog en la versión final |
| UART | Estado, comandos y diagnóstico |
| DMA | Teclado, UART y arpegio |

Además se usan el CTMU y el ADC, que no están en la Unidad 2.

## Limitaciones conocidas

- **El teclado toca una sola nota a la vez.** El arpegio simula acordes y la segunda voz añade un bajo, pero solo desde el secuenciador o como bajo automático.
- **Solo hay ondas de pulsos:** sin DAC no hay seno ni sierra. Los tres timbres salen del ciclo de trabajo.
- **El teclado capacitivo depende del entorno** (toma de tierra, humedad), de ahí la autocalibración y la tira de masa.
- **No hay envolvente de volumen:** se oye un pequeño clic al empezar y al soltar cada nota.

## Más detalle

- [Hardware: esquemático, conexiones y placa del teclado](../HW/README.md)
- [Firmware: configuración de periféricos y módulos](../FW/README.md)
- [Registro de pruebas](pruebas/registro-pruebas.md)
