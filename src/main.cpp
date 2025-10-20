#include "../include/Local.hpp"
#include <stdexcept>
#include <iostream>
using namespace std;


/*
 * \brief Função principal
 *
 * Responsável por inicializar o festival, ler a entrada
 * preenchendo as estruturas do festival e por executar
 * todas as três partes do trabalho (achar menor caminho
 * entre Ana e Bernardo, o maior número de abrigos entre
 * quaisquer dois vértices e quantas e quais barracas são
 * críticas).
 */
int main (void) {
    Local* festival = new Local;

    try {
        festival->preencheLocal();
        festival->achaMenorCaminho();
        festival->achaNumMaxAbrigos();
        festival->achaBarracasCriticas();

    } catch (invalid_argument &e) {
        cout << e.what() << endl;
    }

    delete festival;
}