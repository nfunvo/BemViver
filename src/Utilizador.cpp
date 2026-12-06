#include "Utilizador.h"

#include <iostream>
#include "Entrada.h"

using namespace std;

Utilizador::Utilizador()
    : id(0), nomeUtilizador(""), nome(""), idade(0), peso(0.0), altura(0.0),
      preenchido(false) {}

void Utilizador::iniciarSessao(int novoId, const string& login) {
    limpar();
    id = novoId;
    nomeUtilizador = login;
}

void Utilizador::limpar() {
    id = 0;
    nomeUtilizador = "";
    nome = "";
    idade = 0;
    peso = 0.0;
    altura = 0.0;
    preenchido = false;
}

void Utilizador::inserirDados() {
    cout << "\n--- OS MEUS DADOS ---\n";

    nome   = lerTexto("Nome: ");
    idade  = lerInteiro("Idade: ", 1, 120);
    peso   = lerDecimal("Peso (kg): ", 1, 500);
    altura = lerDecimal("Altura (metros): ", 0.5, 2.8);

    preenchido = true;
}

void Utilizador::definirPerfil(const string& novoNome, int novaIdade,
                               double novoPeso, double novaAltura) {
    nome = novoNome;
    idade = novaIdade;
    peso = novoPeso;
    altura = novaAltura;
    preenchido = true;
}

void Utilizador::mostrarDados() const {
    cout << "\n--- DADOS DO UTILIZADOR ---\n";

    cout << "Utilizador: " << nomeUtilizador << endl;
    cout << "Nome: " << nome << endl;
    cout << "Idade: " << idade << " anos" << endl;
    cout << "Peso: " << peso << " kg" << endl;
    cout << "Altura: " << altura << " m" << endl;
}

double Utilizador::calcularIMC() const {
    if (altura <= 0) {
        return 0;
    }
    return peso / (altura * altura);
}

string Utilizador::classificarIMC() const {
    // Limites para adultos: 18.5 / 25 / 30
    const double limites[3] = {18.5, 25.0, 30.0};
    const char* nomes[4] = {"Abaixo do peso", "Peso normal", "Excesso de peso", "Obesidade"};

    double imc = calcularIMC();
    int posicao = 0;

    while (posicao < 3 && imc >= limites[posicao]) {
        posicao++;
    }
    return nomes[posicao];
}

bool Utilizador::temDados() const { return preenchido; }
int Utilizador::getId() const { return id; }
string Utilizador::getNomeUtilizador() const { return nomeUtilizador; }
string Utilizador::getNome() const { return nome; }
int Utilizador::getIdade() const { return idade; }
double Utilizador::getPeso() const { return peso; }
double Utilizador::getAltura() const { return altura; }
