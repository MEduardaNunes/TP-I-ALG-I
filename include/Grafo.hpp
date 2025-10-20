#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <vector>
#include <set>

#include "Esfera.hpp"
using namespace std;


/*
 * \brief Classe de um Grafo
 *
 * Representação das ligações entre os vértices,
 * armazenando o número de nós, a quantidade de
 * componentes conexos do grafo, a quantidade de
 * vértices críticos encontrada, as listas de
 * adjacências e os vértices (cada barraquinha).
 */
class Grafo {
    protected:
        int numeroVertices;
        int numeroComponentesConexos;
        int numeroVerticesCriticos;
        vector<vector<int>> listaAdjacencia;
        Esfera *vertices;

    public:
        Grafo();
        Grafo(int v);
        ~Grafo();
        void leVertices();
        void resetarNumerosComponente();
        void setarEstadoAchado(int i); 
        int tamanhoMenorCaminho(int primeira, int ultima);
        int tamanhoMaiorCaminho();
        void DFS(int vertice, int pai, int *tempo);
    
    friend class Local;
    friend class Pessoa;
};

#endif