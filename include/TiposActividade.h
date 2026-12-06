#ifndef TIPOSACTIVIDADE_H
#define TIPOSACTIVIDADE_H

#include "Actividade.h"

class ActividadeCardio : public Actividade {
public:
    ActividadeCardio(int id, const std::string& nome, const std::string& descricao,
                     const std::string& intensidade, double met);

    std::string categoria() const override;
    std::string recomendacao() const override;
};

class ActividadeForca : public Actividade {
public:
    ActividadeForca(int id, const std::string& nome, const std::string& descricao,
                    const std::string& intensidade, double met);

    std::string categoria() const override;
    std::string recomendacao() const override;
};

class ActividadeFlexibilidade : public Actividade {
public:
    ActividadeFlexibilidade(int id, const std::string& nome, const std::string& descricao,
                            const std::string& intensidade, double met);

    std::string categoria() const override;
    std::string recomendacao() const override;
};

#endif
