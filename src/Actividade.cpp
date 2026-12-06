#include "Actividade.h"

#include <iostream>
#include "TiposActividade.h"

using namespace std;

Actividade::Actividade(int novoId, const string& novoNome,
                       const string& novaDescricao,
                       const string& novaIntensidade, double novoMet)
    : id(novoId), nome(novoNome), descricao(novaDescricao),
      intensidade(novaIntensidade), met(novoMet) {}

Actividade::~Actividade() {}

int Actividade::getId() const { return id; }
string Actividade::getNome() const { return nome; }
string Actividade::getDescricao() const { return descricao; }
string Actividade::getIntensidade() const { return intensidade; }
double Actividade::getMet() const { return met; }

double Actividade::calorias(int minutos, double pesoKg) const {
    return met * pesoKg * (minutos / 60.0);
}

void Actividade::mostrar() const {
    cout << "ID: " << id << " | " << nome << " | " << categoria()
         << " | Intensidade: " << intensidade << endl;
    cout << "    " << descricao << endl;
    cout << "    " << recomendacao() << endl;
}

Actividade* Actividade::criar(const string& categoria, int id,
                              const string& nome, const string& descricao,
                              const string& intensidade, double met) {
    if (categoria == "Cardio") {
        return new ActividadeCardio(id, nome, descricao, intensidade, met);
    }
    if (categoria == "Forca") {
        return new ActividadeForca(id, nome, descricao, intensidade, met);
    }
    if (categoria == "Flexibilidade") {
        return new ActividadeFlexibilidade(id, nome, descricao, intensidade, met);
    }
    return nullptr;
}
