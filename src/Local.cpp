#include "../include/Local.hpp"
#include <iostream>
#include <vector>
using namespace std;


/*
 * \brief Construtor padrão da classe Local
 *
 * Construtor padrão iniciando um Local com nenhum valor.
 */
Local::Local() {}


/*
 * \brief Destrutor da classe Local
 *
 * Desaloca a memória alocada dinamicamente para as barraquinhas.
 */
Local::~Local() {
    delete barraquinhas;
}


/*
 * \brief Leitor das informações da entrada de padrão
 *
 * Lê da entrada padrão todas as informações e preenche 
 * seus atributos com elas. São lidos: coordenadas de Ana e
 * Bernardo, a quantidade de vértices e, para cada vértice,
 * o raio e suas coordenadas.
 */
void Local::preencheLocal() {
    int x, y;

    //leitura das coordenadas de Ana e Bernardo
    cin >> x >> y;
    Pessoa ana(x, y);
    this->Ana = ana;

    cin >> x >> y;
    Pessoa bernardo(x, y);
    this->Bernardo = bernardo;

    //leitura das coordenadas das barraquinhas
    int numeroVertices;

    cin >> numeroVertices;
    this->barraquinhas = new Grafo(numeroVertices);
    barraquinhas->leVertices();

    Ana.setNumeroVertice(barraquinhas);
    Bernardo.setNumeroVertice(barraquinhas);
}


/*
 * \brief Acha o menor caminho entre Ana e Bernardo
 *
 * Calcula, por meio da função `tamanhoMenorCaminho` e
 * imprime no terminal o tamanho do menor caminho entre
 * Ana e Bernardo ou -1, caso não exista.
 */
void Local::achaMenorCaminho() {
    cout << "Parte 1: "
         << barraquinhas->tamanhoMenorCaminho(Ana.numeroVertice, Bernardo.numeroVertice)
         << endl;
}


/*
 * \brief Acha o maior caminho entre quaisquer dois vértices
 *
 * Calcula, por meio da função `tamanhoMaiorCaminho` e
 * imprime no terminal o tamanho do maior caminho entre quaisquer
 * dois vértices. Ao final, é resetado os números dos componentes
 * de todos vértices para evitar erros na terceira parte do trabalho.
 */
void Local::achaNumMaxAbrigos() {
    cout << "Parte 2: "
         << barraquinhas->tamanhoMaiorCaminho() << endl;
    barraquinhas->resetarNumerosComponente();
}


/*
 * \brief Acha as barraquinhas críticas
 *
 * Para cada barraquinha não encontrada no grafo, é feita
 * uma busca em profundidade em seu componente conexo. No
 * final, são impressos a quantidade de barraquinahs críticas
 * e os números dessas barraquinhas.
 */
void Local::achaBarracasCriticas() {
    //DFS a partir de cada vértice não descoberto no grafo
    int tempoInicial = 0;
    for (int i = 0; i < barraquinhas->numeroVertices; i++) {
        if (barraquinhas->vertices[i].numeroComponente == -1) {
            barraquinhas->DFS(i, -1, &tempoInicial);
        }
    }

    //impressão das barraquinhas críticas
    cout << "Parte 3: " << barraquinhas->numeroVerticesCriticos << " ";
    for (int i = 0; i < barraquinhas->numeroVertices; i++) {
        if (barraquinhas->vertices[i].ehCritica) cout << i + 1 << " ";
    }  
    cout << endl;
}