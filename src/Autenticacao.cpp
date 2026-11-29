
#include "Autenticacao.h"

#include <iostream>

using namespace std;

Autenticacao::Autenticacao(Database& database)
    : bd(database) {
}

bool Autenticacao::nomeUtilizadorDisponivel(
    const string& nomeUtilizador
) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "SELECT id_utilizador FROM utilizador "
        "WHERE LOWER(nome_utilizador) = LOWER($1)",
        pqxx::params{nomeUtilizador}
    );

    transacao.commit();

    return resultado.empty();
}

bool Autenticacao::registar(
    const string& nomeUtilizador,
    const string& palavraPasse
) {
    if (nomeUtilizador.empty() || palavraPasse.empty()) {
        cout << "Preencha todos os campos.\n";
        return false;
    }

    if (!nomeUtilizadorDisponivel(nomeUtilizador)) {
        cout << "Este nome de utilizador ja esta em uso.\n";
        return false;
    }

    pqxx::work transacao{bd.obterConexao()};

    transacao.exec(
        "INSERT INTO utilizador "
        "(nome_utilizador, password_hash) "
        "VALUES ($1, crypt($2, gen_salt('bf', 12)))",
        pqxx::params{nomeUtilizador, palavraPasse}
    );

    transacao.commit();

    cout << "Conta criada com sucesso!\n";
    return true;
}

int Autenticacao::login(
    const string& nomeUtilizador,
    const string& palavraPasse
) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "SELECT id_utilizador FROM utilizador "
        "WHERE LOWER(nome_utilizador) = LOWER($1) "
        "AND password_hash = crypt($2, password_hash)",
        pqxx::params{nomeUtilizador, palavraPasse}
    );

    transacao.commit();

    if (resultado.empty()) {
        cout << "Nome de utilizador ou palavra-passe incorrectos.\n";
        return -1;
    }

    return resultado[0]["id_utilizador"].as<int>();
}
