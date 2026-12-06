#ifndef UTILIZADOR_H
#define UTILIZADOR_H

#include <string>

class Utilizador {
private:
    int id;                       // id na base de dados (0 = sem sessao)
    std::string nomeUtilizador;   // nome de login
    std::string nome;             // nome da pessoa
    int idade;
    double peso;                  // kg
    double altura;                // metros
    bool preenchido;

public:
    Utilizador();

    void iniciarSessao(int novoId, const std::string& login);
    void limpar();

    void inserirDados();          // pede os dados ao utilizador
    void definirPerfil(const std::string& novoNome, int novaIdade,
                       double novoPeso, double novaAltura);   // usado ao carregar da BD

    void mostrarDados() const;
    double calcularIMC() const;
    std::string classificarIMC() const;
    bool temDados() const;

    int getId() const;
    std::string getNomeUtilizador() const;
    std::string getNome() const;
    int getIdade() const;
    double getPeso() const;
    double getAltura() const;
};

#endif
