#include "../include/Grafo.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace std;


/*
 * \brief Construtor padrão da classe Grafo
 *
 * Construtor padrão iniciando um grafo com nenhum valor.
 */
Grafo::Grafo() {}


/*
 * \brief Construtor da classe Grafo
 *
 * Recebe um inteiro v como parêmetro que é o número de
 * vértices do grafo. Então, é atribuído os parâmetros com
 * os valores iniciais e criado uma matriz de adjacência de 
 * tamanho v x v, e um vetor de v Esferas.
 * 
 * \param v Número de vértices do grafo.
 */
Grafo::Grafo(int v) :
    numeroVertices(v),
    numeroComponentesConexos(-1),
    numeroVerticesCriticos(0) {
    if (v < 0) throw invalid_argument("Numero de vertices do grafo abaixo de 0.");

    vertices = new Esfera[v];
}


/*
 * \brief Destrutor da classe Grafo
 *
 * Desaloca a memória alocada dinamicamente para a matriz de
 * adjacência e o vetor de Esferas.
 */
Grafo::~Grafo() {
    delete[] vertices;
}


/*
 * \brief Leitor das informações dos vértices
 *
 * Lê da entrada padrão o raio e as coordenadas de cada
 * vértice e adiciona a nova esfera lida ao grafo. Além
 * disso, para cada novo vértice, é verificado se ele
 * tem interseção com os vértices já lidos anteriormente
 * para gerar a lista de listas de adjacência.
 */
void Grafo::leVertices() {
    int r, x, y, intersecao;
    vector<int> vectorVazio;

    for (int i = 0; i < numeroVertices; i++) {
        cin >> r >> x >> y;
        Esfera novoVertice(r, x, y);
        vertices[i] = novoVertice;

        listaAdjacencia.push_back(vectorVazio);
        for (int j = 0; j < i; j++) {
            intersecao = (vertices[i].intersecaoComEsfera(vertices[j]) ? 1 : 0);

            if (intersecao) {
                listaAdjacencia[i].push_back(j);
                listaAdjacencia[j].push_back(i);
            } 
        }  

        listaAdjacencia[i].push_back(i);
    }
}


/*
 * \brief Reseta os números de componentes dos vértices
 *
 * Percorre todos os vértices do grafo e atribui -1 ao
 * número de componente, para indicar que o vértice ainda
 * não foi encontrado.
 */
void Grafo::resetarNumerosComponente() {
    for (int i = 0; i < numeroVertices; i++)
        vertices[i].numeroComponente = -1;
}


/*
 * \brief Seta como achado um vértice
 *
 * Recebe um número i e atribui o número do componente do
 * vértice i igual a 1, para indicar que ele já foi encontrado.
 * 
 * \param i Número do vértice.
 */
void Grafo::setarEstadoAchado(int i) {
    if (i < 0 || i >= numeroVertices) throw invalid_argument("Vertice inexistente.");

    vertices[i].numeroComponente = 1;
}


/*
 * \brief Calcula o menor caminho entre dois vértices
 *
 * Recebe dois números de barraquinhas para achar o menor
 * caminho entre elas. Para isso, inicializa uma busca em
 * largura a partir da primeira barraquinha. Caso ache o 
 * vértice da outra barraquinha, é achado o menor caminho.
 * Além disso, para cada vértice do grafo é atribuído o 
 * número do componente em que ele se encontra e o número
 * da layer em que ele foi descoberto (necessário para 
 * parte dois do trabalho). Caso não ache o caminho, retorna
 * -1.
 * 
 * \param primeira Número da primeira barraquinha.
 * \param ultima Número da última barraquinha.
 * \return -1 ou o tamanho do menor caminho entre os dois vértices.
 */
