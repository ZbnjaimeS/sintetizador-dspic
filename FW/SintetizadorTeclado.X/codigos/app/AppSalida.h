/*==============================================================================
 * Titulo: AppSalida.h
 * Autor: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Salida de audio por PWM (OC1 en RB11, PH2-12)
 * -----------------------------------------------------------------------------
 */

#ifndef APPSALIDA_H
#define APPSALIDA_H

#include <stdint.h>

//--- Funciones ---//
void SALIDA_AsignarPines(void);             // PPS de OC1: llamar ANTES de SYSTEM_Initialize()
void SALIDA_Inicializar(void);              // Timer2 + OC1 en PWM, en silencio
void SALIDA_Tocar(uint16_t periodo);        // Periodo de la nota en cuentas de Timer2
void SALIDA_Silencio(void);

#endif /* APPSALIDA_H */
