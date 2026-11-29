
#include <iostream>
#include <string>

#include "Database.h"
#include "Autenticacao.h"

using namespace std;

int main() {
    try {
        Database bd{
            "host=localhost "
            "port=5432 "
            "dbname=bemviver "
            "user=postgres "
            "password=admin"
        };

        Autenticacao autenticacao{bd};

        int opcao;
        string nomeUtilizador;
        string palavraPasse;

        cout << "===== TESTE DE AUTENTICACAO =====\n";
        cout << "1. Registar\n";
        cout << "2. Login\n";
        cout << "Opcao: ";
        cin >> opcao;

        cout << "Nome de utilizador: ";
        cin >> nomeUtilizador;

        cout << "Palavra-passe: ";
        cin >> palavraPasse;

        if (opcao == 1) {
            autenticacao.registar(
                nomeUtilizador,
                palavraPasse
            );
        }
        else if (opcao == 2) {
            int id = autenticacao.login(
                nomeUtilizador,
                palavraPasse
            );

            if (id != -1) {
                cout << "Login efectuado! ID: " << id << endl;
            }
        }
        else {
            cout << "Opcao invalida.\n";
        }
    }
    catch (const exception& erro) {
        cerr << "Erro: " << erro.what() << endl;
        return 1;
    }

    return 0;
}
