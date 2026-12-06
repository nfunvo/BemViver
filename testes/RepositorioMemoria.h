#ifndef REPOSITORIOMEMORIA_H
#define REPOSITORIOMEMORIA_H

// Implementacao do IRepositorio SO EM MEMORIA, para testar o programa sem
// PostgreSQL. Os dados perdem-se quando o programa termina.
// Prova tambem que o Sistema depende da interface e nao do PostgreSQL.

#include <cctype>
#include <string>
#include <vector>

#include "Actividade.h"
#include "Catalogo.h"
#include "FilaSessoes.h"
#include "IRepositorio.h"
#include "ListaTreinos.h"
#include "Sessao.h"
#include "Treino.h"
#include "Utilizador.h"

class RepositorioMemoria : public IRepositorio {
private:
    struct Conta {
        int id;
        std::string login;
        std::string palavraPasse;
        bool temPerfil;
        std::string nome;
        int idade;
        double peso;
        double altura;
    };
    struct TreinoGuardado { int idUtilizador; Treino treino; };
    struct SessaoGuardada { int idUtilizador; Sessao sessao; };

    std::vector<Conta> contas;
    std::vector<TreinoGuardado> treinosGuardados;
    std::vector<SessaoGuardada> sessoesGuardadas;
    int proximoIdConta = 1;
    int proximoIdTreino = 1;
    int proximoIdSessao = 1;

    static std::string minusculas(std::string texto) {
        for (size_t i = 0; i < texto.size(); i++) {
            texto[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(texto[i])));
        }
        return texto;
    }

    Conta* procurarConta(int id) {
        for (size_t i = 0; i < contas.size(); i++) {
            if (contas[i].id == id) return &contas[i];
        }
        return nullptr;
    }

public:
    bool existeUtilizador(const std::string& nomeUtilizador) override {
        for (size_t i = 0; i < contas.size(); i++) {
            if (minusculas(contas[i].login) == minusculas(nomeUtilizador)) return true;
        }
        return false;
    }

    void criarUtilizador(const std::string& nomeUtilizador,
                         const std::string& palavraPasse) override {
        Conta nova = {proximoIdConta++, nomeUtilizador, palavraPasse, false, "", 0, 0.0, 0.0};
        contas.push_back(nova);
    }

    int validarLogin(const std::string& nomeUtilizador,
                     const std::string& palavraPasse) override {
        for (size_t i = 0; i < contas.size(); i++) {
            if (minusculas(contas[i].login) == minusculas(nomeUtilizador) &&
                contas[i].palavraPasse == palavraPasse) {
                return contas[i].id;
            }
        }
        return -1;
    }

    bool carregarPerfil(int idUtilizador, Utilizador& utilizador) override {
        Conta* c = procurarConta(idUtilizador);
        if (c == nullptr || !c->temPerfil) return false;
        utilizador.definirPerfil(c->nome, c->idade, c->peso, c->altura);
        return true;
    }

    void guardarPerfil(int idUtilizador, const Utilizador& utilizador) override {
        Conta* c = procurarConta(idUtilizador);
        if (c == nullptr) return;
        c->temPerfil = true;
        c->nome = utilizador.getNome();
        c->idade = utilizador.getIdade();
        c->peso = utilizador.getPeso();
        c->altura = utilizador.getAltura();
    }

    void carregarActividades(Catalogo& catalogo) override {
        catalogo.limpar();
        catalogo.adicionar(Actividade::criar("Cardio", 1, "Caminhada", "Caminhar ao ar livre", "Baixa", 3.5));
        catalogo.adicionar(Actividade::criar("Cardio", 2, "Corrida", "Corrida continua", "Alta", 9.8));
        catalogo.adicionar(Actividade::criar("Cardio", 3, "Ciclismo", "Passeio de bicicleta", "Media", 7.5));
        catalogo.adicionar(Actividade::criar("Forca", 4, "Musculacao", "Exercicios com pesos", "Alta", 6.0));
        catalogo.adicionar(Actividade::criar("Cardio", 5, "Natacao", "Exercicios na agua", "Media", 5.8));
        catalogo.adicionar(Actividade::criar("Flexibilidade", 6, "Yoga", "Exercicios de flexibilidade", "Baixa", 2.5));
        catalogo.adicionar(Actividade::criar("Cardio", 7, "Danca", "Movimentos ritmicos", "Media", 5.0));
        catalogo.adicionar(Actividade::criar("Flexibilidade", 8, "Alongamento", "Flexibilidade muscular", "Baixa", 2.3));
    }

    void carregarTreinos(int idUtilizador, ListaTreinos& lista) override {
        lista.limpar();
        for (size_t i = 0; i < treinosGuardados.size(); i++) {
            if (treinosGuardados[i].idUtilizador == idUtilizador) {
                lista.inserirNoFim(treinosGuardados[i].treino);
            }
        }
    }

    int inserirTreino(int idUtilizador, const Treino& treino) override {
        Treino copia = treino;
        copia.setId(proximoIdTreino++);
        treinosGuardados.push_back({idUtilizador, copia});
        return copia.getId();
    }

    bool apagarTreino(int idUtilizador, int idTreino) override {
        for (size_t i = 0; i < treinosGuardados.size(); i++) {
            if (treinosGuardados[i].idUtilizador == idUtilizador &&
                treinosGuardados[i].treino.getId() == idTreino) {
                treinosGuardados.erase(treinosGuardados.begin() + static_cast<long>(i));
                return true;
            }
        }
        return false;
    }

    void carregarSessoes(int idUtilizador, FilaSessoes& fila) override {
        fila.limpar();
        for (size_t i = 0; i < sessoesGuardadas.size(); i++) {
            if (sessoesGuardadas[i].idUtilizador == idUtilizador) {
                fila.enfileirar(sessoesGuardadas[i].sessao);
            }
        }
    }

    int inserirSessao(int idUtilizador, const Sessao& sessao) override {
        Sessao copia = sessao;
        copia.setId(proximoIdSessao++);
        sessoesGuardadas.push_back({idUtilizador, copia});
        return copia.getId();
    }

    bool apagarSessao(int idUtilizador, int idSessao) override {
        for (size_t i = 0; i < sessoesGuardadas.size(); i++) {
            if (sessoesGuardadas[i].idUtilizador == idUtilizador &&
                sessoesGuardadas[i].sessao.getId() == idSessao) {
                sessoesGuardadas.erase(sessoesGuardadas.begin() + static_cast<long>(i));
                return true;
            }
        }
        return false;
    }
};

#endif
