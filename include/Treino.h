#ifndef TREINO_H
#define TREINO_H

#include <string>
#include "Catalogo.h"

class Treino {
private:
    static int totalRegistados;    // atributo estatico: treinos registados nesta execucao

    int id;                        // gerado pela base de dados (0 = ainda nao gravado)
    int idActividade;
    std::string nomeActividade;
    int duracao;                   // em minutos
    std::string data;              // DD/MM/AAAA

public:
    Treino();
    Treino(int novoId, int novoIdActividade, const std::string& novoNome,
           int novaDuracao, const std::string& novaData);

    // Pede os dados ao utilizador. Devolve false se cancelar
    // (nesse caso o objecto fica intacto). O id so e definido depois de gravar.
    bool registar(const Catalogo& catalogo);

    void setId(int novoId);
    void mostrar() const;

    int getId() const;
    int getIdActividade() const;
    int getDuracao() const;
    std::string getNomeActividade() const;
    std::string getData() const;

    static void contarRegisto();
    static int getTotalRegistados();
};

#endif