int Grafo::tamanhoMenorCaminho(int primeira, int ultima) {
    if (primeira <= 0 || primeira > numeroVertices) 
        throw invalid_argument("Primeiro vertice inexistente.");

    if (ultima <= 0 || ultima > numeroVertices) 
        throw invalid_argument("Segundo vertice inexistente.");

    set<int> setVertices, layerAntigo, layerAtual;
    int verticeAtual, achou = 0, numLayer = 0, menorCaminho, numComponente = 1;

    if (primeira == ultima) return 0;

    primeira--, ultima--;
    layerAntigo.insert(primeira);
    vertices[primeira].numeroComponente = numComponente;
    vertices[primeira].numeroLayer = numLayer++;

    for (int i = 0; i < numeroVertices; i++)
       if (vertices[i].numeroComponente == -1) setVertices.insert(i);

    //enquanto houver vertices nao descobertos
    while (!setVertices.empty()) {
        //ache todos vertices de um componente
        while (1) {
            //ache os vertices do proximo layer
            for (auto it = layerAntigo.begin(); it != layerAntigo.end(); it++) {
                verticeAtual = *it;
                auto listaVertice = listaAdjacencia[verticeAtual];

                for (auto vizinho = listaVertice.begin(); vizinho != listaVertice.end(); vizinho++) {
                    if (vertices[*vizinho].numeroComponente == -1) {
                        //se o vertice de Bernardo for achado no primeiro elemento conexo,
                        //atribua o tamanho do caminho
                        if (*vizinho == ultima && numComponente == 1) {
                            achou = 1;
                            menorCaminho = numLayer;
                        }

                        setVertices.erase(*vizinho);
                        layerAtual.insert(*vizinho);
                        vertices[*vizinho].numeroComponente = numComponente;
                        vertices[*vizinho].numeroLayer = numLayer;
                    }
                }
            }

            //acabe o loop se nao tiver mais vertices a serem descobertos no componente
            if (layerAtual.empty()) {
                layerAntigo.clear();
                break;
            }

            layerAntigo = layerAtual;
            layerAtual.clear();
            numLayer++;
        }

        //caso tenha mais vertices nao descobertos,
        //encontra o primeiro do próximo elemento conexo
        numLayer = 0;
        if (!setVertices.empty()) {
            numComponente++;

            int primeiro = *(setVertices.begin());
            setVertices.erase(primeiro);
            layerAntigo.insert(primeiro);
            vertices[primeiro].numeroComponente = numComponente;
            vertices[primeiro].numeroLayer = numLayer++;
        }
    }

    numeroComponentesConexos = numComponente;
    if (!achou) menorCaminho = -1;

    return menorCaminho;
}


/*
 * \brief Calcula o maior caminho entre quaisquer dois vértices
 *
 * Para cada elemento conexo do grafo, realiza uma busca
 * em largura a partir do vértice que foi descoberto por último
 * na primeira parte do trabalho. Quando terminar a busca para cada
 * componente, é verificado se o maior caminho (número de layers)
 * é maior do que o maior caminho já encontrado.
 * 
 * \return O número do maior caminho entre quaisquer dois vértices.
 */
int Grafo::tamanhoMaiorCaminho() {
    set<int> setVertices, layerAntigo, layerAtual;
    int verticeAtual, tamMaiorCaminho = 0, tamanhoAtual, maiorLayer = 0, maiorElemento;    

    //para cada componente conexo
    for (int i = 1; i <= numeroComponentesConexos; i++) {
        //adicione todos elementos do componente e
        //ache o ultimo elemento descoberto (maior layer)
        for (int j = 0; j < numeroVertices; j++) {
            if (vertices[j].numeroComponente == i) {
                setVertices.insert(j);
                if (vertices[j].numeroLayer > maiorLayer) {
                    maiorLayer = vertices[j].numeroLayer;
                    maiorElemento = j;
                }
            }
        }

        //faça BFS a partir do ultimo elemento
        tamanhoAtual = 0;
        setVertices.erase(maiorElemento);
        layerAntigo.insert(maiorElemento);

        while (1) {
            //ache os vertices do proximo layer
            for (auto it = layerAntigo.begin(); it != layerAntigo.end(); it++) {
                verticeAtual = *it;
                auto listaVertice = listaAdjacencia[verticeAtual];

                for (auto vizinho = listaVertice.begin(); vizinho != listaVertice.end(); vizinho++) {
                    if (setVertices.find(*vizinho) != setVertices.end()) {
                        setVertices.erase(*vizinho);
                        layerAtual.insert(*vizinho);
                    }
                }
            }

            //acabe se não tem mais elementos a serem descobertos
            if (layerAtual.empty()) {
                layerAntigo.clear();
                break;
            }

            layerAntigo = layerAtual;
            layerAtual.clear();
            tamanhoAtual++;
        }

        //ache o maior caminho nesse componente
        //e verifique se ele é maior do que o já obtido
        if (tamanhoAtual > tamMaiorCaminho) tamMaiorCaminho = tamanhoAtual;
    }

    return tamMaiorCaminho;
}


