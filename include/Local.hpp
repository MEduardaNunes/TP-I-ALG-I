#ifndef LOCAL_HPP
#define LOCAL_HPP

#include "Grafo.hpp"
#include "Pessoa.hpp"


/*
 * \brief Classe de junção de todas classes
 * 
 * Representação do local do festival, armazenando
 * Ana, Bernardo e o grafo das barraquinhas.
 */
class Local {
    protected:
        Pessoa Ana;
        Pessoa Bernardo;
        Grafo *barraquinhas;

    public:
        Local();
        ~Local();
        void preencheLocal();
        void achaMenorCaminho();
        void achaNumMaxAbrigos();
        void achaBarracasCriticas();
};

#endif