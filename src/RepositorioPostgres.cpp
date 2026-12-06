#include "RepositorioPostgres.h"

#include "Actividade.h"
#include "Catalogo.h"
#include "Entrada.h"
#include "FilaSessoes.h"
#include "ListaTreinos.h"
#include "Sessao.h"
#include "Treino.h"
#include "Utilizador.h"

using namespace std;

RepositorioPostgres::RepositorioPostgres(Database& database)
    : bd(database) {}

// =====================================================================
//  CONTAS
// =====================================================================

bool RepositorioPostgres::existeUtilizador(const string& nomeUtilizador) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "SELECT id_utilizador FROM utilizador "
        "WHERE LOWER(nome_utilizador) = LOWER($1)",
        pqxx::params{nomeUtilizador}
    );

    transacao.commit();

    return !resultado.empty();
}

void RepositorioPostgres::criarUtilizador(const string& nomeUtilizador,
                                          const string& palavraPasse) {
    pqxx::work transacao{bd.obterConexao()};

    // O hash e calculado pela propria base de dados (pgcrypto, bcrypt)
    transacao.exec(
        "INSERT INTO utilizador (nome_utilizador, password_hash) "
        "VALUES ($1, crypt($2, gen_salt('bf', 12)))",
        pqxx::params{nomeUtilizador, palavraPasse}
    );

    transacao.commit();
}

int RepositorioPostgres::validarLogin(const string& nomeUtilizador,
                                      const string& palavraPasse) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "SELECT id_utilizador FROM utilizador "
        "WHERE LOWER(nome_utilizador) = LOWER($1) "
        "AND password_hash = crypt($2, password_hash)",
        pqxx::params{nomeUtilizador, palavraPasse}
    );

    transacao.commit();

    if (resultado.empty()) {
        return -1;
    }

    return resultado[0]["id_utilizador"].as<int>();
}

// =====================================================================
//  PERFIL
// =====================================================================

bool RepositorioPostgres::carregarPerfil(int idUtilizador, Utilizador& utilizador) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "SELECT nome, idade, peso, altura FROM utilizador "
        "WHERE id_utilizador = $1",
        pqxx::params{idUtilizador}
    );

    transacao.commit();

    if (resultado.empty()) {
        return false;
    }

    // Um utilizador novo ainda nao preencheu o perfil: as colunas sao NULL
    if (resultado[0]["nome"].is_null() || resultado[0]["idade"].is_null() ||
        resultado[0]["peso"].is_null() || resultado[0]["altura"].is_null()) {
        return false;
    }

    utilizador.definirPerfil(
        resultado[0]["nome"].as<string>(),
        resultado[0]["idade"].as<int>(),
        resultado[0]["peso"].as<double>(),
        resultado[0]["altura"].as<double>()
    );
    return true;
}

void RepositorioPostgres::guardarPerfil(int idUtilizador, const Utilizador& utilizador) {
    pqxx::work transacao{bd.obterConexao()};

    transacao.exec(
        "UPDATE utilizador SET nome = $1, idade = $2, peso = $3, altura = $4 "
        "WHERE id_utilizador = $5",
        pqxx::params{utilizador.getNome(), utilizador.getIdade(),
                     utilizador.getPeso(), utilizador.getAltura(), idUtilizador}
    );

    transacao.commit();
}

// =====================================================================
//  CATALOGO
// =====================================================================

void RepositorioPostgres::carregarActividades(Catalogo& catalogo) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "SELECT id_actividade, nome, COALESCE(descricao, '') AS descricao, "
        "intensidade, categoria, met "
        "FROM actividade ORDER BY id_actividade"
    );

    transacao.commit();

    catalogo.limpar();

    for (const auto& linha : resultado) {
        // Actividade::criar escolhe o tipo certo (Cardio, Forca, Flexibilidade)
        Actividade* actividade = Actividade::criar(
            linha["categoria"].as<string>(),
            linha["id_actividade"].as<int>(),
            linha["nome"].as<string>(),
            linha["descricao"].as<string>(),
            linha["intensidade"].as<string>(),
            linha["met"].as<double>()
        );

        catalogo.adicionar(actividade);   // o catalogo fica dono do objecto
    }
}

