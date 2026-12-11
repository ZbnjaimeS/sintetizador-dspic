/*==============================================================================
 * Titulo: AppComunicaciones.c
 * Autor: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Lee las teclas que llegan del PC por UART1 (115200 8N1) y toca la nota:
 *      a w s e d f t g y h u j k -> Do ... Do (ver AppNotas.c)
 *      espacio o 0               -> silencio
 *  Contesta con el nombre de la nota, por ejemplo "Nota La4".
 *
 *  Nota: mientras este activa la prueba del CTMU, por la UART salen tambien
 *  sus medidas (un numero por linea cada 5 ms) mezcladas con estos mensajes.
 * -----------------------------------------------------------------------------
 */

#include <stdint.h>
#include "../../mcc_generated_files/uart1.h"
#include "definiciones_SW.h"
#include "AppNotas.h"
#include "AppSalida.h"
#include "AppComunicaciones.h"

#define ASCII_CR               0x0D        // Retorno de carro
#define ASCII_LF                0x0A        // Salto de linea
#define ASCII_ESPACIO           0x20        // Espacio
#define ASCII_MAYUS_A           0x41        // 'A'
#define ASCII_MAYUS_Z           0x5A        // 'Z'
#define ASCII_A_MINUS           0x20        // Diferencia entre 'A' y 'a'

//------------------------------------------------------------------------------
//  Envia una cadena terminada en 0 por UART1
//------------------------------------------------------------------------------
void COM_EnviarTexto(const char *texto)
{
    uint16_t i = 0;

    while (texto[i] != 0)
    {
        UART1_Write((uint8_t)texto[i]);
        i++;
    }
}

//------------------------------------------------------------------------------
//  Mensaje de arranque con las teclas
//------------------------------------------------------------------------------
void COM_Bienvenida(void)
{
    COM_EnviarTexto("\r\nSintetizador listo (salida OC1 en RB11, PH2-12)\r\n");
    COM_EnviarTexto("Notas: a w s e d f t g y h u j k | espacio = silencio\r\n");
}

//------------------------------------------------------------------------------
//  Atiende un comando del PC, si ha llegado alguno
//------------------------------------------------------------------------------
void COM_Tarea(void)
{
    uint8_t comando;
    uint8_t indice;

    if (UART1_IsRxReady() == false)
    {
        return;                             // No ha llegado nada
    }

    comando = UART1_Read();

    //--- Mayusculas a minusculas ---//
    if ((comando >= ASCII_MAYUS_A) && (comando <= ASCII_MAYUS_Z))
    {
        comando = (uint8_t)(comando + ASCII_A_MINUS);
    }

    //--- Ignorar los saltos de linea que mandan algunos terminales ---//
    if ((comando == ASCII_CR) || (comando == ASCII_LF))
    {
        return;
    }

    if ((comando == ASCII_ESPACIO) || (comando == '0'))
    {
        SALIDA_Silencio();
        COM_EnviarTexto("Silencio\r\n");
    }
    else
    {
        indice = NOTAS_Buscar(comando);

        if (indice != NOTAS_NINGUNA)
        {
            SALIDA_Tocar(NOTAS_Periodo(indice));
            COM_EnviarTexto("Nota ");
            COM_EnviarTexto(NOTAS_Nombre(indice));
            COM_EnviarTexto("\r\n");
        }
        else
        {
            COM_EnviarTexto("Tecla no valida\r\n");
        }
    }
}
