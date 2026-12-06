#include "Sessao.h"

#include <iostream>
#include "Entrada.h"

using namespace std;

Sessao::Sessao()
    : id(0), idActividade(0), nomeActividade(""), duracaoPrevista(0), data("") {}

Sessao::Sessao(int novoId, int novoIdActividade, const string& novoNome,
               int novaDuracao, const string& novaData)
    : id(novoId), idActividade(novoIdActividade), nomeActividade(novoNome),
      duracaoPrevista(novaDuracao), data(novaData) {}

bool Sessao::agendar(const Catalogo& catalogo) {
    cout << "\n===== AGENDAR SESSAO =====\n\n";

    const Actividade* escolhida = catalogo.escolher();
    if (escolhida == nullptr) {
        return false;
    }

    int novaDuracao = lerInteiro("Duracao prevista (minutos): ", 1, 1440);
    string novaData = lerData("Data prevista (DD/MM/AAAA): ");

    id = 0;
    idActividade = escolhida->getId();
    nomeActividade = escolhida->getNome();
    duracaoPrevista = novaDuracao;
    data = novaData;

    return true;
}

Treino Sessao::paraTreino() const {
    return Treino(0, idActividade, nomeActividade, duracaoPrevista, data);
}

void Sessao::setId(int novoId) { id = novoId; }

void Sessao::mostrar() const {
    cout << "Sessao #" << id << " | " << nomeActividade
         << " | " << duracaoPrevista << " min previstos | " << data << endl;
}

int Sessao::getId() const { return id; }
int Sessao::getIdActividade() const { return idActividade; }
int Sessao::getDuracaoPrevista() const { return duracaoPrevista; }
string Sessao::getNomeActividade() const { return nomeActividade; }
string Sessao::getData() const { return data; }
