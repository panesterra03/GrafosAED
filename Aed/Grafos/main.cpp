

#include <iostream>
#include "grafos.h"
using namespace std;

int main(){
    grafos g;
    g.cargar("mapa.txt");


    //test de la ia para comrpovar que se carga todo correctamente
    // 1. vecinas de (2,3)
    cout << "(2,3): ";
    for(const casilla* v : g.getCasilla(2,3)->getAdyacentes())
        cout << "(" << v->getColumna() << "," << v->getFila() << ") ";
    cout << "\n";

    // 2. número de vecinas en las esquinas
    cout << "(0,0): "   << g.getCasilla(0,0)->getAdyacentes().size()   << "\n";
    cout << "(15,0): "  << g.getCasilla(15,0)->getAdyacentes().size()  << "\n";
    cout << "(15,10): " << g.getCasilla(15,10)->getAdyacentes().size() << "\n";

    // 3. suma total y reciprocidad
    int suma = 0;
    bool recip = true;
    for(int f = 0; f < g.getAlto(); f++)
        for(int c = 0; c < g.getAncho(); c++){
            const casilla* x = g.getCasilla(c, f);
            suma += x->getAdyacentes().size();
            for(const casilla* v : x->getAdyacentes()){
                bool esta = false;
                for(const casilla* w : v->getAdyacentes()) if(w == x) esta = true;
                if(!esta) recip = false;
            }
        }
    cout << "suma = " << suma << (recip ? "  reciprocas: ok" : "  NO reciprocas") << "\n";
 //test de la ia para comrpovar que se carga todo correctamente


}