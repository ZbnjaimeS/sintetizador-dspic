/*==============================================================================
 * Titulo: VarGlobales.h
 * Autor: Jaime Espinosa
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Declara las variables globales compartidas entre modulos
 * -----------------------------------------------------------------------------
 */

#ifndef VARGLOBALES_H
#define VARGLOBALES_H

#include <stdint.h>

//--- Variables ---//
extern uint16_t contadorTicksLED1;          // Contador de ticks de LED1
extern uint16_t numTicksLED1;               // Ticks de LED1 encendido
extern volatile uint8_t flagTickCTMU;       // Bandera: tick de TMR1 pendiente de medida CTMU

//--- Funciones ---//
void VAR_Inicializar(void);

#endif /* VARGLOBALES_H */
