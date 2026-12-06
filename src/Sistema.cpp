#include "Sistema.h"

#include <cstdio>
#include <exception>
#include <iostream>
#include "Entrada.h"
#include "Estatisticas.h"

using namespace std;

Sistema::Sistema(IRepositorio& novoRepositorio)
    : repositorio(novoRepositorio), autenticacao(novoRepositorio) {}

// =====================================================================
//  ENTRADA (login / criar conta)
// =====================================================================

void Sistema::mostrarMenuEntrada() const {
    cout << "\n=============================\n";
    cout << "          BEMVIVER\n";
    cout << "   Sistema de Bem-Estar\n";
    cout << "=============================\n";
    cout << "1. Entrar\n";
    cout << "2. Criar conta\n";
    cout << "0. Sair\n";
}

bool Sistema::entrar() {
    cout << "\n--- ENTRAR ---\n";

    string nome = lerTexto("Nome de utilizador: ");
    string palavraPasse = lerTexto("Palavra-passe: ");

    int id = autenticacao.login(nome, palavraPasse);
    if (id < 0) {
        return false;
    }

    utilizador.iniciarSessao(id, nome);
    carregarDados();

    cout << "\nBem-vindo, " << nome << "!\n";
    return true;
}

void Sistema::criarConta() {
    cout << "\n--- CRIAR CONTA ---\n";

    string nome = lerTexto("Nome de utilizador (3 a 50 caracteres): ");
    string palavraPasse = lerTexto("Palavra-passe (minimo 6 caracteres): ");

    autenticacao.registar(nome, palavraPasse);
}

void Sistema::menuEntrada() {
    int opcao;

    do {
        mostrarMenuEntrada();
        opcao = lerInteiro("Opcao: ", 0, 2);

        try {
            switch (opcao) {
                case 1:
                    if (entrar()) {
                        menuPrincipal();
                        terminarSessao();
                    }
                    break;
                case 2:
                    criarConta();
                    break;
                case 0:
                    cout << "\nAte breve!\n";
                    break;
            }
        } catch (const exception& erro) {
            cout << "\nErro: " << erro.what() << "\n";
            terminarSessao();
        }
    } while (opcao != 0);
}

// =====================================================================
//  SESSAO
// =====================================================================

// Traz da base de dados tudo o que pertence ao utilizador.
// As estruturas em memoria (lista, fila) sao uma copia desses dados.
void Sistema::carregarDados() {
    int id = utilizador.getId();

    repositorio.carregarPerfil(id, utilizador);
    repositorio.carregarActividades(catalogo);
    repositorio.carregarTreinos(id, treinos);
    repositorio.carregarSessoes(id, sessoes);

    desfazer.limpar();
}

void Sistema::terminarSessao() {
    utilizador.limpar();
    catalogo.limpar();
    treinos.limpar();
    desfazer.limpar();
    sessoes.limpar();
}

void Sistema::mostrarMenuPrincipal() const {
    cout << "\n=============================\n";
    cout << "          BEMVIVER\n";
    cout << "=============================\n";
    cout << "1.  Os meus dados\n";
    cout << "2.  Ver os meus dados e IMC\n";
    cout << "3.  Ver actividades disponiveis\n";
    cout << "4.  Registar treino\n";
    cout << "5.  Ver treinos registados\n";
    cout << "6.  Remover treino\n";
    cout << "7.  Desfazer ultimo treino\n";
    cout << "8.  Agendar sessao\n";
    cout << "9.  Ver sessoes agendadas\n";
    cout << "10. Concluir proxima sessao\n";
    cout << "11. Ver estatisticas\n";
    cout << "0.  Terminar sessao\n";
}

void Sistema::menuPrincipal() {
    int opcao;

    do {
        mostrarMenuPrincipal();
        opcao = lerInteiro("Opcao: ", 0, 11);

        try {
            switch (opcao) {
                case 1:  registarDados();         break;
                case 2:  verDados();              break;
                case 3:  verActividades();        break;
                case 4:  registarTreino();        break;
                case 5:  verTreinos();            break;
                case 6:  removerTreino();         break;
                case 7:  desfazerUltimoTreino();  break;
                case 8:  agendarSessao();         break;
                case 9:  verSessoes();            break;
                case 10: concluirProximaSessao(); break;
                case 11: verEstatisticas();       break;
                case 0:  cout << "\nSessao terminada.\n"; break;
            }
        } catch (const exception& erro) {
            // um erro da base de dados nao fecha o programa: volta ao menu
            cout << "\nErro: " << erro.what() << "\n";
        }
    } while (opcao != 0);
}

// =====================================================================
//  OPCOES DO MENU
// =====================================================================

