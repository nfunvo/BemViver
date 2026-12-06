#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H

#include <string>
#include "Catalogo.h"
#include "ListaTreinos.h"

// Calcula resumos a partir dos treinos registados.
// Nao guarda dados nem tem estado: todos os metodos sao estaticos
// e recebem os treinos como parametro.
class Estatisticas {
public:
    static int totalTreinos(const ListaTreinos& treinos);
    static int totalMinutos(const ListaTreinos& treinos);
    static double mediaDuracao(const ListaTreinos& treinos);

    // Nome da actividade mais praticada ("" se nao houver treinos).
    // Em caso de empate, fica a primeira por ordem alfabetica.
    static std::string actividadeMaisFrequente(const ListaTreinos& treinos);

    // Calorias aproximadas (MET x peso x horas) de todos os treinos.
    static double totalCalorias(const ListaTreinos& treinos,
                                const Catalogo& catalogo, double pesoKg);

    // Minutos treinados em cada mes, por ordem cronologica.
    static void mostrarMinutosPorMes(const ListaTreinos& treinos);

    static void mostrarResumo(const ListaTreinos& treinos,
                              const Catalogo& catalogo, double pesoKg);
};

#endif
