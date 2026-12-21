#include "grafos.h"
#include <iostream>
#include <set>
#include <map>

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
                                                                           //esto es de la ia v
vector<casilla*> grafos::buscaBFSLvL1(casilla& origen, casilla& destino, vector<casilla*>* explorados){


    vector<casilla*> camino; 


    vector<casilla*> pendientes; 
    set<casilla*> visitadas; // conjunto para almacenar las casillas visitadas y no repetir si entramos en un bucle
    map <casilla*, casilla*> predecesores; //para recuperar despues

    pendientes.push_back(&origen); 
    visitadas.insert(&origen); 
  
    casilla* actual= nullptr;
    while (!pendientes.empty()) {
        
        actual = pendientes.front(); //saca elpriemer elemento 
        pendientes.erase(pendientes.begin()); //lo quita ya que lo estara visitando ahora
    //Cosas de IA
        if(explorados) explorados->push_back(actual); //Cosas de IA: guarda el orden de exploracion para el visor
    //Cosas de IA
        if (actual == &destino) {
            while (actual != nullptr) {
                camino.insert(camino.begin(), actual);//yo pense en poner push_front() pero no existe , la ia me dio esta forma de ponerlo
                actual = predecesores[actual];
            }
            pendientes.clear(); // vacía la lista de pendientes para salir del bucle
        }else{
            for (casilla* vecino : actual->getAdyacentes()) {
            if (visitadas.find(vecino) == visitadas.end()) {
                pendientes.push_back(vecino);
                visitadas.insert(vecino);
                predecesores[vecino] = actual;
            }
        }}
        
    }
       
    return camino;
}

vector<casilla*> grafos::buscaBFSLvL2(casilla& origen, casilla& destino, vector<casilla*>* explorados){


    vector<casilla*> camino; 


    vector<casilla*> pendientes; 
    set<casilla*> visitadas; // conjunto para almacenar las casillas visitadas y no repetir si entramos en un bucle
    map<casilla*, casilla*> predecesores; //para recuperar despues

    pendientes.push_back(&origen); 
    visitadas.insert(&origen); 

    casilla* actual= nullptr;
    while (!pendientes.empty()) {
        
        actual = pendientes.front(); //saca elpriemer elemento 
        pendientes.erase(pendientes.begin()); //lo quita ya que lo estara visitando ahora
        if(!(actual->getTerreno() == Terreno::Montana)){
   
   
    //Cosas de IA
        if(explorados) explorados->push_back(actual); //Cosas de IA: guarda el orden de exploracion para el visor
    //Cosas de IA

        if (actual == &destino) {
            while (actual != nullptr) {
                camino.insert(camino.begin(), actual);//yo pense en poner push_front() pero no existe , la ia me dio esta forma de ponerlo
                actual = predecesores[actual];
            }
            pendientes.clear(); // vacía la lista de pendientes para salir del bucle
        }else{
            for (casilla* vecino : actual->getAdyacentes()) {
                if (visitadas.find(vecino) == visitadas.end()) {
                    pendientes.push_back(vecino);
                    visitadas.insert(vecino);
                    predecesores[vecino] = actual;
                }
            }
        }
        }
    }
       
    return camino;
}

//--------------------------------------------- segundo modelo , ahora con Dijkstra
double static coste (casilla* a){//valores cambiantes , se ira viendo , pero por ahora asi
    double valor=0.4;//valor por defecto si es camino no se toca
    if(!a->esCamino()) {
        switch(a->getTerreno()){
            case Terreno::Llanura: valor = 0.5;  break;
            case Terreno::Bosque:  valor = 0.75; break;
            case Terreno::Agua:    valor = 1.5;  break;
            case Terreno::Montana: valor = 15.0; break;
        }
    }
 
    return valor;
}

double static inclinacion (casilla a , casilla b){
    int aAltura = a.getAltura();
    int bAltura = b.getAltura();
    int inclinacion = aAltura - bAltura;
    double factor=1.0 - (inclinacion * 0.1);
    return factor;
}

