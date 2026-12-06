#include "Estatisticas.h"

#include <cstdio>
#include <iostream>
#include <map>

using namespace std;

int Estatisticas::totalTreinos(const ListaTreinos& treinos) {
    return treinos.tamanho();
}

int Estatisticas::totalMinutos(const ListaTreinos& treinos) {
    int total = 0;

    for (const No* p = treinos.getInicio(); p != nullptr; p = p->proximo) {
        total += p->dados.getDuracao();
    }
    return total;
}

double Estatisticas::mediaDuracao(const ListaTreinos& treinos) {
    if (treinos.estaVazia()) {
        return 0.0;   // evita dividir por zero
    }
    return static_cast<double>(totalMinutos(treinos)) / treinos.tamanho();
}

string Estatisticas::actividadeMaisFrequente(const ListaTreinos& treinos) {
    map<string, int> contagens;   // nome da actividade -> numero de treinos

    for (const No* p = treinos.getInicio(); p != nullptr; p = p->proximo) {
        contagens[p->dados.getNomeActividade()]++;
    }

    string melhor = "";
    int maior = 0;

    for (map<string, int>::const_iterator it = contagens.begin();
         it != contagens.end(); ++it) {
        if (it->second > maior) {
            maior = it->second;
            melhor = it->first;
        }
    }
    return melhor;
}

double Estatisticas::totalCalorias(const ListaTreinos& treinos,
                                   const Catalogo& catalogo, double pesoKg) {
    double total = 0.0;

    for (const No* p = treinos.getInicio(); p != nullptr; p = p->proximo) {
        const Actividade* actividade = catalogo.procurarPorId(p->dados.getIdActividade());

        if (actividade != nullptr) {
            total += actividade->calorias(p->dados.getDuracao(), pesoKg);
        }
    }
    return total;
}

void Estatisticas::mostrarMinutosPorMes(const ListaTreinos& treinos) {
    const char* nomesMeses[12] = {
        "Janeiro", "Fevereiro", "Marco", "Abril", "Maio", "Junho",
        "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"
    };

    // A chave e "AAAA/MM" (e nao "MM/AAAA") para o map ordenar cronologicamente.
    map<string, int> minutos;

    for (const No* p = treinos.getInicio(); p != nullptr; p = p->proximo) {
        string data = p->dados.getData();                    // DD/MM/AAAA
        string chave = data.substr(6, 4) + "/" + data.substr(3, 2);
        minutos[chave] += p->dados.getDuracao();
    }

    cout << "\nMinutos por mes:\n";

    for (map<string, int>::const_iterator it = minutos.begin();
         it != minutos.end(); ++it) {
        int mes = stoi(it->first.substr(5, 2));
        string ano = it->first.substr(0, 4);
        cout << "  " << nomesMeses[mes - 1] << " de " << ano
             << ": " << it->second << " min\n";
    }
}

void Estatisticas::mostrarResumo(const ListaTreinos& treinos,
                                 const Catalogo& catalogo, double pesoKg) {
    cout << "\n===== ESTATISTICAS =====\n";

    if (treinos.estaVazia()) {
        cout << "Ainda nao ha treinos registados.\n";
        return;
    }

    cout << "Total de treinos: " << totalTreinos(treinos) << endl;
    cout << "Tempo total: " << totalMinutos(treinos) << " minutos\n";
    printf("Duracao media: %.1f minutos\n", mediaDuracao(treinos));
    cout << "Actividade mais frequente: " << actividadeMaisFrequente(treinos) << endl;

    if (pesoKg > 0) {
        printf("Calorias estimadas: %.0f kcal (valor aproximado)\n",
               totalCalorias(treinos, catalogo, pesoKg));
    } else {
        cout << "Registe o seu peso (opcao 1) para ver as calorias estimadas.\n";
    }

    cout << "Treinos registados nesta sessao: " << Treino::getTotalRegistados() << endl;

    mostrarMinutosPorMes(treinos);
}
