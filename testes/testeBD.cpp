// Testa a ligacao ao PostgreSQL e a leitura do catalogo.
// Precisa de config.txt na pasta onde e executado. Ver README.md.

#include <exception>
#include <iostream>

#include "Catalogo.h"
#include "Configuracao.h"
#include "Database.h"
#include "RepositorioPostgres.h"

using namespace std;

int main() {
    try {
        Database bd(lerLigacao("config.txt"));

        if (!bd.estaConectada()) {
            cout << "Sem ligacao.\n";
            return 1;
        }
        cout << "BemViver ligado ao PostgreSQL!\n";

        RepositorioPostgres repositorio(bd);
        Catalogo catalogo;
        repositorio.carregarActividades(catalogo);

        cout << "\nActividades lidas da base de dados: " << catalogo.total() << "\n\n";
        catalogo.listar();
    }
    catch (const exception& erro) {
        cerr << "Erro: " << erro.what() << endl;
        return 1;
    }

    return 0;
}
