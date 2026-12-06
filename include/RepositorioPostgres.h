#ifndef REPOSITORIOPOSTGRES_H
#define REPOSITORIOPOSTGRES_H

#include <string>
#include "Database.h"
#include "IRepositorio.h"

// Implementacao do IRepositorio para PostgreSQL.
// E a UNICA classe do programa que contem SQL.
// Todas as consultas usam parametros ($1, $2...) e nunca texto concatenado.
class RepositorioPostgres : public IRepositorio {
private:
    Database& bd;

public:
    explicit RepositorioPostgres(Database& database);

    bool existeUtilizador(const std::string& nomeUtilizador) override;
    void criarUtilizador(const std::string& nomeUtilizador,
                         const std::string& palavraPasse) override;
    int validarLogin(const std::string& nomeUtilizador,
                     const std::string& palavraPasse) override;

    bool carregarPerfil(int idUtilizador, Utilizador& utilizador) override;
    void guardarPerfil(int idUtilizador, const Utilizador& utilizador) override;

    void carregarActividades(Catalogo& catalogo) override;

    void carregarTreinos(int idUtilizador, ListaTreinos& lista) override;
    int inserirTreino(int idUtilizador, const Treino& treino) override;
    bool apagarTreino(int idUtilizador, int idTreino) override;

    void carregarSessoes(int idUtilizador, FilaSessoes& fila) override;
    int inserirSessao(int idUtilizador, const Sessao& sessao) override;
    bool apagarSessao(int idUtilizador, int idSessao) override;
};

#endif
