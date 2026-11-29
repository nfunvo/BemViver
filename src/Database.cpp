
#include "Database.h"

Database::Database(const std::string& dadosLigacao)
    : conexao(dadosLigacao) {
}

bool Database::estaConectada() const {
    return conexao.is_open();
}

pqxx::connection& Database::obterConexao() {
    return conexao;
}
