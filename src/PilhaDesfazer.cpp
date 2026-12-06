#include "PilhaDesfazer.h"

PilhaDesfazer::PilhaDesfazer() : topo(nullptr), total(0) {}

PilhaDesfazer::~PilhaDesfazer() {
    limpar();
}

void PilhaDesfazer::empilhar(int idTreino) {
    NoPilha* novo = new NoPilha;
    novo->idTreino = idTreino;
    novo->abaixo = topo;        // o antigo topo fica por baixo do novo
    topo = novo;
    total++;
}

int PilhaDesfazer::desempilhar() {
    if (topo == nullptr) {
        return -1;
    }

    NoPilha* antigo = topo;
    int id = antigo->idTreino;

    topo = antigo->abaixo;      // o no de baixo passa a ser o topo
    delete antigo;
    total--;

    return id;
}

bool PilhaDesfazer::estaVazia() const { return topo == nullptr; }
int PilhaDesfazer::tamanho() const { return total; }

void PilhaDesfazer::limpar() {
    while (topo != nullptr) {
        desempilhar();
    }
}
