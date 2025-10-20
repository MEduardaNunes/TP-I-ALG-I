#ifndef ESFERA_HPP
#define ESFERA_HPP


/*
 * \brief Classe de uma Esfera
 * 
 * Representação de cada barraquinha, armazenando
 * raio, e ascoordenadas x e y lidas da entrada,
 * o número do componente (-1 se não tiver, x se
 * fizer parte do componente x), o número do Layer
 * em que foi encontrado no primeiro BFS, o tempo
 * de descoberta e o menor tempo de descoberta de 
 * seus descendentes na DFS, e um booleano indicando
 * se a Esfera é crítica ou não.
 */
class Esfera {
    protected:
        int numeroComponente;
        int numeroLayer;
        int raio;
        int x;
        int y;
        int tempoDescoberta;
        int menorTempo;
        bool ehCritica;

    public:
        Esfera();
        Esfera(int raio, int x, int y);
        int intersecaoComEsfera(Esfera esf);

    friend class Grafo;
    friend class Pessoa;
    friend class Local;
};

#endif