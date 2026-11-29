#ifndef AUTENTICACAO_H
#define AUTENTICACAO_H

#include <string>
#include "Database.h"

class Autenticacao {
    private:
        Database& bd;

        bool nomeUtilizadorDisponivel(
            const std::string& nomeUtilizador
        );

    public:
        explicit Autenticacao(Database& database);

        bool registar(
            const std::string& nomeUtilizador,
            const std::string& password
        );

        int login(
            const std::string& nomeUtilizador,
            const std::string& password
        );

};

#endif