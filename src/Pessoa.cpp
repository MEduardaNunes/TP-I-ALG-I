#include "../include/Pessoa.hpp"
#include <math.h>
#include <stdexcept>
using namespace std;


/*
 * \brief Construtor padrão da classe Pessoa
 *
 * Construtor padrão iniciando uma pessoa com valores nulos.
 */
Pessoa::Pessoa() : Pessoa(0, 0) {}


/*
 * \brief Construtor da classe Pessoa
 *
 * Construtor iniciando uma pessoa com valores x e y
 * recebidos como parâmetros, e o número do vértice como
 * -1 (valor inválido).
 * 
 * \param x A coordenada x da esfera.
 * \param y A coordenada y da esfera.
 */
Pessoa::Pessoa(int x, int y) :
    x(x),
    y(y), 
    numeroVertice(-1) 
{}


/*
 * \brief Seta o número da barraquinha em que a pessoa está
 *
 * Recebe um grafo como parâmetro e percorre todos os vértices
 * sequencialmente verificando se a distância entre as coordenadas
 * da pessoa e do centro do vértice é menor ou igual ao raio desse
 * vértice. Caso seja positiva, então a pessoa está nessa barraquinha
 * e é setado seu atributo de numeroVertice com o número dessa barraquinha.
 * 
 * \param g O grafo com as barraquinhas.
 */
void Pessoa::setNumeroVertice(Grafo *g) {
    if (!g) throw invalid_argument("Grafo nulo recebido.");

    double distanciaX, distanciaY, distanciaAoCentro;

    for (int i = 0; i < g->numeroVertices; i++) {
        Esfera verticeAtual = g->vertices[i];

        distanciaX = pow(this->x - verticeAtual.x, 2); 
        distanciaY = pow(this->y - verticeAtual.y, 2); 
        distanciaAoCentro = sqrt(distanciaX + distanciaY); 

        if (distanciaAoCentro <= verticeAtual.raio) {
            this->numeroVertice = i + 1;
            break;
        }
    }
}