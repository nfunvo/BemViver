#include "TiposActividade.h"

using namespace std;

// ---------- Cardio ----------
ActividadeCardio::ActividadeCardio(int id, const string& nome, const string& descricao,
                                   const string& intensidade, double met)
    : Actividade(id, nome, descricao, intensidade, met) {}

string ActividadeCardio::categoria() const {
    return "Cardio";
}

string ActividadeCardio::recomendacao() const {
    return "Meta semanal (OMS, adultos): 150 a 300 minutos de intensidade moderada.";
}

// ---------- Forca ----------
ActividadeForca::ActividadeForca(int id, const string& nome, const string& descricao,
                                 const string& intensidade, double met)
    : Actividade(id, nome, descricao, intensidade, met) {}

string ActividadeForca::categoria() const {
    return "Forca";
}

string ActividadeForca::recomendacao() const {
    return "Meta semanal (OMS, adultos): reforco muscular em pelo menos 2 dias.";
}

// ---------- Flexibilidade ----------
ActividadeFlexibilidade::ActividadeFlexibilidade(int id, const string& nome, const string& descricao,
                                                 const string& intensidade, double met)
    : Actividade(id, nome, descricao, intensidade, met) {}

string ActividadeFlexibilidade::categoria() const {
    return "Flexibilidade";
}

string ActividadeFlexibilidade::recomendacao() const {
    return "Complementa os outros treinos: ajuda na mobilidade e na recuperacao.";
}