void Sistema::registarDados() {
    // Trabalha numa copia: so substitui os dados em memoria se a gravacao correr bem.
    Utilizador novo = utilizador;
    novo.inserirDados();

    repositorio.guardarPerfil(utilizador.getId(), novo);
    utilizador = novo;

    cout << "\nDados guardados.\n";
}

void Sistema::verDados() const {
    if (!utilizador.temDados()) {
        cout << "\nAinda nao registou os seus dados (opcao 1).\n";
        return;
    }

    utilizador.mostrarDados();
    printf("IMC: %.1f\n", utilizador.calcularIMC());

    if (utilizador.getIdade() >= 18) {
        cout << "Classificacao (adultos): " << utilizador.classificarIMC() << endl;
    } else {
        cout << "A classificacao do IMC so e indicada para adultos.\n";
    }
}

void Sistema::verActividades() const {
    cout << "\n===== ACTIVIDADES DISPONIVEIS =====\n";
    catalogo.listar();
}

void Sistema::registarTreino() {
    Treino novo;

    if (!novo.registar(catalogo)) {
        return;
    }

    // 1) grava na base de dados (que gera o ID)  2) so depois actualiza a memoria
    int id = repositorio.inserirTreino(utilizador.getId(), novo);
    novo.setId(id);

    treinos.inserirNoFim(novo);
    desfazer.empilhar(id);
    Treino::contarRegisto();

    cout << "\nTreino registado com sucesso!\n";
}

void Sistema::verTreinos() const {
    cout << "\n===== TREINOS REGISTADOS =====\n";
    treinos.listar();
}

void Sistema::removerTreino() {
    cout << "\n===== REMOVER TREINO =====\n";

    if (treinos.estaVazia()) {
        cout << "Ainda nao ha treinos registados.\n";
        return;
    }

    treinos.listar();

    int id = lerInteiro("\nID do treino a remover (0 para cancelar): ", 0, 999999);
    if (id == 0) {
        cout << "Remocao cancelada.\n";
        return;
    }

    if (treinos.procurarPorId(id) == nullptr) {
        cout << "\nTreino nao encontrado!\n";
        return;
    }

    repositorio.apagarTreino(utilizador.getId(), id);
    treinos.removerPorId(id);

    cout << "\nTreino removido.\n";
}

void Sistema::desfazerUltimoTreino() {
    cout << "\n===== DESFAZER ULTIMO TREINO =====\n";

    // O topo da pilha e o treino mais recente. Se esse ja foi removido
    // pela opcao 6, passa-se ao seguinte.
    while (!desfazer.estaVazia()) {
        int id = desfazer.desempilhar();

        if (treinos.procurarPorId(id) == nullptr) {
            continue;
        }

        repositorio.apagarTreino(utilizador.getId(), id);
        treinos.removerPorId(id);

        cout << "Treino #" << id << " desfeito.\n";
        return;
    }

    cout << "Nao ha nada para desfazer.\n";
}

void Sistema::agendarSessao() {
    Sessao nova;

    if (!nova.agendar(catalogo)) {
        return;
    }

    int id = repositorio.inserirSessao(utilizador.getId(), nova);
    nova.setId(id);

    sessoes.enfileirar(nova);

    cout << "\nSessao agendada! Posicao na fila: " << sessoes.tamanho() << "\n";
}

void Sistema::verSessoes() const {
    cout << "\n===== SESSOES AGENDADAS (por ordem) =====\n";
    sessoes.listar();
}

void Sistema::concluirProximaSessao() {
    cout << "\n===== CONCLUIR PROXIMA SESSAO =====\n";

    const Sessao* proxima = sessoes.frente();
    if (proxima == nullptr) {
        cout << "Nao ha sessoes agendadas.\n";
        return;
    }

    cout << "Proxima sessao: ";
    proxima->mostrar();

    int confirma = lerInteiro("Concluir esta sessao? (1 = sim, 0 = nao): ", 0, 1);
    if (confirma == 0) {
        cout << "Nada alterado.\n";
        return;
    }

    // Copiar o que vamos precisar ANTES de retirar a sessao da fila
    // (o ponteiro 'proxima' deixa de ser valido depois de desenfileirar).
    int idSessao = proxima->getId();
    Treino treino = proxima->paraTreino();

    int idTreino = repositorio.inserirTreino(utilizador.getId(), treino);
    treino.setId(idTreino);
    repositorio.apagarSessao(utilizador.getId(), idSessao);

    Sessao retirada;
    sessoes.desenfileirar(retirada);

    treinos.inserirNoFim(treino);
    desfazer.empilhar(idTreino);
    Treino::contarRegisto();

    cout << "\nSessao concluida e registada como treino #" << idTreino << ".\n";
}

void Sistema::verEstatisticas() const {
    Estatisticas::mostrarResumo(treinos, catalogo, utilizador.getPeso());
}

// =====================================================================

void Sistema::executar() {
    menuEntrada();
}
