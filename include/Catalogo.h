#ifndef CATALOGO_H
#define CATALOGO_H

#include "Actividade.h"

// Guarda as actividades disponiveis num ARRAY DINAMICO de ponteiros
// (new[] / delete[]). Os ponteiros apontam para objectos dos varios tipos
// de Actividade, por isso mostrar() e chamado de forma polimorfica.
class Catalogo {
private:
    Actividade** itens;     // array de ponteiros
    int quantidade;
    int capacidade;

public:
    Catalogo();
    ~Catalogo();

    // Proibido copiar: duas copias libertariam os mesmos objectos duas vezes.
    Catalogo(const Catalogo&) = delete;
    Catalogo& operator=(const Catalogo&) = delete;

    // O catalogo passa a ser dono do objecto (liberta-o no destrutor / limpar).
    void adicionar(Actividade* actividade);
    void limpar();

    void listar() const;
    int total() const;

    // nullptr se o ID nao existir.
    // O ponteiro deixa de ser valido depois de limpar().
    const Actividade* procurarPorId(int id) const;

    // Mostra a lista e pede o ID ao utilizador.
    // Devolve nullptr se cancelar ou se o ID nao existir.
    const Actividade* escolher() const;
};

#endif
