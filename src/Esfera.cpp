#include "../include/Esfera.hpp"
#include <math.h>
#include <stdexcept>
#include <limits.h> 
using namespace std;


/*
 * \brief Construtor padrão da classe Esfera
 *
 * Construtor padrão iniciando uma esfera com valores nulos.
 */
Esfera::Esfera() : Esfera(0, 0, 0) {}


/*
 * \brief Construtor da classe Esfera
 *
 * Construtor iniciando uma esfera com valores do raio, x e y
 * recebidos como parâmetros.
 * 
 * \param raio O raio da esfera.
 * \param x A coordenada x da esfera.
 * \param y A coordenada y da esfera.
 */
Esfera::Esfera(int raio, int x, int y) :
    numeroComponente(-1),
    numeroLayer(-1),
    raio(raio),
    x(x),
    y(y), 
    tempoDescoberta(-1),
    menorTempo(INT32_MAX),
    ehCritica(false) {
    if (raio < 0) throw invalid_argument("Raio negativo.");
}


/*
 * \brief Calcula se duas esferas se interceptam
 *
 * Recebe uma esfera como parâmetro e verifica se 
 * as distâncias entre os centros das duas esferas
 * é menor ou igual a soma de seus raios. Caso seja
 * verdadeiro, as esferas se cruzam e retorna 1, caso
 * contrário, elas não se cruzam e retorna 0.
 * 
 * \param esf A  esfera para ver se tem interseção.
 * \return 0 ou 1, que significa não se interceptam ou se interceptam.
 */
int Esfera::intersecaoComEsfera(Esfera esf) {
    double distanciaX = pow(this->x - esf.x, 2);
    double distanciaY = pow(this->y - esf.y, 2);
    double distanciaEntreCentros = sqrt(distanciaX + distanciaY);
    double somaRaios = (double) (this->raio + esf.raio);

    return (distanciaEntreCentros <= somaRaios ? 1 : 0);
}