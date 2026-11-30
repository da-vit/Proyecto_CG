// ============================================================
// buildings.cpp 
// primera entrega : edificios, ventanas, techos y letreros (scan-line).
// segunda entrega : DISTORSION (shear en X) del edificio azul.
//   M = T(0, 96) * Sh_x(shx) * T(0, -96)
//   1) T(0,-96): baja la base del edificio a y = 0
//   2) Sh_x    : inclina -> x' = x + shx*y, y' = y
//   3) T(0, 96): lo sube a su lugar
//   Asi se inclina pero la base no se mueve.
// ============================================================

#include <cstdio>
#include <string>
#include "objects.h"
#include "scene.h"
#include "config.h"
#include "types.h"
#include "matriz.h"
#include "animacion.h"

namespace {
// ------------------------------------------------------------
// agregarVentanas: cuadricula de ventanas dentro de un edificio
//   (x, y) = esquina inferior izquierda del edificio
// ------------------------------------------------------------
void agregarVentanas(const std::string& nombre, int x, int y, int ancho, int alto,
                     int columnas, int filas)
{
    const int anchoVentana = 5;     // tamano de cada ventana
    const int altoVentana  = 6;

    // espacio libre repartido igual entre las ventanas
    const int separacionX = (ancho - columnas * anchoVentana) / (columnas + 1);
    const int separacionY = (alto  - filas    * altoVentana)  / (filas + 1);
    if (separacionX < 1 || separacionY < 1) return;   // no caben

    const Color encendida = colorRGB(255, 235, 130);  // amarillo
    const Color vidrio    = colorRGB(120, 175, 220);  // azul de cristal
    const Color borde     = colorRGB(50, 70, 110);

    for (int fila = 0; fila < filas; fila++) {
        for (int col = 0; col < columnas; col++) {
            const int vx = x + separacionX + col * (anchoVentana + separacionX);   // x de la ventana
            const int vy = y + separacionY + fila * (altoVentana + separacionY);   // y de la ventana

            // una de cada cuatro ventanas encendida
            const Color color = ((fila * 2 + col) % 4 == 0) ? encendida : vidrio;

            g_escena.agregarRectangulo(nombre + " - ventana", vx, vy,
                                       anchoVentana, altoVentana, color, true, borde);
        }
    }
}

// ------------------------------------------------------------
// agregarTechoCristal: trapecio encima del edificio (scan-line)
// ------------------------------------------------------------
void agregarTechoCristal(const std::string& nombre, int x, int yTope, int ancho)
{
    const Color cristal = colorRGB(205, 225, 240);
    const Color borde   = colorRGB(60, 80, 110);

    g_escena.agregarPoligono(nombre + " - techo",
        { {x, yTope}, {x + ancho - 1, yTope},            // abajo: ancho del edificio
          {x + ancho - 7, yTope + 8}, {x + 7, yTope + 8} },  // arriba: mas angosto
        cristal, true, borde);
}

// ------------------------------------------------------------
// agregarEdificio: cuerpo + ventanas (+ techo si conTecho)
// ------------------------------------------------------------
void agregarEdificio(const std::string& nombre, int x, int ancho, int alto,
                     Color color, int columnas, int filas, bool conTecho)
{
    const Color contorno = colorRGB(40, 50, 70);

    g_escena.agregarRectangulo(nombre, x, Y_BASE_EDIFICIOS, ancho, alto, color,
                               true, contorno);                                    // cuerpo
    agregarVentanas(nombre, x, Y_BASE_EDIFICIOS, ancho, alto, columnas, filas);   // ventanas

    if (conTecho)
        agregarTechoCristal(nombre, x, Y_BASE_EDIFICIOS + alto, ancho);           // techo
}

// ------------------------------------------------------------
// agregarLetrero: cartel sobre la azotea
//   tablero = rectangulo relleno, patas = 2 lineas, texto = segmentos
//   cx = centro del letrero, yBase = azotea
// ------------------------------------------------------------
void agregarLetrero(const std::string& texto, int cx, int yBase,
                    Color fondo, Color colorTexto)
{
    const Color borde = colorRGB(40, 40, 45);

    const int anchoTexto = Escena::anchoTexto(texto);
    const int ancho      = anchoTexto + 6;          // 3 celdas de margen a cada lado
    const int alto       = 9;
    const int xIzq       = cx - ancho / 2;
    const int yTablero   = yBase + 3;               // las patas miden 3 celdas

    // patas
    g_escena.agregarLinea("Letrero " + texto + " - pata", xIzq + 3, yBase,
                          xIzq + 3, yTablero, borde);
    g_escena.agregarLinea("Letrero " + texto + " - pata", xIzq + ancho - 4, yBase,
                          xIzq + ancho - 4, yTablero, borde);

    // tablero y texto centrado
    g_escena.agregarRectangulo("Letrero " + texto, xIzq, yTablero, ancho, alto,
                               fondo, true, borde);
    g_escena.agregarTexto("Letrero " + texto + " - letra", texto,
                          cx - anchoTexto / 2, yTablero + 2, colorTexto);
}

} // namespace

