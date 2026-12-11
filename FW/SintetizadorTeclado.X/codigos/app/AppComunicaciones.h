/*==============================================================================
 * Titulo: AppComunicaciones.h
 * Autor: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Comandos por UART1 para tocar notas desde el teclado del PC
 * -----------------------------------------------------------------------------
 */

#ifndef APPCOMUNICACIONES_H
#define APPCOMUNICACIONES_H

//--- Funciones ---//
void COM_EnviarTexto(const char *texto);    // Envia una cadena por UART1
void COM_Bienvenida(void);                  // Mensaje de arranque con las teclas
void COM_Tarea(void);                       // Atiende un comando si ha llegado alguno

#endif /* APPCOMUNICACIONES_H */
