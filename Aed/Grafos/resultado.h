#ifndef RESULTADO_H
#define RESULTADO_H

#include <string>
#include <vector>
#include "casilla.h"

using namespace std;

// Una busqueda: de donde a donde, la ruta y las casillas que se exploraron (en orden)
struct Consulta {
    int nivel = 1;
    casilla* origen = nullptr;
    casilla* destino = nullptr;
    vector<casilla*> ruta;        // vacia si no hay ruta
    vector<casilla*> explorados;
};

// Escribe un fichero resultado.js que el visor HTML lee solo
void guardarResultados(const vector<Consulta>& consultas, const string& archivo);

#endif
