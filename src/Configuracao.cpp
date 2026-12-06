#include "Configuracao.h"

#include <fstream>
#include <stdexcept>

using namespace std;

string lerLigacao(const string& ficheiro) {
    ifstream entrada(ficheiro);

    if (!entrada.is_open()) {
        throw runtime_error(
            "Nao foi possivel abrir '" + ficheiro + "'. "
            "Copie config.exemplo.txt para config.txt, preencha os dados "
            "e execute o programa a partir da pasta do projecto.");
    }

    string linha;
    while (getline(entrada, linha)) {
        // remove espacos e '\r' no fim (ficheiros criados no Windows)
        size_t fim = linha.find_last_not_of(" \t\r");
        if (fim == string::npos) {
            continue;                       // linha vazia
        }
        linha = linha.substr(0, fim + 1);

        if (linha[0] == '#') {
            continue;                       // comentario
        }
        return linha;
    }

    throw runtime_error("O ficheiro '" + ficheiro + "' esta vazio.");
}
