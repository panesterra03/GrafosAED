#include <iostream>
#include "casilla.h"


casilla::casilla(){
    columna = 0;
    fila = 0;
    terreno = Terreno::Llanura;
    altura = 0;
    camino = false;
}
casilla::casilla(int c, int f, Terreno Terreno, int Altura, bool Camino){
    columna = c;
    fila = f;
    terreno = Terreno;
    altura = Altura;
    camino = Camino;
}

void casilla::agregarAdyacente(casilla* c){
    adyacentes.push_back(c);
}

void casilla::limpiarAdyacentes(){
    adyacentes.clear();
}

void casilla::mostrarCasilla(){
 printf("Casilla: (%d, %d), Terreno: %d, Altura: %d, Camino: %s\n", columna, fila, static_cast<int>(terreno), altura, camino ? "Sí" : "No");
}