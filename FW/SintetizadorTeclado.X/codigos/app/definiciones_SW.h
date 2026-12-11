/*==============================================================================
 * Titulo: definiciones_SW.h
 * Autor: Jaime Espinosa
 * Colaboradores: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Constantes de software del sintetizador (LED1, CTMU, notas y salida).
 *  Convenciones de codigo: ver FW/README.md
 * -----------------------------------------------------------------------------
 */

#ifndef DEFINICIONES_SW_H
#define DEFINICIONES_SW_H

//------------------------------------------------------------------------------
//  Temporizacion: 1 tick = 5 ms (TMR1: prescaler 1:8, PR1 = 43749)
//------------------------------------------------------------------------------
#define TICKS_LED1_ON           10          // Ticks de LED1 encendido --> 50 ms
#define TICKS_LED1_FIN          100         // Ticks del ciclo de LED1 --> 500 ms

//------------------------------------------------------------------------------
//  CTMU: prueba de un electrodo en RA1/AN1 (PH2-2)
//------------------------------------------------------------------------------
#define CTMU_CANAL_ADC          1           // Entrada AN1
#define CTMU_IRNG               2           // Rango de corriente: comprobar en CTMUICON
#define CTMU_CICLOS_DESCARGA    140         // 2 us a 70 MIPS
#define CTMU_CICLOS_CARGA       700         // 10 us a 70 MIPS: ajustar
#define CTMU_ESPERA_MAX_ADC     1000        // Iteraciones maximas esperando al ADC
#define CTMU_LECTURA_ERROR      0xFFFF      // Lectura no valida (ADC sin terminar)

//------------------------------------------------------------------------------
//  Reloj de instrucciones: Fosc = 140 MHz -> Fcy = 70 MHz
//------------------------------------------------------------------------------
#define FCY                     70000000UL

//------------------------------------------------------------------------------
//  Salida de audio: OC1 en PWM por RB11 (PH2-12), reloj Timer2 a 1:64
//      Frecuencia de Timer2 = 70 MHz / 64 = 1.093.750 Hz
//      Periodo de la nota (cuentas) = 1.093.750 / f
//------------------------------------------------------------------------------
#define SALIDA_PRESCALER_T2     64UL        // Prescaler de Timer2 (TCKPS = 2)
#define SALIDA_FREC_T2          (FCY / SALIDA_PRESCALER_T2)

//--- Cuentas de una nota a partir de su frecuencia en centesimas de Hz ---//
//  Ejemplo: Do3 = 130,81 Hz -> NOTAS_CUENTAS(13081) = 8361 cuentas (redondeado)
#define NOTAS_CUENTAS(f100)     ((uint16_t)(((SALIDA_FREC_T2 * 100UL) + ((f100) / 2UL)) / (f100)))

//------------------------------------------------------------------------------
//  Notas: 13 teclas del PC, de Do4 a Do5 (La4 = 440 Hz)
//------------------------------------------------------------------------------
#define NOTAS_NUM               13          // Notas de la tabla
#define NOTAS_NINGUNA           0xFF        // La tecla no es una nota
#define NOTAS_OCTAVA            4           // Octava de la tabla (para el nombre)

#endif /* DEFINICIONES_SW_H */
