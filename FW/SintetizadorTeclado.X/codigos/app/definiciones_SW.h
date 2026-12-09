/*==============================================================================
 * Titulo: definiciones_SW.h
 * Autor: Jaime Espinosa
 * Fecha: 09/12/2026
 * Version: V0.1.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Constantes de software del sintetizador (LED1 y CTMU).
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

#endif /* DEFINICIONES_SW_H */