// =====================================================================
//  TREINOS
// =====================================================================

void RepositorioPostgres::carregarTreinos(int idUtilizador, ListaTreinos& lista) {
    pqxx::work transacao{bd.obterConexao()};

    // to_char devolve a data ja em DD/MM/AAAA, que e o formato usado no programa
    pqxx::result resultado = transacao.exec(
        "SELECT t.id_treino, t.id_actividade, a.nome, t.duracao, "
        "to_char(t.data_treino, 'DD/MM/YYYY') AS data_texto "
        "FROM treino t JOIN actividade a ON a.id_actividade = t.id_actividade "
        "WHERE t.id_utilizador = $1 "
        "ORDER BY t.data_treino, t.id_treino",
        pqxx::params{idUtilizador}
    );

    transacao.commit();

    lista.limpar();

    for (const auto& linha : resultado) {
        lista.inserirNoFim(Treino(
            linha["id_treino"].as<int>(),
            linha["id_actividade"].as<int>(),
            linha["nome"].as<string>(),
            linha["duracao"].as<int>(),
            linha["data_texto"].as<string>()
        ));
    }
}

int RepositorioPostgres::inserirTreino(int idUtilizador, const Treino& treino) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "INSERT INTO treino (id_utilizador, id_actividade, duracao, data_treino) "
        "VALUES ($1, $2, $3, $4::date) RETURNING id_treino",
        pqxx::params{idUtilizador, treino.getIdActividade(), treino.getDuracao(),
                     dataParaISO(treino.getData())}
    );

    transacao.commit();

    return resultado[0]["id_treino"].as<int>();
}

bool RepositorioPostgres::apagarTreino(int idUtilizador, int idTreino) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "DELETE FROM treino WHERE id_treino = $1 AND id_utilizador = $2",
        pqxx::params{idTreino, idUtilizador}
    );

    transacao.commit();

    return resultado.affected_rows() > 0;
}

// =====================================================================
//  SESSOES AGENDADAS
// =====================================================================

void RepositorioPostgres::carregarSessoes(int idUtilizador, FilaSessoes& fila) {
    pqxx::work transacao{bd.obterConexao()};

    // Ordem de insercao (id_sessao): e a ordem da fila (FIFO)
    pqxx::result resultado = transacao.exec(
        "SELECT s.id_sessao, s.id_actividade, a.nome, s.duracao_prevista, "
        "to_char(s.data_prevista, 'DD/MM/YYYY') AS data_texto "
        "FROM sessao_agendada s JOIN actividade a ON a.id_actividade = s.id_actividade "
        "WHERE s.id_utilizador = $1 "
        "ORDER BY s.id_sessao",
        pqxx::params{idUtilizador}
    );

    transacao.commit();

    fila.limpar();

    for (const auto& linha : resultado) {
        fila.enfileirar(Sessao(
            linha["id_sessao"].as<int>(),
            linha["id_actividade"].as<int>(),
            linha["nome"].as<string>(),
            linha["duracao_prevista"].as<int>(),
            linha["data_texto"].as<string>()
        ));
    }
}

int RepositorioPostgres::inserirSessao(int idUtilizador, const Sessao& sessao) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "INSERT INTO sessao_agendada "
        "(id_utilizador, id_actividade, duracao_prevista, data_prevista) "
        "VALUES ($1, $2, $3, $4::date) RETURNING id_sessao",
        pqxx::params{idUtilizador, sessao.getIdActividade(), sessao.getDuracaoPrevista(),
                     dataParaISO(sessao.getData())}
    );

    transacao.commit();

    return resultado[0]["id_sessao"].as<int>();
}

bool RepositorioPostgres::apagarSessao(int idUtilizador, int idSessao) {
    pqxx::work transacao{bd.obterConexao()};

    pqxx::result resultado = transacao.exec(
        "DELETE FROM sessao_agendada WHERE id_sessao = $1 AND id_utilizador = $2",
        pqxx::params{idSessao, idUtilizador}
    );

    transacao.commit();

    return resultado.affected_rows() > 0;
}
