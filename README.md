# Sintetizador dsPIC

Sintetizador monofónico con teclado capacitivo de 16 teclas sobre la placa de prácticas de Sistemas Embebidos (MUIIR, UEx), basada en el dsPIC33EP256GP502 a 70 MIPS.

## Qué hace

- **Teclado capacitivo** de 16 teclas en PCB virgen: 12 notas cromáticas (Do a Si) y 4 teclas de función (octava +, octava −, timbre y arpegio). Se lee con el CTMU y el ADC a través de dos multiplexores 74HC4051.
- **Salida de audio** por PWM modulado en frecuencia: el periodo del PWM es el de la nota. Tres timbres por ciclo de trabajo (50 %, 25 % y 12,5 %).
- **Dos voces:** OC1 para el teclado y OC2 para un bajo (secuenciador o bajo automático), mezcladas en una etapa con transistor en seguidor de emisor y volumen por potenciómetro.
- **Rango:** de Do3 (131 Hz) a Si6 (1976 Hz).
- **Extras:** arpegio por DMA y modo secuenciador para reproducir melodías guardadas en flash.
- **Información al usuario** por UART (USB de la placa) y LED1.

**Módulos del dsPIC utilizados:** oscilador + PLL, Output Compare (OC1, OC2 y OC3 opcional), CTMU, ADC1, DMA, UART1, Timer1, Timer2 y Timer3 (opcional), PPS, puertos de E/S, interrupciones, PSV y watchdog. El detalle de qué hace cada uno está en el [resumen técnico](Docs/resumen-tecnico.md#módulos-del-dspic-que-se-usan).

## Estructura del repositorio

```
sintetizador-dspic/
├── HW/      Esquemático (Altium), lista de materiales y placa del teclado
├── FW/      Proyecto MPLAB X + MCC y scripts de diagnóstico
└── Docs/    Documentación, registro de pruebas y material para la memoria
```

Cada carpeta tiene su propio README con el detalle. Para una visión general de cómo funciona, empieza por el [resumen técnico](Docs/resumen-tecnico.md).

## Conexiones con la placa de prácticas (conector PH2)

| Pin PH2 | Señal | Uso |
| --- | --- | --- |
| 12 | RB11 (RP43) | Voz 1 (OC1) |
| 13 | RB9 (RP41) | Voz 2 (OC2) |
| 10, 7, 5 | RB12, RB13, RB14 | Selección S0-S2 de los 74HC4051 |
| 2 | RA1 / AN1 | Multiplexor A (teclas 1-8) |
| 6 | RB0 / AN2 | Multiplexor B (teclas 9-16) |
| 4 | +3V3 | Multiplexores |
| 9 | +5V | Etapa de salida |
| 11 | GND | Masa (GND_AUDIO y GND_TECLADO unidas aquí) |
| 1, 8, 3 | RA0, RB1, RB15 | Libres |
| 14 | RB8 | Sin usar (entrada) |

## Estado

- [ ] Medir el potenciómetro del laboratorio (BC337 o BC517)
- [ ] Prueba de una tecla: relación señal/ruido con y sin plano trasero
- [ ] Esquemático en Altium
- [ ] Montaje de la placa del teclado y de la etapa de salida
- [ ] Firmware: salida PWM y notas
- [ ] Firmware: lectura del teclado capacitivo
- [ ] Firmware: teclas de función, arpegio y secuenciador
- [ ] Memoria y presentación
