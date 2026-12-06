#include <exception>
#include <iostream>

#include "Configuracao.h"
#include "Database.h"
#include "RepositorioPostgres.h"
#include "Sistema.h"

using namespace std;

int main() {
    try {
        // Os dados de ligacao (incluindo a palavra-passe) ficam em config.txt,
        // que NAO vai para o Git.
        string ligacao = lerLigacao("config.txt");

        Database bd(ligacao);
        RepositorioPostgres repositorio(bd);

        Sistema sistema(repositorio);
        sistema.executar();
    }
    catch (const exception& erro) {
        cerr << "Erro: " << erro.what() << endl;
        return 1;
    }

    return 0;
}
