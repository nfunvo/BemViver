#include "ListaTreinos.h"

#include <iostream>

using namespace std;

ListaTreinos::ListaTreinos() : inicio(nullptr), fim(nullptr), total(0) {}

ListaTreinos::~ListaTreinos() {
    limpar();
}

void ListaTreinos::limpar() {
    No* actual = inicio;

    while (actual != nullptr) {
        No* seguinte = actual->proximo;   // guardar ANTES de apagar o no actual
        delete actual;
        actual = seguinte;
    }

    inicio = nullptr;
    fim = nullptr;
    total = 0;
}

void ListaTreinos::inserirNoFim(const Treino& treino) {
    No* novo = new No;
    novo->dados = treino;
    novo->proximo = nullptr;

    if (inicio == nullptr) {      // lista vazia: o novo no e o primeiro e o ultimo
        inicio = novo;
        fim = novo;
    } else {
        fim->proximo = novo;
        fim = novo;
    }

    total++;
}

bool ListaTreinos::removerPorId(int id) {
    No* anterior = nullptr;
    No* actual = inicio;

    // procura o no, guardando sempre o que vem antes dele
    while (actual != nullptr && actual->dados.getId() != id) {
        anterior = actual;
        actual = actual->proximo;
    }

    if (actual == nullptr) {
        return false;             // nao existe
    }

    // "desligar" o no da cadeia
    if (anterior == nullptr) {
        inicio = actual->proximo;         // era o primeiro
    } else {
        anterior->proximo = actual->proximo;
    }

    if (actual == fim) {
        fim = anterior;                   // era o ultimo (anterior e nullptr se ficou vazia)
    }

    delete actual;
    total--;
    return true;
}

const Treino* ListaTreinos::procurarPorId(int id) const {
    for (const No* p = inicio; p != nullptr; p = p->proximo) {
        if (p->dados.getId() == id) {
            return &p->dados;
        }
    }
    return nullptr;
}

void ListaTreinos::listar() const {
    if (inicio == nullptr) {
        cout << "Ainda nao ha treinos registados.\n";
        return;
    }

    for (const No* p = inicio; p != nullptr; p = p->proximo) {
        p->dados.mostrar();
    }
}

int ListaTreinos::tamanho() const { return total; }
bool ListaTreinos::estaVazia() const { return inicio == nullptr; }
const No* ListaTreinos::getInicio() const { return inicio; }
