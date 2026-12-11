/*==============================================================================
 * Titulo: AppNotas.h
 * Autor: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Tabla de notas: periodo del PWM de cada nota y nombre de la nota para
 *  mostrarlo por UART
 * -----------------------------------------------------------------------------
 */

#ifndef APPNOTAS_H
#define APPNOTAS_H

#include <stdint.h>

//--- Funciones ---//
uint16_t NOTAS_Periodo(uint8_t indice);     // Cuentas de Timer2 de un ciclo de la nota
uint8_t NOTAS_Buscar(uint8_t tecla);        // Tecla del PC -> indice de nota (o NOTAS_NINGUNA)
const char *NOTAS_Nombre(uint8_t indice);   // Nombre de la nota, por ejemplo "La4"

#endif /* APPNOTAS_H */
