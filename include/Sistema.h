#ifndef SISTEMA_H
#define SISTEMA_H

#include "Autenticacao.h"
#include "Catalogo.h"
#include "FilaSessoes.h"
#include "IRepositorio.h"
#include "ListaTreinos.h"
#include "PilhaDesfazer.h"
#include "Utilizador.h"

// Coordena o programa: guarda os dados da sessao e liga o menu as restantes
// classes. Nao tem SQL (usa o IRepositorio), nem calculos (usa as Estatisticas).
class Sistema {
private:
    IRepositorio& repositorio;
    Autenticacao autenticacao;

    // Dados do utilizador com sessao iniciada (copia em memoria da base de dados)
    Utilizador utilizador;
    Catalogo catalogo;
    ListaTreinos treinos;
    PilhaDesfazer desfazer;
    FilaSessoes sessoes;

    // ---- entrada ----
    void menuEntrada();
    void mostrarMenuEntrada() const;
    bool entrar();
    void criarConta();

    // ---- sessao ----
    void carregarDados();
    void terminarSessao();
    void menuPrincipal();
    void mostrarMenuPrincipal() const;

    // ---- opcoes do menu principal ----
    void registarDados();
    void verDados() const;
    void verActividades() const;
    void registarTreino();
    void verTreinos() const;
    void removerTreino();
    void desfazerUltimoTreino();
    void agendarSessao();
    void verSessoes() const;
    void concluirProximaSessao();
    void verEstatisticas() const;

public:
    explicit Sistema(IRepositorio& novoRepositorio);
    void executar();
};

#endif
