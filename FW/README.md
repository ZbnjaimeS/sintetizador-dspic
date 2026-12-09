# FW — Firmware

Firmware en C para el dsPIC33EP256GP502 de la placa de prácticas.

## Herramientas

| Herramienta | Uso |
| --- | --- |
| MPLAB X IDE | Proyecto, compilación y depuración |
| XC-DSC | Compilador |
| MCC (classic) | Configuración de reloj, pines y periféricos |
| SNAP / PICkit | Programación y depuración por PGEC1/PGED1 |

## Contenido

| Carpeta | Qué va dentro |
| --- | --- |
| `SintetizadorTeclado.X/` | Proyecto MPLAB X + MCC (base: LAB6A). Código propio en `codigos/app/`, como en las prácticas |
| `tools/` | Scripts de Python para el diagnóstico del teclado por UART |

Las definiciones globales (por ejemplo, `FCY`) van en `definiciones_SW.h`, igual que en las prácticas. Las máquinas de estados siguen la convención de clase: `typedef enum` con el prefijo del tipo en cada estado y `default` siempre presente en el `switch`.

## MISRA C:2012

Todo el código propio (`main.c` y `codigos/app/`) sigue MISRA C:2012, con nombres y comentarios en castellano.

**Ámbito:** el código generado por MCC (`mcc_generated_files/`) y las cabeceras del compilador (`xc.h`, `libpic30.h`) quedan fuera, por ser código de terceros.

**Convenciones aplicadas:**

- Tipos de `<stdint.h>`; constantes sin signo con sufijo `u` / `UL`.
- Expresiones de control booleanas (`!= 0u`, `== 0u`), nunca un entero a secas.
- Llaves en todos los cuerpos de `if`, `while` y `for`; `else` final en las cadenas `if ... else if`.
- Un único `return` por función; bucle principal con `for (;;)` y sin código inalcanzable.
- Prototipos con `(void)`; cada `.c` incluye su propio `.h`; lo que solo usa un archivo es `static`.
- Sin modificar parámetros de función y sin `++`/`--` mezclados con otras operaciones en la misma expresión.
- Esperas a hardware acotadas (por ejemplo, el fin de conversión del ADC), con valor de error si se agota el tiempo.
- Comentarios en castellano solo con caracteres ASCII (sin tildes ni eñes) y sin `//` ni `/*` dentro de un comentario (regla 3.1): los separadores son `//--- Texto ---`.

**Desviaciones documentadas:**

| Regla | Motivo |
| --- | --- |
| 1.2 / Dir 1.1 (extensiones del lenguaje) | Acceso al hardware con las extensiones de XC16: campos de bits de los registros SFR, `__delay32()` y `__builtin_disable_interrupts()` / `__builtin_enable_interrupts()` |
| Código de terceros | `mcc_generated_files/` no se modifica a mano ni se analiza |

**Comprobación** con el addon MISRA de cppcheck (cubre buena parte de las reglas, no es una herramienta certificada):

```
cppcheck --addon=misra --std=c99 --platform=avr8 --enable=style,warning -I . main.c codigos/app/*.c
```

`--platform=avr8` hace que `int` sea de 16 bits, como en XC16. Último resultado: 0 infracciones (09/12/2026, prueba del CTMU).

## Configuración de partida (MCC)

| Periférico | Configuración |
| --- | --- |
| Oscilador | Resonador de 4 MHz + PLL: Fosc = 140 MHz, Fcy = 70 MHz |
| Timer2 | Reloj de los PWM, prescaler 1:64 (≈ 1,09 MHz) |
| OC1 / OC2 | PWM edge-aligned sincronizados consigo mismos: OCxRS = periodo de la nota, OCxR = ciclo de trabajo |
| PPS | OC1 → RP43 (RB11); OC2 → RP41 (RB9); U1TX → RP20 (RA4); U1RX ← RP36 (RB4) |
| CTMU | Rango de corriente y tiempo de carga fijados en la autocalibración |
| ADC1 | 12 bits, un S&H, entradas AN1 y AN2 (AN0 y AN3 evitadas por la errata) |
| Timer1 | Tick de 1 ms (prescaler 1:8, PR1 = 8749) |
| Timer3 (opcional) | Paso del arpegio, ~30 ms |
| DMA | Canal 0: ADC → buffer del teclado. Canal 1: mensajes UART. Canales 2-3: arpegio a OC1RS/OC1R |
| Puertos | RB12-RB14 salidas (selección); ANSEL solo en AN1 y AN2; LED1 en RB10; RB8 entrada |
| UART1 | 115200 baudios, 8N1, por el USB de la placa (MCP2221A) |
| Watchdog | Desactivado en desarrollo; activo en la versión final |

## Módulos previstos

| Módulo | Responsabilidad |
| --- | --- |
| `notas` | Tabla de periodos en flash (PSV), cálculo de nota MIDI → periodo, timbre por ciclo de trabajo (periodo >> 1, >> 2, >> 3) |
| `salida` | Control de OC1 y OC2: nota, silencio, timbre, bajo automático |
| `teclado` | Secuencia CTMU + ADC por tecla, multiplexores, buffer de DMA, autocalibración, línea base, umbrales, histéresis y antirrebote |
| `funciones` | Teclas de octava, timbre y arpegio |
| `arpegio` | Tabla de periodos en RAM y DMA continuo disparado por Timer3 |
| `secuenciador` | Reproducción de tablas {nota, duración} en flash con el tick de 1 ms |
| `comunicaciones` | Mensajes de estado, comandos y modo de diagnóstico por UART |

## Interrupciones

| Fuente | Prioridad | Función |
| --- | --- | --- |
| Timer1 (tick 1 ms) | 5 | Mide 4 teclas; tiempos del secuenciador y de LED1 |
| DMA canal 0 | 4 | Aviso de barrido completo del teclado (cada 4 ms) |
| UART1 RX | 2 | Buffer circular de comandos |
| DMA canal 1 | 1 | Fin de envío por UART |

La ventana de carga del CTMU (unos µs) se ejecuta con las interrupciones deshabilitadas para que su duración sea siempre la misma. El bucle principal procesa los barridos, calcula la nota, escribe los registros del OC y atiende la UART.
