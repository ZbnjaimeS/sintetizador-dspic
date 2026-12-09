/*==============================================================================
 * Titulo: main.c
 * Autor: Jaime Espinosa Molina
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Sintetizador monofonico con teclado capacitivo (proyecto final de
 *  Sistemas Embebidos, MUIIR - UEx). Proyecto base generado con MCC.
 *
 *  Version actual: prueba de medida capacitiva de un electrodo en RA1/AN1
 *  con el CTMU; cada lectura se envia por UART1 (FW/tools/ctmu_monitor.py).
 *
 *  Convenciones de codigo: ver FW/README.md
 * -----------------------------------------------------------------------------
 */

#include "mcc_generated_files/system.h"
#include "mcc_generated_files/tmr1.h"
#include "codigos/app/AppTMR1.h"
#include "codigos/app/VarGlobales.h"
#include "codigos/app/AppCTMU.h"

//------------------------------------------------------------------------------
//  Programa principal
//------------------------------------------------------------------------------
int main(void)
{
    //--- Inicializacion del dispositivo (MCC) y de la aplicacion ---//
    SYSTEM_Initialize();
    VAR_Inicializar();
    CTMU_Inicializar();

    //--- RSI de TMR1: la nuestra en lugar de la de MCC ---//
    TMR1_SetInterruptHandler(&RSI_TMR1);

    //--- Bucle principal ---//
    while (1)
    {
        if (flagTickCTMU != 0)
        {
            flagTickCTMU = 0;
            CTMU_Tarea();                   // Cada tick (5 ms): una medida y un envio por UART1
        }
    }
}
