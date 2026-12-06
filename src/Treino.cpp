#include "Treino.h"

#include <iostream>
#include "Entrada.h"

using namespace std;

// Definicao do atributo estatico (obrigatoria fora da classe)
int Treino::totalRegistados = 0;

Treino::Treino()
    : id(0), idActividade(0), nomeActividade(""), duracao(0), data("") {}

Treino::Treino(int novoId, int novoIdActividade, const string& novoNome,
               int novaDuracao, const string& novaData)
    : id(novoId), idActividade(novoIdActividade), nomeActividade(novoNome),
      duracao(novaDuracao), data(novaData) {}

bool Treino::registar(const Catalogo& catalogo) {
    cout << "\n===== REGISTO DE TREINO =====\n\n";

    const Actividade* escolhida = catalogo.escolher();
    if (escolhida == nullptr) {
        return false;
    }

    // Os dados ficam em variaveis locais ate estarem todos validos.
    int novaDuracao = lerInteiro("Duracao do treino (minutos): ", 1, 1440);
    string novaData = lerData("Data do treino (DD/MM/AAAA): ");

    id = 0;
    idActividade = escolhida->getId();
    nomeActividade = escolhida->getNome();
    duracao = novaDuracao;
    data = novaData;

    return true;
}

void Treino::setId(int novoId) { id = novoId; }

void Treino::mostrar() const {
    cout << "Treino #" << id << " | " << nomeActividade
         << " | " << duracao << " min | " << data << endl;
}

int Treino::getId() const { return id; }
int Treino::getIdActividade() const { return idActividade; }
int Treino::getDuracao() const { return duracao; }
string Treino::getNomeActividade() const { return nomeActividade; }
string Treino::getData() const { return data; }

void Treino::contarRegisto() { totalRegistados++; }
int Treino::getTotalRegistados() { return totalRegistados; }
