# Placa del teclado

Recorte de PCB virgen de doble cara (del laboratorio). Las teclas se recortan en la cara de cobre delantera; la trasera queda entera como plano de masa.

## Distribución de ejemplo (200 × 80 mm)

| Elemento | Medidas | Notas |
| --- | --- | --- |
| Teclas naturales (Do a Si) | 16 × 22 mm | Fila inferior, separación de 4 mm |
| Sostenidos (Do#, Re#, Fa#, Sol#, La#) | 12 × 18 mm | Fila superior, entre las naturales, como en un piano |
| Teclas de función | 18 × 18 mm | Bloque 2 × 2 a la derecha |
| Tira de masa | Todo el ancho, ~7 mm | Borde frontal, para apoyar la mano |

Adaptad las medidas al recorte disponible, sin bajar de 12-15 mm de lado por tecla ni de 4 mm de separación.

## Fabricación

1. **Cortar a medida:** rayar con cúter y regla por las dos caras y partir sobre el borde de la mesa. Polvo de fibra de vidrio: mascarilla, zona mojada, nada de soplar.
2. **Separar las teclas:** dos cortes paralelos a ~1 mm y levantar la tira de cobre, o fresa de grabar en la Dremel. Quitar todo el cobre que no sea tecla ni tira de masa (sin islas sueltas).
3. **Cara trasera a GND,** nunca flotando: apantalla y añade solo unos 5-6 pF por tecla.
4. **Conexión de cada tecla:** taladro de 1 mm en una esquina y cable desde atrás soldado plano por delante. Retirar el cobre trasero alrededor de cada agujero girando a mano una broca de 3-4 mm.
5. **Masa:** un cable atraviesa la placa y une la tira frontal con el plano trasero; de ahí, un único cable a GND_TECLADO.
6. **Multiplexores:** en un trozo de placa perforada pegado detrás, aislado del plano (cinta o separadores). Cables a las teclas de 5 cm como mucho y de longitudes parecidas.
7. **Acabado:** lija suave, alcohol isopropílico y cinta o acetato fino sobre toda la cara delantera.

## Comprobaciones antes de conectar

- [ ] Sin continuidad entre teclas vecinas
- [ ] Sin continuidad entre cada tecla y la tira de masa
- [ ] Sin continuidad entre cada tecla y el plano trasero
- [ ] Continuidad entre tira de masa, plano trasero y GND_TECLADO
