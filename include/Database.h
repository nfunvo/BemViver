#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <string>

// Liga ao PostgreSQL (libpqxx). O construtor lanca excepcao se a ligacao falhar.
class Database {
private:
    pqxx::connection conexao;

public:
    explicit Database(const std::string& dadosLigacao);

    bool estaConectada() const;

    pqxx::connection& obterConexao();
};

#endif
