#ifndef SESSAO_H
#define SESSAO_H

#include <string>
#include "Catalogo.h"
#include "Treino.h"

// Uma sessao de treino AGENDADA (ainda nao realizada).
class Sessao {
private:
    int id;                        // gerado pela base de dados
    int idActividade;
    std::string nomeActividade;
    int duracaoPrevista;           // minutos
    std::string data;              // DD/MM/AAAA

public:
    Sessao();
    Sessao(int novoId, int novoIdActividade, const std::string& novoNome,
           int novaDuracao, const std::string& novaData);

    bool agendar(const Catalogo& catalogo);   // pede os dados; false se cancelar
    Treino paraTreino() const;                // o treino que resulta de a concluir

    void setId(int novoId);
    void mostrar() const;

    int getId() const;
    int getIdActividade() const;
    int getDuracaoPrevista() const;
    std::string getNomeActividade() const;
    std::string getData() const;
};

#endif
