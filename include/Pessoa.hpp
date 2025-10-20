#ifndef PESSOA_HPP
#define PESSOA_HPP

#include "Grafo.hpp"


/*
 * \brief Classe de uma Pessoa
 * 
 * Representação de cada pessoa (Ana e Bernado),
 * armazenando as coordenadas x e y lidas da
 * entrada, e o número da barraquinha em que está.
 */
class Pessoa {
    protected:
        int x;
        int y;
        int numeroVertice;

    public:
        Pessoa();
        Pessoa(int x, int y);
        void setNumeroVertice(Grafo *g);

    friend class Esfera;
    friend class Grafo;
    friend class Local;
};

#endif