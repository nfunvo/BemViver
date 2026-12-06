#include "FilaSessoes.h"

#include <iostream>

using namespace std;

FilaSessoes::FilaSessoes() : inicio(nullptr), fim(nullptr), total(0) {}

FilaSessoes::~FilaSessoes() {
    limpar();
}

void FilaSessoes::enfileirar(const Sessao& sessao) {
    NoFila* novo = new NoFila;
    novo->dados = sessao;
    novo->proximo = nullptr;

    if (fim == nullptr) {         // fila vazia
        inicio = novo;
        fim = novo;
    } else {
        fim->proximo = novo;
        fim = novo;
    }

    total++;
}

bool FilaSessoes::desenfileirar(Sessao& saida) {
    if (inicio == nullptr) {
        return false;
    }

    NoFila* antigo = inicio;
    saida = antigo->dados;

    inicio = antigo->proximo;
    if (inicio == nullptr) {      // a fila ficou vazia: o fim tambem deixa de apontar
        fim = nullptr;
    }

    delete antigo;
    total--;
    return true;
}

const Sessao* FilaSessoes::frente() const {
    if (inicio == nullptr) {
        return nullptr;
    }
    return &inicio->dados;
}

bool FilaSessoes::estaVazia() const { return inicio == nullptr; }
int FilaSessoes::tamanho() const { return total; }

void FilaSessoes::listar() const {
    if (inicio == nullptr) {
        cout << "Nao ha sessoes agendadas.\n";
        return;
    }

    int posicao = 1;
    for (const NoFila* p = inicio; p != nullptr; p = p->proximo) {
        cout << posicao << ". ";
        p->dados.mostrar();
        posicao++;
    }
}

void FilaSessoes::limpar() {
    Sessao descartada;
    while (desenfileirar(descartada)) {
        // desenfileirar liberta um no de cada vez
    }
}