vector<casilla*> grafos::buscaDijkstraLvL3(casilla& origen, casilla& destino, vector<casilla*>* explorados, double* costeTotal){

    vector<casilla*> camino; 

    vector<casilla*> pendientes; 
    map<casilla*, casilla*> predecesores; //para recuperar despues
    map<casilla*, double> Peso; //para recuperar despues
    vector<casilla*> candidatos;

    pendientes.push_back(&origen); 
    Peso[&origen] = 0;
    while (!pendientes.empty()) {//ahora hay ciclicos 
   

        // escoger el candidato de menos peso acumulado
        int mejor = 0;
        for (int i = 1; i < (int)pendientes.size(); i++) {
            if (Peso[pendientes[i]] < Peso[pendientes[mejor]]) {
                mejor = i;
            }
        }
        casilla* actual = pendientes[mejor];
        pendientes.erase(pendientes.begin() + mejor);

        if(explorados) explorados->push_back(actual);

        if (actual == &destino) {
            camino = recontruirCamino(&destino, predecesores);
            if(costeTotal) *costeTotal = Peso[&destino];
            pendientes.clear();
        } else {
            // comprobar pasando por el actual a los vecinos
             for (int i = 0; i < (int)actual->getAdyacentes().size(); i++) {
                casilla* vecino = actual->getAdyacentes()[i];

                if (Peso.count(vecino) == 0) {   // primera vez que lo vemos
                    Peso[vecino] = 1000000000;   
                    pendientes.push_back(vecino);
                }

                double nuevoPeso = Peso[actual] + coste(vecino);
                if (nuevoPeso < Peso[vecino]) {   // pasando por actual llegamos mas barato
                    Peso[vecino] = nuevoPeso;
                    predecesores[vecino] = actual;
                }
            }
        }
    }

    return camino;
}

vector<casilla*> grafos::buscaDijkstraLvL4(casilla& origen, casilla& destino, vector<casilla*>* explorados, double* costeTotal){

    vector<casilla*> camino; 

    vector<casilla*> pendientes; 
    map<casilla*, casilla*> predecesores; //para recuperar despues
    map<casilla*, double> Peso; //para recuperar despues
    vector<casilla*> candidatos;

    pendientes.push_back(&origen); 
    Peso[&origen] = 0;
    while (!pendientes.empty()) {//ahora hay ciclicos 
   

        // escoger el candidato de menos peso acumulado
        int mejor = 0;
        for (int i = 1; i < (int)pendientes.size(); i++) {
            if (Peso[pendientes[i]] < Peso[pendientes[mejor]]) {
                mejor = i;
            }
        }
        casilla* actual = pendientes[mejor];
        pendientes.erase(pendientes.begin() + mejor);

        if(explorados) explorados->push_back(actual);

        if (actual == &destino) {
            camino = recontruirCamino(&destino, predecesores);
            if(costeTotal) *costeTotal = Peso[&destino];
            pendientes.clear();
        } else {
            // comprobar pasando por el actual a los vecinos
             for (int i = 0; i < (int)actual->getAdyacentes().size(); i++) {
                casilla* vecino = actual->getAdyacentes()[i];

                if (Peso.count(vecino) == 0) {   // primera vez que lo vemos
                    Peso[vecino] = 1000000000;   
                    pendientes.push_back(vecino);
                }

                double nuevoPeso = Peso[actual] + coste(vecino)*inclinacion(*actual,*vecino); //Cosa de IA: inclinacion recibe casillas, no punteros
                if (nuevoPeso < Peso[vecino]) {   // pasando por actual llegamos mas barato
                    Peso[vecino] = nuevoPeso;
                    predecesores[vecino] = actual;
                }
            }
        }
    }

    return camino;
}

vector<casilla*> grafos::recontruirCamino(casilla* destino, map<casilla*, casilla*>& predecesores){
    vector<casilla*> camino;
    while (destino != nullptr) {
        camino.insert(camino.begin(), destino);
        destino = predecesores[destino];
    }
    return camino;
}

static Terreno aTerreno(char ch){
    switch(ch){
        case 'f': return Terreno::Bosque;
        case '~': return Terreno::Agua;
        case 'M': return Terreno::Montana;
        default:  return Terreno::Llanura;
    }
}

//Cosas de IA : se usa la ia por que necesitamos rellenar el mapa con las casillas correspondientes y sus adyacentes y lo nuestro es realizar los grafos 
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
            actual->limpiarAdyacentes();   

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



