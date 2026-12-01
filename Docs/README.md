# Docs — Documentación

| Archivo / carpeta | Contenido |
| --- | --- |
| `resumen-tecnico.md` | Resumen técnico del proyecto para la clase |
| `pruebas/registro-pruebas.md` | Registro de las pruebas del teclado capacitivo y de la etapa de salida |
| `memoria/` | Material para la memoria y la presentación (capturas, fotos, diagramas) |

## Referencias

- [dsPIC33EP256GP502 (página del producto, datasheet y errata)](https://www.microchip.com/en-us/product/dspic33ep256gp502)
- Datasheets de 74HC4051, BC337 / BC517 y 1N4148 / 1N5819 del fabricante que se compre.
- Apuntes de la asignatura, Unidad 2 (*Programming and Debugging in Embedded Systems*), y anexos del Lab1 con el esquemático de la placa. No se suben al repositorio: son material del profesor.

## Notas de la errata relevantes

- AN0 y AN3 necesitan un bit de CMxCON para muestrear señales externas: por eso el teclado usa AN1 y AN2.
