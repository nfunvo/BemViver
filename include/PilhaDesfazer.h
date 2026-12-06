#ifndef PILHADESFAZER_H
#define PILHADESFAZER_H

// No da pilha: o ID de um treino e o no que esta por baixo.
struct NoPilha {
    int idTreino;
    NoPilha* abaixo;   // nullptr no fundo da pilha
};

// Pilha (LIFO) feita a mao: guarda os IDs dos treinos registados,
// para permitir "desfazer o ultimo treino". So se mexe no TOPO.
class PilhaDesfazer {
private:
    NoPilha* topo;
    int total;

public:
    PilhaDesfazer();
    ~PilhaDesfazer();

    PilhaDesfazer(const PilhaDesfazer&) = delete;
    PilhaDesfazer& operator=(const PilhaDesfazer&) = delete;

    void empilhar(int idTreino);
    int desempilhar();          // devolve o ID do topo, ou -1 se a pilha estiver vazia
    bool estaVazia() const;
    int tamanho() const;
    void limpar();
};

#endif
