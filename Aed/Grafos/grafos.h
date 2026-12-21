//lista de casillas
#ifndef GRAFOS_H
#define GRAFOS_H

#include <vector>
#include <map>
#include "casilla.h"
#include <string>


using namespace std;

class grafos{

    private:
    int ancho;
    int alto;// caracteristicas principalmente del mapa

    vector<vector<casilla>> mapa; // matriz de casillas

    public:

        grafos(){ancho = 0; alto = 0;};
        grafos(int a, int b);

        void agregarCasilla(casilla c);

        casilla* getCasilla(int c, int f);

        void cargar(const string& ruta);
        void construir();//rellena todo el mapa poniendole las casillas correspondientes
        vector<casilla*> recontruirCamino(casilla* destino, map<casilla*, casilla*>& predecesores);
        vector<casilla*> buscaBFSLvL1(casilla& origen, casilla& destino, vector<casilla*>* explorados = nullptr);
        vector<casilla*> buscaBFSLvL2(casilla& origen, casilla& destino, vector<casilla*>* explorados = nullptr);
        vector<casilla*> buscaDijkstraLvL3(casilla& origen, casilla& destino, vector<casilla*>* explorados=nullptr, double* costeTotal=nullptr);
        vector<casilla*> buscaDijkstraLvL4(casilla& origen, casilla& destino, vector<casilla*>* explorados=nullptr, double* costeTotal=nullptr);
        //busca el camino mas corto entre dos casillas, devuelve un vector con las casillas que forman el camino

        // Getters
        int getAncho()const{return ancho;};
        int getAlto()const{return alto;};
        // Getters
 
};

#endif
