#include "Autenticacao.h"

#include <iostream>

using namespace std;

Autenticacao::Autenticacao(IRepositorio& novoRepositorio)
    : repositorio(novoRepositorio) {}

bool Autenticacao::registar(const string& nomeUtilizador,
                            const string& palavraPasse) {
    if (nomeUtilizador.empty() || palavraPasse.empty()) {
        cout << "Preencha todos os campos.\n";
        return false;
    }

    if (nomeUtilizador.size() < 3 || nomeUtilizador.size() > 50) {
        cout << "O nome de utilizador deve ter entre 3 e 50 caracteres.\n";
        return false;
    }

    if (palavraPasse.size() < 6) {
        cout << "A palavra-passe deve ter pelo menos 6 caracteres.\n";
        return false;
    }

    if (repositorio.existeUtilizador(nomeUtilizador)) {
        cout << "Este nome de utilizador ja esta em uso.\n";
        return false;
    }

    repositorio.criarUtilizador(nomeUtilizador, palavraPasse);

    cout << "Conta criada com sucesso!\n";
    return true;
}

int Autenticacao::login(const string& nomeUtilizador,
                        const string& palavraPasse) {
    int id = repositorio.validarLogin(nomeUtilizador, palavraPasse);

    if (id < 0) {
        cout << "Nome de utilizador ou palavra-passe incorrectos.\n";
    }
    return id;
}
