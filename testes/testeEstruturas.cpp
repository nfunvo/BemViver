// Testes automaticos das estruturas feitas a mao: lista, pilha e fila.
// Corre sem menus nem base de dados. Termina com codigo 0 se tudo estiver certo.

#include <iostream>

#include "FilaSessoes.h"
#include "ListaTreinos.h"
#include "PilhaDesfazer.h"

using namespace std;

static int falhas = 0;

static void verificar(bool condicao, const char* descricao) {
    if (condicao) {
        cout << "  ok     " << descricao << "\n";
    } else {
        cout << "  FALHOU " << descricao << "\n";
        falhas++;
    }
}

static Treino treino(int id) {
    return Treino(id, 1, "Corrida", 30, "01/01/2026");
}

static Sessao sessao(int id) {
    return Sessao(id, 1, "Corrida", 30, "01/01/2026");
}

static void testarLista() {
    cout << "\nListaTreinos\n";
    ListaTreinos lista;

    verificar(lista.estaVazia() && lista.tamanho() == 0, "comeca vazia");
    verificar(!lista.removerPorId(1), "remover numa lista vazia devolve false");

    lista.inserirNoFim(treino(1));
    lista.inserirNoFim(treino(2));
    lista.inserirNoFim(treino(3));
    verificar(lista.tamanho() == 3, "inserir 3 elementos");
    verificar(lista.procurarPorId(2) != nullptr, "procurar um existente");
    verificar(lista.procurarPorId(9) == nullptr, "procurar um inexistente devolve nullptr");

    verificar(lista.removerPorId(2), "remover o do meio");
    verificar(lista.tamanho() == 2 && lista.procurarPorId(2) == nullptr, "o do meio desapareceu");

    verificar(lista.removerPorId(1), "remover o primeiro");
    verificar(lista.getInicio() != nullptr && lista.getInicio()->dados.getId() == 3,
              "o terceiro passou a ser o primeiro");

    verificar(lista.removerPorId(3), "remover o ultimo (e unico)");
    verificar(lista.estaVazia(), "a lista ficou vazia");

    // Se o ponteiro 'fim' nao fosse actualizado, isto rebentava:
    lista.inserirNoFim(treino(4));
    lista.inserirNoFim(treino(5));
    verificar(lista.tamanho() == 2 && lista.getInicio()->dados.getId() == 4 &&
              lista.getInicio()->proximo->dados.getId() == 5,
              "inserir depois de esvaziar funciona (o fim foi actualizado)");

    lista.limpar();
    verificar(lista.estaVazia(), "limpar esvazia a lista");
}

static void testarPilha() {
    cout << "\nPilhaDesfazer\n";
    PilhaDesfazer pilha;

    verificar(pilha.estaVazia(), "comeca vazia");
    verificar(pilha.desempilhar() == -1, "desempilhar numa pilha vazia devolve -1");

    pilha.empilhar(10);
    pilha.empilhar(20);
    pilha.empilhar(30);
    verificar(pilha.tamanho() == 3, "empilhar 3 elementos");
    verificar(pilha.desempilhar() == 30, "sai primeiro o ultimo a entrar (LIFO)");
    verificar(pilha.desempilhar() == 20, "depois o anterior");

    pilha.limpar();
    verificar(pilha.estaVazia() && pilha.desempilhar() == -1, "limpar esvazia a pilha");
}

static void testarFila() {
    cout << "\nFilaSessoes\n";
    FilaSessoes fila;
    Sessao saida;

    verificar(fila.estaVazia() && fila.frente() == nullptr, "comeca vazia");
    verificar(!fila.desenfileirar(saida), "desenfileirar numa fila vazia devolve false");

    fila.enfileirar(sessao(1));
    fila.enfileirar(sessao(2));
    fila.enfileirar(sessao(3));
    verificar(fila.tamanho() == 3, "enfileirar 3 elementos");
    verificar(fila.frente()->getId() == 1, "a frente e o primeiro a entrar");

    verificar(fila.desenfileirar(saida) && saida.getId() == 1, "sai primeiro o primeiro a entrar (FIFO)");
    verificar(fila.desenfileirar(saida) && saida.getId() == 2, "depois o segundo");
    verificar(fila.desenfileirar(saida) && saida.getId() == 3, "depois o terceiro");
    verificar(fila.estaVazia(), "a fila ficou vazia");

    // Se o ponteiro 'fim' nao fosse anulado, isto rebentava:
    fila.enfileirar(sessao(4));
    verificar(fila.tamanho() == 1 && fila.frente()->getId() == 4,
              "enfileirar depois de esvaziar funciona");

    fila.limpar();
    verificar(fila.estaVazia(), "limpar esvazia a fila");
}

int main() {
    testarLista();
    testarPilha();
    testarFila();

    cout << "\n";
    if (falhas == 0) {
        cout << "Todos os testes passaram.\n";
        return 0;
    }
    cout << falhas << " teste(s) falharam.\n";
    return 1;
}
