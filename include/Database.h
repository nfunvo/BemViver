
#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <string>

class Database {
private:
    pqxx::connection conexao;

public:
    explicit Database(const std::string& dadosLigacao);

    bool estaConectada() const;

    pqxx::connection& obterConexao();
};

#endif
