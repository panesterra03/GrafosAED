#include "resultado.h"
#include <fstream>

static void escribirLista(ofstream& f, const vector<casilla*>& v){
    f << "[";
    for(size_t i = 0; i < v.size(); i++){
        if(i > 0) f << ",";
        f << "[" << v[i]->getColumna() << "," << v[i]->getFila() << "]";
    }
    f << "]";
}

void guardarResultados(const vector<Consulta>& consultas, const string& archivo, const string& mapa){
    ofstream f(archivo);
    //Cosa de IA
    if(!mapa.empty()){ ifstream m(mapa); string t((istreambuf_iterator<char>(m)), istreambuf_iterator<char>()); f << "window.MAPA = `" << t << "`;\n"; }  // el visor usa el mapa.txt real
    //Cosa de IA
    f << "window.RESULTADOS = [\n";
    for(size_t i = 0; i < consultas.size(); i++){
        const Consulta& q = consultas[i];
        double coste = q.ruta.empty() ? -1 : (int)q.ruta.size() - 1;   // nivel 1 y 2 saltos
        if(q.nivel >= 3) coste = q.coste;//la suma de costes
        f << " {\"nivel\":" << q.nivel
          << ",\"de\":[" << q.origen->getColumna() << "," << q.origen->getFila() << "]"
          << ",\"a\":[" << q.destino->getColumna() << "," << q.destino->getFila() << "]"
          << ",\"coste\":" << coste << ",\"ruta\":";
        escribirLista(f, q.ruta);
        f << ",\"explorados\":";
        escribirLista(f, q.explorados);
        f << "}" << (i + 1 < consultas.size() ? "," : "") << "\n";
    }
    f << "];\n";
}
