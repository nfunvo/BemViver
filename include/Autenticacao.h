#ifndef AUTENTICACAO_H
#define AUTENTICACAO_H

#include <string>
#include "IRepositorio.h"

// Regras de registo e login. Nao conhece SQL: fala com o IRepositorio.
class Autenticacao {
private:
    IRepositorio& repositorio;

public:
    explicit Autenticacao(IRepositorio& novoRepositorio);

    // true se a conta foi criada
    bool registar(const std::string& nomeUtilizador,
                  const std::string& palavraPasse);

    // devolve o id do utilizador, ou -1 se os dados estiverem errados
    int login(const std::string& nomeUtilizador,
              const std::string& palavraPasse);
};

#endif
