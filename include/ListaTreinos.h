#ifndef LISTATREINOS_H
#define LISTATREINOS_H

#include "Treino.h"

// Um no da lista: guarda um treino e aponta para o no seguinte.
struct No {
    Treino dados;
    No* proximo;       // nullptr no ultimo no
};

// Lista ligada simples, feita a mao (sem std::vector / std::list).
class ListaTreinos {
private:
    No* inicio;        // primeiro no (nullptr se a lista estiver vazia)
    No* fim;           // ultimo no (permite inserir no fim sem percorrer a lista)
    int total;

public:
    ListaTreinos();
    ~ListaTreinos();   // liberta todos os nos

    // Proibido copiar: duas listas a apontar para os mesmos nos
    // apagariam a mesma memoria duas vezes.
    ListaTreinos(const ListaTreinos&) = delete;
    ListaTreinos& operator=(const ListaTreinos&) = delete;

    void inserirNoFim(const Treino& treino);
    bool removerPorId(int id);                      // true se encontrou e removeu
    const Treino* procurarPorId(int id) const;      // nullptr se nao existir
    void limpar();                                  // remove todos os nos

    void listar() const;
    int tamanho() const;
    bool estaVazia() const;

    // Permite percorrer a lista sem a poder alterar (usado pelas Estatisticas).
    const No* getInicio() const;
};

#endif
