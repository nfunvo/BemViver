
#include <iostream>
#include "Database.h"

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

        if (bd.estaConectada()) {
            cout << "BemViver conectado ao PostgreSQL!\n";
        }
    }
    catch (const exception& erro) {
        cerr << "Erro: " << erro.what() << endl;
        return 1;
    }

    return 0;
}
