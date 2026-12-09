/*==============================================================================
 * Titulo: AppCTMU.c
 * Autor: Jaime Espinosa
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Prueba de medida capacitiva de un electrodo conectado a RA1/AN1 (PH2-2).
 *  Cada medida: descarga -> carga a corriente constante durante un tiempo
 *  fijo -> conversion de 12 bits. El resultado se envia por UART1 en ASCII,
 *  un valor por linea, para verlo con FW/tools/ctmu_monitor.py
 *
 *  V = I * t / C  ->  con el dedo C aumenta y la lectura baja
 * -----------------------------------------------------------------------------
 */

#include <xc.h>
#include <stdint.h>
#include <libpic30.h>
#include "../../mcc_generated_files/interrupt_manager.h"
#include "../../mcc_generated_files/uart1.h"
#include "definiciones_SW.h"
#include "AppCTMU.h"

#define ASCII_CERO              0x30        // Caracter '0'
#define ASCII_LF                0x0A        // Salto de linea
#define NUM_DIGITOS             5           // Digitos maximos de un uint16_t

static uint16_t CTMU_Medir(void);
static void UART1_EnviarNumero(uint16_t valor);

//------------------------------------------------------------------------------
//  Configuracion inicial del CTMU y del canal del ADC.
//  El ADC viene configurado por MCC: 12 bits, muestreo y conversion manuales
//  (SSRC = 0, ASAM = 0) y sin interrupcion.
//------------------------------------------------------------------------------
void CTMU_Inicializar(void)
{
    //--- CTMU apagado mientras se configura ---//
    CTMUCON1 = 0x0000;                      // EDGEN = 0: flancos por software
    CTMUCON2 = 0x0000;                      // EDG1STAT = EDG2STAT = 0: corriente parada

    //--- Corriente de carga ---//
    CTMUICON = 0x0000;
    CTMUICONbits.IRNG  = CTMU_IRNG;         // Rango de corriente
    CTMUICONbits.ITRIM = 0;                 // Sin ajuste fino

    //--- Canal del ADC: AN1 (RA1) en la entrada positiva de CH0 ---//
    AD1CHS0bits.CH0SA = CTMU_CANAL_ADC;
    AD1CHS0bits.CH0NA = 0;                  // Entrada negativa = AVss

    //--- Encender el CTMU ---//
    CTMUCON1bits.CTMUEN = 1;
}

//------------------------------------------------------------------------------
//  Mide el electrodo. Devuelve el resultado del ADC (0-4095) o
//  CTMU_LECTURA_ERROR si la conversion no termina a tiempo.
//------------------------------------------------------------------------------
static uint16_t CTMU_Medir(void)
{
    uint16_t espera = 0;
    uint16_t lectura;

    //--- 1) Conectar el S&H al pin (SAMP = 1) y descargar el electrodo ---//
    AD1CON1bits.SAMP = 1;
    CTMUCON1bits.IDISSEN = 1;               // Salida de la fuente a masa
    __delay32(CTMU_CICLOS_DESCARGA);
    CTMUCON1bits.IDISSEN = 0;

    //--- 2) Carga a corriente constante durante un tiempo fijo ---//
    //  Sin interrupciones: cualquier variacion del tiempo es ruido en la medida
    INTERRUPT_GlobalDisable();
    CTMUCON2bits.EDG1STAT = 1;              // EDG1STAT != EDG2STAT -> corriente ON
    __delay32(CTMU_CICLOS_CARGA);
    CTMUCON2bits.EDG1STAT = 0;              // Corriente OFF
    INTERRUPT_GlobalEnable();

    //--- 3) Fin del muestreo (SAMP = 0): empieza la conversion ---//
    AD1CON1bits.SAMP = 0;

    //--- 4) Espera acotada al fin de la conversion ---//
    while ((AD1CON1bits.DONE == 0) && (espera < CTMU_ESPERA_MAX_ADC))
    {
        espera++;
    }

    if (AD1CON1bits.DONE != 0)
    {
        lectura = ADC1BUF0;
        AD1CON1bits.DONE = 0;
    }
    else
    {
        lectura = CTMU_LECTURA_ERROR;       // El ADC no ha terminado: lectura no valida
    }

    return lectura;
}

//------------------------------------------------------------------------------
//  Envia un numero en ASCII seguido de salto de linea
//------------------------------------------------------------------------------
static void UART1_EnviarNumero(uint16_t valor)
{
    uint8_t  digitos[NUM_DIGITOS];
    uint8_t  n = 0;
    uint16_t resto = valor;

    //--- Digitos de menor a mayor peso ---//
    do
    {
        digitos[n] = (uint8_t)(ASCII_CERO + (resto % 10));
        n++;
        resto = resto / 10;
    } while (resto > 0);

    //--- Envio de mayor a menor peso ---//
    while (n > 0)
    {
        n--;
        UART1_Write(digitos[n]);
    }

    UART1_Write((uint8_t)ASCII_LF);
}

//------------------------------------------------------------------------------
//  Tarea periodica: una medida por tick de TMR1 (5 ms) y envio por UART1
//------------------------------------------------------------------------------
void CTMU_Tarea(void)
{
    uint16_t lectura = CTMU_Medir();

    UART1_EnviarNumero(lectura);
}
