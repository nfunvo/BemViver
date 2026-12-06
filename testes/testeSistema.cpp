// Corre o programa completo com uma "base de dados" em memoria (sem PostgreSQL).
// Util para testar o menu e as regras. Pode escrever as opcoes ou usar
// um ficheiro:  build/testeSistema < testes/entrada_exemplo.txt

#include "RepositorioMemoria.h"
#include "Sistema.h"

int main() {
    RepositorioMemoria repositorio;
    Sistema sistema(repositorio);
    sistema.executar();
    return 0;
}
