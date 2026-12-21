

#include <iostream>
#include "grafos.h"
#include "resultado.h"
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
    cout << "(0,0): "  << g.getCasilla(0,0)->getAdyacentes().size()   << endl;
    cout << "(13, 7): "<< g.getCasilla(13,7)->getAdyacentes().size()  << endl;
    cout << "(4, 4): " << g.getCasilla(4,4)->getAdyacentes().size()   << endl;
    cout << "(6,10): " << g.getCasilla(6,10)->getAdyacentes().size()  << endl;


    g.getCasilla(0,0)->mostrarCasilla();
    g.getCasilla(13,7)->mostrarCasilla();
    g.getCasilla(4, 4)->mostrarCasilla();
    g.getCasilla(6,10)->mostrarCasilla();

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
    cout << "suma = " << suma << (recip ? "  reciprocas: ok" : "  NO reciprocas") << endl;
 //test de la ia para comrpovar que se carga todo correctamente


 //test humano de camino


    cout << "prueba de camino" << endl;
    casilla* origen = g.getCasilla(2, 3);
    casilla* destino = g.getCasilla(14, 9);
    vector<casilla*> camino = g.buscaBFSLvL1(*origen, *destino);
    
    for(const casilla* c : camino)
        cout << "(" << c->getColumna() << "," << c->getFila() << ") ";
    cout << endl;


    //Cosas de IA: ejecuta las pruebas del mapa y guarda los resultados para el visor HTML
    int pruebas[5][4] = {{2,3,6,9},{2,3,14,9},{10,1,14,9},{2,3,5,1},{14,9,10,1}};
    vector<Consulta> consultas;
    for(auto& p : pruebas){
        Consulta q;
        q.nivel = 1;
        q.origen = g.getCasilla(p[0], p[1]);
        q.destino = g.getCasilla(p[2], p[3]);
        q.ruta = g.buscaBFSLvL1(*q.origen, *q.destino, &q.explorados);
        consultas.push_back(q);
    } //IA - Prebas del nivel 3
    for(auto& p : pruebas){
        Consulta q;
        q.nivel = 3;
        q.origen = g.getCasilla(p[0], p[1]);
        q.destino = g.getCasilla(p[2], p[3]);
        q.ruta = g.buscaDijkstraLvL3(*q.origen, *q.destino, &q.explorados, &q.coste);
        consultas.push_back(q);

        cout << "dijkstra (" << p[0] << "," << p[1] << ") -> (" << p[2] << "," << p[3] << "): ";
        for(const casilla* c : q.ruta)
            cout << "(" << c->getColumna() << "," << c->getFila() << ") ";
        cout << " coste = " << q.coste << endl;
    }
    
    //Cosa de IA: niveles 2 y 4 con las pruebas del mapa, y 4 pares extra con los 4 niveles
    auto ejecutar = [&](int n, const int* p){
        Consulta q; q.nivel = n;
        q.origen = g.getCasilla(p[0], p[1]);
        q.destino = g.getCasilla(p[2], p[3]);
        if(n == 1)      q.ruta = g.buscaBFSLvL1(*q.origen, *q.destino, &q.explorados);
        else if(n == 2) q.ruta = g.buscaBFSLvL2(*q.origen, *q.destino, &q.explorados);
        else if(n == 3) q.ruta = g.buscaDijkstraLvL3(*q.origen, *q.destino, &q.explorados, &q.coste);
        else            q.ruta = g.buscaDijkstraLvL4(*q.origen, *q.destino, &q.explorados, &q.coste);
        consultas.push_back(q);
    };
    for(auto& p : pruebas) ejecutar(2, p);
    for(auto& p : pruebas) ejecutar(4, p);
    int extras[4][4] = {{7,8,15,3},{1,5,14,2},{2,6,11,7},{6,7,14,6}};   // uno por mejora: 1->2, 2->3, 3->4 y los cuatro
    for(auto& p : extras) for(int n = 1; n <= 4; n++) ejecutar(n, p);
    //Cosa de IA
    guardarResultados(consultas, "resultado.js", "mapa.txt");  //Cosa de IA: guarda tambien el mapa
    cout << "resultado.js guardado" << endl;
    //Cosas de IA
}
