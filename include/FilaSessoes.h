#ifndef FILASESSOES_H
#define FILASESSOES_H

#include "Sessao.h"

struct NoFila {
    Sessao dados;
    NoFila* proximo;   // nullptr no ultimo no
};

// Fila (FIFO) feita a mao: as sessoes agendadas sao concluidas
// pela ordem em que foram agendadas. Entra-se no FIM, sai-se do INICIO.
class FilaSessoes {
private:
    NoFila* inicio;    // a frente da fila (proxima a sair)
    NoFila* fim;       // a traseira (ultima a entrar)
    int total;

public:
    FilaSessoes();
    ~FilaSessoes();

    FilaSessoes(const FilaSessoes&) = delete;
    FilaSessoes& operator=(const FilaSessoes&) = delete;

    void enfileirar(const Sessao& sessao);
    bool desenfileirar(Sessao& saida);      // false se a fila estiver vazia
    const Sessao* frente() const;           // nullptr se a fila estiver vazia

    bool estaVazia() const;
    int tamanho() const;
    void listar() const;
    void limpar();
};

#endif
