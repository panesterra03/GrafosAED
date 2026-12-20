
#ifndef CASILLA_H
#define CASILLA_H

#include <vector>

using namespace std;

enum class Terreno { Llanura, Bosque, Agua, Montana };


class casilla{

    private:

        int columna;
        int fila; // coordenadas de la casilla donde se encuentra
        
        Terreno terreno; // tipo de terreno de la casilla
        
        int altura; // altura de la casilla
        
        bool camino; // indica si es parte del camino

        vector <casilla*> adyacentes; // lista de casillas adyacentes a esta casilla

    public:
 
        casilla();
        
        casilla(int c, int f, Terreno terreno, int altura, bool camino);
    
        void agregarAdyacente(casilla* c);
        void limpiarAdyacentes();

        // Getters
        int getColumna()const{return columna;};
        int getFila()const{return fila;};
        Terreno getTerreno()const{return terreno;};
        int getAltura()const{return altura;};
        bool esCamino()const{return camino;};
        const vector<casilla*>& getAdyacentes()const{return adyacentes;};
        void mostrarCasilla();
        //Getters
};  

#endif
