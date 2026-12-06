#include "Catalogo.h"

#include <iostream>
#include "Entrada.h"

using namespace std;

Catalogo::Catalogo() : itens(nullptr), quantidade(0), capacidade(0) {}

Catalogo::~Catalogo() {
    limpar();
}

void Catalogo::limpar() {
    for (int i = 0; i < quantidade; i++) {
        delete itens[i];          // liberta cada actividade
    }
    delete[] itens;               // liberta o array de ponteiros

    itens = nullptr;
    quantidade = 0;
    capacidade = 0;
}

void Catalogo::adicionar(Actividade* actividade) {
    if (actividade == nullptr) {
        return;
    }

    if (quantidade == capacidade) {       // array cheio: crescer
        int novaCapacidade = (capacidade == 0) ? 4 : capacidade * 2;
        Actividade** novo = new Actividade*[novaCapacidade];

        for (int i = 0; i < quantidade; i++) {
            novo[i] = itens[i];
        }

        delete[] itens;
        itens = novo;
        capacidade = novaCapacidade;
    }

    itens[quantidade] = actividade;
    quantidade++;
}

void Catalogo::listar() const {
    if (quantidade == 0) {
        cout << "O catalogo esta vazio.\n";
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        itens[i]->mostrar();          // polimorfismo: cada tipo responde a sua maneira
    }
}

int Catalogo::total() const {
    return quantidade;
}

const Actividade* Catalogo::procurarPorId(int id) const {
    for (int i = 0; i < quantidade; i++) {
        if (itens[i]->getId() == id) {
            return itens[i];
        }
    }
    return nullptr;
}

const Actividade* Catalogo::escolher() const {
    if (quantidade == 0) {
        cout << "Nao existem actividades no catalogo.\n";
        return nullptr;
    }

    listar();

    int codigo = lerInteiro("\nEscolha o ID da actividade (0 para cancelar): ", 0, 9999);
    if (codigo == 0) {
        cout << "Operacao cancelada.\n";
        return nullptr;
    }

    const Actividade* escolhida = procurarPorId(codigo);
    if (escolhida == nullptr) {
        cout << "\nActividade nao encontrada!\n";
    }
    return escolhida;
}
