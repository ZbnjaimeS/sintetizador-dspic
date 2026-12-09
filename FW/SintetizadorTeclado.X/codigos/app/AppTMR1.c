/*==============================================================================
 * Titulo: AppTMR1.c
 * Autor: Jaime Espinosa
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Aplicacion del Timer 1: su RSI (callback de MCC) se ejecuta cada tick de
 *  5 ms. Atiende el LED1 y avisa al bucle principal para medir con el CTMU.
 * -----------------------------------------------------------------------------
 */

#include "AppTMR1.h"
#include "AppLED.h"
#include "VarGlobales.h"

//------------------------------------------------------------------------------
//  RSI de TMR1 (se registra en main con TMR1_SetInterruptHandler)
//------------------------------------------------------------------------------
void RSI_TMR1(void)
{
    LED_Tarea();
    flagTickCTMU = 1;                       // La medida se hace en el bucle principal
}
