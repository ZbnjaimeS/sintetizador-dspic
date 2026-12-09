/*==============================================================================
 * Titulo: AppLED.c
 * Autor: Jaime Espinosa
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Controla el LED1 (RB10) como indicador de funcionamiento: se llama en cada
 *  tick de TMR1 y lo enciende durante numTicksLED1 ticks de cada ciclo.
 * -----------------------------------------------------------------------------
 */

#include "../../mcc_generated_files/pin_manager.h"
#include "AppLED.h"
#include "VarGlobales.h"
#include "definiciones_SW.h"

//------------------------------------------------------------------------------
//  Tarea del LED1 (se ejecuta en la RSI de TMR1)
//------------------------------------------------------------------------------
void LED_Tarea(void)
{
    contadorTicksLED1++;                    // Un tick mas

    if (contadorTicksLED1 <= numTicksLED1)
    {
        IO_LED1_SetHigh();                  // LED1 encendido
    }
    else
    {
        IO_LED1_SetLow();                   // LED1 apagado

        if (contadorTicksLED1 >= TICKS_LED1_FIN)
        {
            contadorTicksLED1 = 0;          // Fin del ciclo: reiniciar el contador
        }
    }
}
