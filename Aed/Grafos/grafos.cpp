#include "grafos.h"
#include <iostream>


//Cosas de IA
#include <fstream>
//Cosas de IA

grafos::grafos(int a, int b){
    ancho = a;
    alto = b;
    mapa.resize(alto, vector<casilla>(ancho));
}
void grafos::agregarCasilla(casilla c){
    int f = c.getFila();
    int col = c.getColumna();
    if(f >= 0 && f < alto && col >= 0 && col < ancho){
        mapa[f][col] = c;
    }
}

static Terreno aTerreno(char ch){
    switch(ch){
        case 'f': return Terreno::Bosque;
        case '~': return Terreno::Agua;
        case 'M': return Terreno::Montana;
        default:  return Terreno::Llanura;
    }
}

//Cosas de IA
void grafos::cargar(const string& ruta){
    ifstream f(ruta);
    if(!f){ cerr << "No se pudo abrir " << ruta << "\n"; return; }

    f >> ancho >> alto;
    mapa.assign(alto, vector<casilla>(ancho));   // casillas vacías, tamaño definitivo

    string titulo;
    vector<string> terreno(alto), altura(alto), camino(alto);
    f >> titulo;  for(auto& fila : terreno) f >> fila;   // TERRENO
    f >> titulo;  for(auto& fila : altura)  f >> fila;   // ALTURA
    f >> titulo;  for(auto& fila : camino)  f >> fila;   // CAMINO

    for(int fila = 0; fila < alto; fila++){
        if((int)terreno[fila].size() != ancho || (int)altura[fila].size() != ancho
           || (int)camino[fila].size() != ancho){
            cerr << "La fila " << fila << " no mide " << ancho << " caracteres\n";
            return;
        }
        for(int col = 0; col < ancho; col++)
            agregarCasilla(casilla(col, fila, aTerreno(terreno[fila][col]),
                                   altura[fila][col] - '0', camino[fila][col] == 'x'));
    }
    construir();
}
//Cosas de IA

void grafos::construir(){
    for(int f = 0; f < alto; f++){
        for(int c = 0; c < ancho; c++){
            casilla* actual = &mapa[f][c];
            actual->limpiarAdyacentes();   // para poder reconstruir en el nivel 2

            if(c > 0)         actual->agregarAdyacente(&mapa[f][c-1]);  //izquierda
            if(c < ancho - 1) actual->agregarAdyacente(&mapa[f][c+1]);  //derecha

            if(f % 2 == 1){ // fila impar: desplazada a la derecha
                if(f > 0)                          actual->agregarAdyacente(&mapa[f-1][c]);   //arriba-izquierda
                if(f > 0 && c < ancho - 1)         actual->agregarAdyacente(&mapa[f-1][c+1]); //arriba-derecha
                if(f < alto - 1)                   actual->agregarAdyacente(&mapa[f+1][c]);   //abajo-izquierda
                if(f < alto - 1 && c < ancho - 1)  actual->agregarAdyacente(&mapa[f+1][c+1]); //abajo-derecha
            } else {        // fila par
                if(f > 0 && c > 0)                 actual->agregarAdyacente(&mapa[f-1][c-1]); //arriba-izquierda
                if(f > 0)                          actual->agregarAdyacente(&mapa[f-1][c]);   //arriba-derecha
                if(f < alto - 1 && c > 0)          actual->agregarAdyacente(&mapa[f+1][c-1]); //abajo-izquierda
                if(f < alto - 1)                   actual->agregarAdyacente(&mapa[f+1][c]);   //abajo-derecha
            }
        }
    }
}
casilla* grafos::getCasilla(int c, int f){
    if(f >= 0 && f < alto && c >= 0 && c < ancho){
        return &mapa[f][c];
    }
    return nullptr;
}