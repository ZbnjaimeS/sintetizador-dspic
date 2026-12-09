/*==============================================================================
 * Titulo: VarGlobales.c
 * Autor: Jaime Espinosa
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Define las variables globales y sus valores iniciales
 * -----------------------------------------------------------------------------
 */

#include <stdint.h>
#include "VarGlobales.h"
#include "definiciones_SW.h"

//--- Variables ---//
uint16_t contadorTicksLED1 = 0;            // Contador de ticks de LED1
uint16_t numTicksLED1 = 0;                 // Ticks de LED1 encendido
volatile uint8_t flagTickCTMU = 0;         // Bandera: tick de TMR1 pendiente de medida CTMU

//------------------------------------------------------------------------------
//  Inicializa las variables:
//      - LED1: 10 ticks encendido (50 ms) en un ciclo de 100 ticks (500 ms)
//------------------------------------------------------------------------------
void VAR_Inicializar(void)
{
    numTicksLED1 = TICKS_LED1_ON;
    contadorTicksLED1 = numTicksLED1;
}
