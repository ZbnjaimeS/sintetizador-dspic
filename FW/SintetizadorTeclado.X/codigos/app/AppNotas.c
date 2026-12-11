/*==============================================================================
 * Titulo: AppNotas.c
 * Autor: Juan Benavides
 * Fecha: 11/12/2026
 * Version: V0.2.0
 * -----------------------------------------------------------------------------
 * Descripcion:
 *  Tabla de notas de la octava 4 (Do4 a Do5) en cuentas de Timer2.
 *
 *  Teclas del PC (como un piano):   w e   t y u
 *                                  a s d f g h j k
 *      a = Do, w = Do#, s = Re, e = Re#, d = Mi, f = Fa, t = Fa#, g = Sol,
 *      y = Sol#, h = La, u = La#, j = Si, k = Do de la octava siguiente
 * -----------------------------------------------------------------------------
 */

#include <stdint.h>
#include "definiciones_SW.h"
#include "AppNotas.h"

#define ASCII_CERO              0x30        // Caracter '0'
#define LONG_NOMBRE             8           // "Sol#4" + fin de cadena, con margen

//--- Teclas del PC, en el mismo orden que la tabla de cuentas ---//
static const uint8_t teclas[NOTAS_NUM] = {
    'a', 'w', 's', 'e', 'd', 'f', 't', 'g', 'y', 'h', 'u', 'j', 'k'
};

//--- Nombres de las notas (sin octava) ---//
static const char *const nombres[NOTAS_NUM] = {
    "Do", "Do#", "Re", "Re#", "Mi", "Fa", "Fa#", "Sol", "Sol#", "La", "La#", "Si", "Do"
};

//--- Cuentas de Timer2 de cada nota (frecuencia x 100) ---//
static const uint16_t cuentas[NOTAS_NUM] = {
    NOTAS_CUENTAS(26163),   // Do4   261,63 Hz
    NOTAS_CUENTAS(27718),   // Do#4  277,18 Hz
    NOTAS_CUENTAS(29366),   // Re4   293,66 Hz
    NOTAS_CUENTAS(31113),   // Re#4  311,13 Hz
    NOTAS_CUENTAS(32963),   // Mi4   329,63 Hz
    NOTAS_CUENTAS(34923),   // Fa4   349,23 Hz
    NOTAS_CUENTAS(36999),   // Fa#4  369,99 Hz
    NOTAS_CUENTAS(39200),   // Sol4  392,00 Hz
    NOTAS_CUENTAS(41530),   // Sol#4 415,30 Hz
    NOTAS_CUENTAS(44000),   // La4   440,00 Hz
    NOTAS_CUENTAS(46616),   // La#4  466,16 Hz
    NOTAS_CUENTAS(49388),   // Si4   493,88 Hz
    NOTAS_CUENTAS(52325)    // Do5   523,25 Hz
};

static char nombreCompleto[LONG_NOMBRE];        // Nombre con octava, por ejemplo "La4"

//------------------------------------------------------------------------------
//  Devuelve las cuentas de Timer2 de un ciclo de la nota.
//  Ejemplo: La4 = 440 Hz -> 1.093.750 / 440 = 2486 cuentas
//------------------------------------------------------------------------------
uint16_t NOTAS_Periodo(uint8_t indice)
{
    uint16_t periodo = 0;

    if (indice < NOTAS_NUM)
    {
        periodo = cuentas[indice];
    }

    return periodo;
}

//------------------------------------------------------------------------------
//  Busca una tecla del PC en la tabla. Devuelve su indice o NOTAS_NINGUNA
//------------------------------------------------------------------------------
uint8_t NOTAS_Buscar(uint8_t tecla)
{
    uint8_t i;
    uint8_t indice = NOTAS_NINGUNA;

    for (i = 0; i < NOTAS_NUM; i++)
    {
        if (teclas[i] == tecla)
        {
            indice = i;
        }
    }

    return indice;
}

//------------------------------------------------------------------------------
//  Devuelve el nombre de la nota con su octava, por ejemplo "La4".
//  La ultima tecla (Do) ya es de la octava siguiente: "Do5".
//------------------------------------------------------------------------------
const char *NOTAS_Nombre(uint8_t indice)
{
    const char *origen;
    uint8_t n = 0;
    uint8_t numOctava = NOTAS_OCTAVA;

    if (indice >= NOTAS_NUM)
    {
        nombreCompleto[0] = 0;
    }
    else
    {
        //--- Copiar el nombre de la nota ---//
        origen = nombres[indice];
        while ((origen[n] != 0) && (n < (LONG_NOMBRE - 2)))
        {
            nombreCompleto[n] = origen[n];
            n++;
        }

        //--- Anadir el numero de octava ---//
        if (indice == (NOTAS_NUM - 1))
        {
            numOctava++;                    // El Do de la tecla 'k' es una octava mas alto
        }
        nombreCompleto[n] = (char)(ASCII_CERO + numOctava);
        nombreCompleto[n + 1] = 0;
    }

    return nombreCompleto;
}
