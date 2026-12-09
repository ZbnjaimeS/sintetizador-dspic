# Instrucciones para asistentes de IA

Este archivo es para cualquier IA conectada al repositorio (Claude, Copilot, Codex, Cursor...). Las personas del grupo también pueden leerlo: resume las normas que hay que seguir al tocar el código.

## Proyecto

Sintetizador monofónico con teclado capacitivo sobre un dsPIC33EP256GP502 (proyecto final de Sistemas Embebidos, MUIIR, UEx). Firmware en `FW/` (MPLAB X, XC16, MCC classic), esquemático en `HW/` (Altium) y documentación en `Docs/`.

## Normas obligatorias al modificar código

1. **Convenciones:** sigue `FW/README.md` (nombres, estilo y versiones). Comentarios en castellano, solo ASCII.
2. **No edites `mcc_generated_files/`:** ese código lo genera MCC.
3. **Cabecera de cada archivo que modifiques:**
   - No cambies la línea `Autor`.
   - Añade el nombre de la persona que te pide el cambio (nombre y primer apellido) a la línea `Colaboradores`, justo debajo de `Autor`. Si la línea no existe, créala. Si ya figura, o es el propio autor, no la repitas. Nunca pongas el nombre de la IA.
   - Para saber quién es, usa `git config user.name`; si no está claro, pregúntaselo antes de escribirlo.
   - Actualiza `Fecha` y `Version` según el apartado "Versiones" de `FW/README.md`: `main.c` siempre, el resto solo si lo modificas.
4. **Commits:** el *summary* empieza por `FW - VX.Y.Z: ` cuando el cambio es de firmware.

Ejemplo de cabecera tras una modificación:

```c
/*==============================================================================
 * Titulo: AppCTMU.c
 * Autor: Jaime Espinosa
 * Colaboradores: Nombre Apellido
 * Fecha: dd/mm/aaaa
 * Version: VX.Y.Z
 * -----------------------------------------------------------------------------
```