// ------------------------------------------------------------
// dibujarEdificios: arma todos los edificios (declarada en objects.h)
// ------------------------------------------------------------
void dibujarEdificios()
{
    const int Y = Y_BASE_EDIFICIOS;     // suelo de los edificios (y = 96)

    //                nombre               x    ancho alto  color                    col fil techo
    // sale un poco por la izquierda (prueba de recorte)
    agregarEdificio("Edificio crema",     -12,  46,   60, colorRGB(232, 222, 190),  4,  5, false);

    // hotel con letrero
    agregarEdificio("Hotel",               30,  44,   78, colorRGB(235, 238, 242),  4,  6, false);
    agregarLetrero("HOTEL", 30 + 44 / 2, Y + 78, colorRGB(200, 40, 60), colorRGB(255, 255, 255));

    // el mas alto, con techo de cristal
    agregarEdificio("Edificio torre",      78,  36,  108, colorRGB( 70, 110, 190),  3,  9, true);

    // banco: bajo para no tapar el sol
    agregarEdificio("Banco",              118,  42,   68, colorRGB(195, 200, 210),  4,  5, false);
    agregarLetrero("BANCO", 118 + 42 / 2, Y + 68, colorRGB(30, 90, 60), colorRGB(255, 230, 120));

    // ---------- DISTORSION del edificio azul ----------
    const double    shx = deformacionEdificio();      // inclinacion actual (-0.15 a 0.15)
    const Matriz3x3 M   = componer({ traslacion(0, Y), deformacionX(shx), traslacion(0, -Y) });   // T(0,96)*Sh_x*T(0,-96)
    g_escena.establecerMatriz(M);       // lo que se agregue ahora se multiplica por M
    agregarEdificio("Edificio azul",      166,  40,   92, colorRGB( 60,  95, 170),  3,  7, true);
    g_escena.restablecerMatriz();       // los demas edificios ya no se inclinan

    // tecla M: muestra la matriz en consola
    if (g_animacion.imprimirMatrices) {
        imprimirMatriz("[5] DISTORSION - Edificio azul:  M = T(0,96) * Sh_x(shx) * T(0,-96)", M);
        const PuntoF esquina = transformar(M, { 166, 96 + 91 });   // esquina de arriba a la izquierda
        std::printf("    shx = %.3f | esquina (166, 187) -> (%.2f, %.2f)  (la base y = 96 no se mueve)\n",
                    shx, esquina.x, esquina.y);
    }
    // ---------------------------------------------------

    // cafe
    agregarEdificio("Cafe",               210,  34,   66, colorRGB(240, 232, 205),  3,  5, false);
    agregarLetrero("CAFE", 210 + 34 / 2, Y + 66, colorRGB(110, 70, 40), colorRGB(255, 240, 210));

    // tienda: rosa y angosta
    agregarEdificio("Tienda",             248,  26,   86, colorRGB(215, 110, 125),  2,  7, false);
    agregarLetrero("TIENDA", 248 + 26 / 2, Y + 86, colorRGB(255, 215, 80), colorRGB(120, 30, 50));

    // sale un poco por la derecha (prueba de recorte)
    agregarEdificio("Edificio gris der.", 278,  50,   58, colorRGB(175, 180, 195),  4,  4, false);
}
