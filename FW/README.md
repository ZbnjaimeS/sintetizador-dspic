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

## Convenciones de código

**Nombres** (obligatorio, como en las prácticas):

| Elemento | Convención | Ejemplos |
| --- | --- | --- |
| Archivos | `AppModulo.c/.h`, más `definiciones_SW.h` y `VarGlobales` | `AppCTMU.c`, `AppLED.c` |
| Funciones | Prefijo del módulo en mayúsculas + verbo en infinitivo | `CTMU_Inicializar()`, `LED_Tarea()` |
| Rutinas de interrupción | `RSI_` + periférico | `RSI_TMR1()` |
| Variables | camelCase en castellano | `contadorTicksLED1`, `numTicksLED1` |
| Constantes (`#define`) | Mayúsculas con guion bajo y prefijo del módulo | `CTMU_CICLOS_CARGA`, `TICKS_LED1_FIN` |
| Guardas de cabecera | Nombre del archivo en mayúsculas + `_H` | `APPCTMU_H` |

**Estilo:**

- Cabecera en cada archivo con título, autor, colaboradores (si los hay), fecha, versión y descripción:

  ```c
  /*==============================================================================
   * Titulo: AppCTMU.c
   * Autor: Jaime Espinosa
   * Colaboradores: Nombre Apellido, Nombre Apellido
   * Fecha: 09/12/2026
   * Version: V0.1.0
   * -----------------------------------------------------------------------------
   * Descripcion:
   *  ...
   * -----------------------------------------------------------------------------
   */
  ```

  - **Autor:** quien creó el archivo. No se cambia nunca.
  - **Colaboradores:** quien modifica un archivo que no creó se añade al final de esta línea, con nombre y primer apellido, separados por comas y sin repetir. Si la línea no existe, se crea justo debajo de `Autor`. El autor no se repite aquí.
  - Si el cambio lo hace una IA, pone el nombre de la persona del grupo que se lo pide, no el de la IA (ver `AGENTS.md` en la raíz del repo).
- Separadores `//------...` entre funciones y `//--- Texto ---//` dentro de ellas; bucle principal con `while (1)`.
- Comentarios en castellano, solo con caracteres ASCII (sin tildes ni eñes), para evitar problemas de codificación entre ordenadores.
- Tipos de `<stdint.h>` (`uint8_t`, `uint16_t`...).

**Recomendado** (buenas prácticas tomadas de MISRA C:2012, no obligatorias):

- Llaves en todos los cuerpos de `if`, `while` y `for`, y comparaciones explícitas (`!= 0`) en las condiciones.
- Cada `.c` incluye su propio `.h`; lo que solo usa un archivo, `static`.
- Esperas a hardware acotadas, con valor de error si se agota el tiempo.
- No modificar los parámetros de una función.

El código generado por MCC (`mcc_generated_files/`) no se edita a mano.

## Versiones

El firmware se numera `VX.Y.Z` (primera versión: `V0.1.0`).

- **Commit:** el *summary* empieza por `FW - VX.Y.Z: `, por ejemplo `FW - V0.1.0: prueba de medida capacitiva con CTMU`.
- **Cabeceras:** en cada versión se actualizan la fecha y la versión de `main.c` siempre, y del resto solo de los archivos modificados en esa versión (y `Colaboradores` si procede). Así la cabecera de cada archivo indica la última versión en la que cambió.
- **Etiqueta:** cada versión se marca en git con `git tag vX.Y.Z` y `git push origin vX.Y.Z`.

| Versión | Contenido |
| --- | --- |
| V0.1.0 | Prueba de medida capacitiva de un electrodo con el CTMU, envío por UART1 y LED de funcionamiento |
| V0.2.0 | Salida de audio por OC1 (PWM) en RB11/PH2-12 con Timer2 a 1:64. Notas desde el teclado del PC por UART1 (`a w s e d f t g y h u j k` = Do4 a Do5, espacio = silencio). Módulos `AppNotas`, `AppSalida` y `AppComunicaciones` |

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
