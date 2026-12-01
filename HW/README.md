# HW — Hardware

Todo el hardware externo se monta en placa perforada y en un recorte de PCB virgen, y se conecta a la placa de prácticas por el conector hembra PH2 (2×7).

## Contenido

| Carpeta | Qué va dentro |
| --- | --- |
| `altium/` | Proyecto de Altium Designer: solo esquemático, sin PCB |
| `teclado/` | Medidas y guía de fabricación de la placa de teclas |
| `bom/` | Lista de materiales (`BOM.csv`) |

## Proyecto de Altium (solo esquemático)

No se diseña ninguna PCB: se usan la placa del profesor, una placa perforada, el teclado en PCB virgen y cables con conectores. El proyecto de Altium sirve para documentar el circuito, comprobarlo y guiar el montaje.

- Proyecto PCB (`.PrjPcb`) local, sin ningún `.PcbDoc`: el proyecto solo es el contenedor que permite compilar, pasar el ERC y exportar PDF y lista de materiales.
- Los componentes no necesitan footprint. Los avisos de footprint ausente se pueden ignorar o desactivar en las opciones del proyecto.
- La placa del profesor se representa solo con el conector PH2, sin dibujar el dsPIC.
- Las conexiones entre placas (teclado, altavoz, PH2) se dibujan como conectores, para que el esquemático sirva también de guía de cableado.
- Project Options → Options → Net Identifier Scope en **Global**, para que las etiquetas de red conecten entre hojas.
- Salidas: PDF del esquemático (Smart PDF) en `Docs/memoria`. Si se exporta la lista de materiales desde Altium a `bom/`, pasa a ser la única fuente y se retira `BOM.csv`.
- La distribución de la placa perforada se planifica fuera de Altium (papel cuadriculado o DIY Layout Creator) y se guarda en `HW/`.

## Esquemático: hojas previstas

1. **Conector PH2:** el conector 2×7 con todas las señales etiquetadas. Es la interfaz con la placa de prácticas; no hace falta dibujar el dsPIC.
2. **Teclado capacitivo:** los dos 74HC4051 con sus desacoplos, los 16 electrodos, la tira de masa y el plano trasero.
3. **Salida de audio:** las dos voces con sus resistencias de mezcla, el potenciómetro, el transistor, la resistencia en serie, el diodo, el electrolítico y el altavoz.

Masas: dos nets, `GND_AUDIO` y `GND_TECLADO`, unidas en un único punto (PH2-11) con un componente Net Tie.

## Teclado: multiplexado del CTMU

El CTMU es una fuente de corriente interna conectada al condensador de muestreo del ADC: carga el pin que el ADC esté muestreando. El multiplexor interno del ADC elige AN1 (chip A) o AN2 (chip B), y cada 74HC4051 elige uno de sus 8 electrodos con S0-S2, comunes a los dos chips.

| Pin del 74HC4051 | Señal | Conexión |
| --- | --- | --- |
| 16 (VCC) | Alimentación | +3V3, con 100 nF a GND junto al pin |
| 8 (GND) | Masa | GND_TECLADO |
| 7 (VEE) | Alimentación negativa | GND_TECLADO |
| 6 (E) | Habilitación (activa a nivel bajo) | GND_TECLADO |
| 11 (S0) | Selección, bit 0 | RB12 (PH2-10), común a los dos chips |
| 10 (S1) | Selección, bit 1 | RB13 (PH2-7), común |
| 9 (S2) | Selección, bit 2 | RB14 (PH2-5), común |
| 3 (Z) | Común analógico | Chip A → RA1/AN1 (PH2-2); chip B → RB0/AN2 (PH2-6) |
| 13, 14, 15, 12, 1, 5, 2, 4 | Y0 a Y7 | Electrodos, en ese orden |

| Canal | Chip A | Chip B |
| --- | --- | --- |
| Y0 | Do | Sol# |
| Y1 | Do# | La |
| Y2 | Re | La# |
| Y3 | Re# | Si |
| Y4 | Mi | Octava + |
| Y5 | Fa | Octava − |
| Y6 | Fa# | Timbre |
| Y7 | Sol | Arpegio |

La asignación es libre: el firmware traduce canal a tecla con una tabla.

## Etapa de salida

BJT en seguidor de emisor: el potenciómetro divide la señal mezclada y la tensión del cursor fija la amplitud en el altavoz. Se usa un BJT y no un MOSFET porque en seguidor solo pierde unos 0,7 V; un MOSFET perdería su tensión umbral (1-2,5 V) y con 3,3 V apenas quedaría margen.

| Desde | Hasta |
| --- | --- |
| RB11 (PH2-12), voz 1 | Resistencia de mezcla (≈ Rpot/10, mínimo 220 Ω) → nodo de mezcla |
| RB9 (PH2-13), voz 2 | Resistencia de mezcla (algo mayor si el bajo debe sonar más bajo) → nodo de mezcla |
| Nodo de mezcla | Extremo 1 del potenciómetro |
| Extremo 3 del potenciómetro | GND_AUDIO |
| Cursor del potenciómetro | Base del transistor |
| Colector | +5V (PH2-9), con 470 µF a GND_AUDIO |
| Emisor | Resistencia de 10-15 Ω, 1 W → altavoz + |
| Altavoz − | GND_AUDIO |
| Diodo 1N4148 / 1N5819 | Ánodo a GND_AUDIO, cátodo a altavoz + |

- Potenciómetro de 1-4,7 kΩ → BC337. De 10 kΩ o más → Darlington BC517. Por debajo de 1 kΩ no sirve.
- Corriente de unos 110-125 mA de pico (55-60 mA de media al 50 %).
- RB8 (PH2-14) queda como entrada sin conectar: el MCP23017 de la placa sigue unido a RB8 y RB9, y con RB8 fija nunca recibe reloj.