/*
 * \brief Realiza uma busca em profundidade no grafo
 *
 * Faz uma busca em profundidade do grafo para descobrir quais
 * vértices são críticos. Para isso, foi utilizado o algoritmo
 * de Tarjan, que diz que um vértice v é crítico se:
 *   - É a raíz do DFS e possui mais de um filho.
 *   - Não é a raíz e para algum de seus descendentes (u) temos que
 *     o tempo de descoberta de v é menor ou igual ao menor tempo
 *     achado de seu descendente u.
 * 
 * \param vertice O número do vértice atual explorado.
 * \param pai O número do vértice pai do atual.
 * \param tempo Variável que controla o tempo no DFS.
 */
void Grafo::DFS(int vertice, int pai, int *tempo) {
    //salve o tempo em que ele foi descoberto, altere o menor tempo
    //e altere seu estado como descoberto (numero componente != -1)
    (*tempo)++;
    vertices[vertice].tempoDescoberta = *tempo;
    vertices[vertice].menorTempo = *tempo;
    vertices[vertice].numeroComponente = 1;

    int filhos = 0;

    //para cada vértice adjacente ao vértice atual
    for (auto proxVertice = listaAdjacencia[vertice].begin(); proxVertice != listaAdjacencia[vertice].end(); proxVertice++)  {
        //se ele nao foi descoberto
        if (vertices[*proxVertice].numeroComponente == -1) {
            //faça DFS e ache o menor tempo de descoberta dos descendentes do vértice atual
            filhos++;
            DFS(*proxVertice, vertice, tempo);
            vertices[vertice].menorTempo = min(vertices[vertice].menorTempo, vertices[*proxVertice].menorTempo);

            //se nao for raiz e tiver tempo de descoberta menor que
            //o menor tempo do seu próximo vertice, é critico
            if (pai != -1 && vertices[*proxVertice].menorTempo >= vertices[vertice].tempoDescoberta 
            && !vertices[vertice].ehCritica) {
                vertices[vertice].ehCritica = true;
                numeroVerticesCriticos++;
            }

        //se ele já foi descoberto e não é o pai do vértice atual
        } else if (*proxVertice != pai) {
            //apenas ache o menor tempo de descoberta do vértice atual
            vertices[vertice].menorTempo = min(vertices[vertice].menorTempo, vertices[*proxVertice].tempoDescoberta);
        }
    }

    //caso seja a raiz e tenha mais de dois filhos,
    //então é crítico
    if (pai == -1 && filhos > 1 && !vertices[vertice].ehCritica)  {
        vertices[vertice].ehCritica = true;
        numeroVerticesCriticos++;
    }
}


/*
 * \brief Função auxiliar que acha o mínimo de dois números
 *
 * Recebe dois inteiros e retorna aquele de menor valor.
 * 
 * \param a Primeiro número.
 * \param b Segundo número.
 * \return O valor do menor número entre a e b.
 */
int min(int a, int b) {
    return (a < b ? a : b);
}