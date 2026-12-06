#ifndef ACTIVIDADE_H
#define ACTIVIDADE_H

#include <string>

// Classe-base ABSTRACTA: nao se pode criar uma Actividade directamente,
// apenas os seus tipos (Cardio, Forca, Flexibilidade).
class Actividade {
private:
    int id;
    std::string nome;
    std::string descricao;
    std::string intensidade;
    double met;      // equivalente metabolico, usado no calculo das calorias

public:
    Actividade(int novoId, const std::string& novoNome,
               const std::string& novaDescricao,
               const std::string& novaIntensidade, double novoMet);
    virtual ~Actividade();

    int getId() const;
    std::string getNome() const;
    std::string getDescricao() const;
    std::string getIntensidade() const;
    double getMet() const;

    // Calorias aproximadas = MET x peso (kg) x horas
    double calorias(int minutos, double pesoKg) const;

    // Cada tipo de actividade responde a sua maneira (polimorfismo)
    virtual std::string categoria() const = 0;
    virtual std::string recomendacao() const = 0;

    virtual void mostrar() const;

    // Metodo estatico: cria o tipo certo a partir do nome da categoria.
    // Devolve nullptr se a categoria for desconhecida.
    // Quem chama fica responsavel por libertar o objecto (delete).
    static Actividade* criar(const std::string& categoria, int id,
                             const std::string& nome,
                             const std::string& descricao,
                             const std::string& intensidade, double met);
};

#endif
