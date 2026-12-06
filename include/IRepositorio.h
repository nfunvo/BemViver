#ifndef IREPOSITORIO_H
#define IREPOSITORIO_H

#include <string>

class Utilizador;
class Catalogo;
class ListaTreinos;
class FilaSessoes;
class Treino;
class Sessao;

// INTERFACE: so metodos virtuais puros, sem dados nem codigo.
// Define o que o programa precisa da base de dados, sem dizer COMO se faz.
// O resto do programa (Sistema, Autenticacao) so conhece esta interface;
// o SQL fica todo na classe que a implementa (RepositorioPostgres).
// Os metodos lancam std::exception se a base de dados falhar.
class IRepositorio {
public:
    virtual ~IRepositorio() {}

    // ---- contas ----
    virtual bool existeUtilizador(const std::string& nomeUtilizador) = 0;
    virtual void criarUtilizador(const std::string& nomeUtilizador,
                                 const std::string& palavraPasse) = 0;
    virtual int validarLogin(const std::string& nomeUtilizador,
                             const std::string& palavraPasse) = 0;   // id, ou -1

    // ---- perfil ----
    virtual bool carregarPerfil(int idUtilizador, Utilizador& utilizador) = 0;
    virtual void guardarPerfil(int idUtilizador, const Utilizador& utilizador) = 0;

    // ---- catalogo de actividades ----
    virtual void carregarActividades(Catalogo& catalogo) = 0;

    // ---- treinos ----
    virtual void carregarTreinos(int idUtilizador, ListaTreinos& lista) = 0;
    virtual int inserirTreino(int idUtilizador, const Treino& treino) = 0;   // devolve o id gerado
    virtual bool apagarTreino(int idUtilizador, int idTreino) = 0;

    // ---- sessoes agendadas ----
    virtual void carregarSessoes(int idUtilizador, FilaSessoes& fila) = 0;
    virtual int inserirSessao(int idUtilizador, const Sessao& sessao) = 0;   // devolve o id gerado
    virtual bool apagarSessao(int idUtilizador, int idSessao) = 0;
};

#endif
