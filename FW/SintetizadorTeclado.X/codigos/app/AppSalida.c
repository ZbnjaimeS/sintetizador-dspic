/*==============================================================================
 * Titulo: AppSalida.c
 * Autor: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Genera la nota con el Output Compare 1 en modo PWM (edge-aligned) por el
 *  pin RB11 (PH2-12). El hardware genera la onda solo: la CPU unicamente
 *  escribe los registros cuando cambia la nota.
 *
 *  - Reloj del OC1: Timer2 con prescaler 1:64 -> 1.093.750 cuentas/s
 *  - OC1RS = periodo de la nota - 1  (frecuencia del PWM = frecuencia de la nota)
 *  - OC1R  = periodo / 2             (onda cuadrada, 50 %)
 *  - Silencio: OC1R = 0 (ciclo de trabajo 0 %, pin siempre a 0)
 *
 *  Ejemplo: La4 = 440 Hz -> 1.093.750 / 440 = 2486 cuentas
 *           -> OC1RS = 2485, OC1R = 1243
 * -----------------------------------------------------------------------------
 */

#include <xc.h>
#include <stdint.h>
#include "definiciones_SW.h"
#include "AppSalida.h"

#define OC_MODO_PWM_EDGE        6           // OCM = 110: PWM edge-aligned
#define OC_RELOJ_TIMER2         0           // OCTSEL = 000: reloj de Timer2
#define OC_SINCRONIZADO_PROPIO  0x1F        // SYNCSEL = 11111: periodo = OC1RS
#define PPS_FUNCION_OC1         0x10        // Codigo de salida remapeable de OC1
#define T2_PRESCALER_1_64       2           // TCKPS = 10: 1:64

//------------------------------------------------------------------------------
//  Asigna OC1 al pin RP43 (RB11) con el PPS.
//
//  IMPORTANTE: se llama ANTES de SYSTEM_Initialize(). Con el bit de
//  configuracion IOL1WAY = ON el PPS solo se puede bloquear una vez, y ese
//  bloqueo lo hace PIN_MANAGER_Initialize() de MCC. Despues del reset el PPS
//  esta desbloqueado, asi que aqui se puede escribir sin desbloquearlo, y MCC
//  lo bloquea despues junto con sus pines (no toca RPOR4).
//
//  Cuando se anada OC1 en el Pin Manager de MCC (OC1 -> RB11), esta funcion
//  sobra y se puede quitar del main.
//------------------------------------------------------------------------------
void SALIDA_AsignarPines(void)
{
    RPOR4bits.RP43R = PPS_FUNCION_OC1;      // RB11 -> OC1
}

//------------------------------------------------------------------------------
//  Configura Timer2 y OC1. La salida arranca en silencio.
//------------------------------------------------------------------------------
void SALIDA_Inicializar(void)
{
    //--- Pin RB11 como salida digital a 0 ---//
    LATBbits.LATB11 = 0;
    TRISBbits.TRISB11 = 0;

    //--- Timer2: solo da el reloj al OC1 (sin interrupcion) ---//
    T2CON = 0x0000;                         // Timer2 parado y con reloj interno (Fcy)
    T2CONbits.TCKPS = T2_PRESCALER_1_64;    // 70 MHz / 64 = 1.093.750 Hz
    TMR2 = 0;
    PR2 = 0xFFFF;                           // Cuenta libre: el periodo lo marca OC1RS
    IEC0bits.T2IE = 0;
    T2CONbits.TON = 1;

    //--- OC1: se configura parado y se arranca al final ---//
    OC1CON1 = 0x0000;                       // OCM = 000: modulo parado
    OC1CON2 = 0x0000;
    OC1CON1bits.OCTSEL = OC_RELOJ_TIMER2;   // Reloj del OC1 = Timer2
    OC1CON2bits.SYNCSEL = OC_SINCRONIZADO_PROPIO; // El periodo lo marca OC1RS
    OC1RS = 0xFFFF;                         // Periodo cualquiera mientras hay silencio
    OC1R = 0;                               // 0 %: pin a 0 (silencio)
    OC1TMR = 0;
    OC1CON1bits.OCM = OC_MODO_PWM_EDGE;     // Arrancar el PWM
}

//------------------------------------------------------------------------------
//  Toca una nota. periodo = cuentas de Timer2 de un ciclo de la nota
//------------------------------------------------------------------------------
void SALIDA_Tocar(uint16_t periodo)
{
    if (periodo > 1)
    {
        OC1RS = periodo - 1;                // Frecuencia de la nota
        OC1R = periodo >> 1;                // Mitad del periodo a 1: onda cuadrada
        OC1TMR = 0;                         // Empezar el ciclo desde 0: si el contador
                                            // iba por encima del nuevo OC1RS, tendria
                                            // que dar la vuelta entera (65535 cuentas)
    }
}

//------------------------------------------------------------------------------
//  Silencio: ciclo de trabajo 0 %, el pin se queda a 0
//------------------------------------------------------------------------------
void SALIDA_Silencio(void)
{
    OC1R = 0;
}
