# BemViver

Sistema de Gestão de Bem-Estar e Actividades Físicas — trabalho de Programação II (C++, PostgreSQL).

Cada utilizador cria uma conta, regista os seus dados (para o IMC), os treinos que faz, agenda sessões futuras e consulta estatísticas da sua evolução.

## O que é preciso

- `g++` com C++20 (MSYS2 UCRT64) e a biblioteca **libpqxx**
- **PostgreSQL** (servidor)

## 1. Preparar a base de dados

1. No pgAdmin ou `psql`, ligado como `postgres`: `CREATE DATABASE bemviver;`
2. Ligado à base `bemviver`, executar `sql/esquema.sql` (cria as tabelas e as 8 actividades).
   Se já tinha uma versão anterior da base de dados: `DROP DATABASE bemviver;` e voltar a criar.
3. Recomendado: criar um utilizador só para a aplicação (o ficheiro SQL tem os comandos no fim, comentados).

## 2. Configurar a ligação

Copie `config.exemplo.txt` para `config.txt` e preencha o utilizador e a palavra-passe.
O `config.txt` **não vai para o Git** (está no `.gitignore`). Execute sempre o programa **a partir da pasta do projecto**.

## 3. Compilar e executar

No terminal do MSYS2 (UCRT64), na pasta do projecto:

```
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Iinclude main.cpp src/*.cpp -lpqxx -lpq -o build/BemViver
./build/BemViver
```

(ou `make`, se tiver o pacote `make`: `pacman -S make`.) Se o `-lpqxx -lpq` falhar, tente `$(pkg-config --libs libpqxx)` no lugar.

## 4. Testar

| Teste | Precisa de PostgreSQL? | Como correr |
|---|---|---|
| Estruturas (lista, pilha, fila) | Não | `make teste` |
| Programa completo com BD em memória | Não | `build/testeSistema < testes/entrada_exemplo.txt` |
| Ligação à base de dados | Sim | `make build/testeBD` e correr `build/testeBD` |

## Estrutura

```
main.cpp                    ponto de entrada
include/ e src/             código (um .h e um .cpp por classe)
sql/esquema.sql             tabelas e dados iniciais
testes/                     testes e repositório em memória
config.exemplo.txt          modelo da ligação à base de dados
```

Camadas: `main` → `Sistema` (menus) → `IRepositorio` (interface) ← `RepositorioPostgres` (único sítio com SQL).

## Onde está cada exigência do PDF

| Exigência | Onde |
|---|---|
| Funções e procedimentos | `Entrada.cpp` (leituras e validações), `Configuracao.cpp`, `Estatisticas.cpp` |
| Arrays e strings | `Estatisticas.cpp` (nomes dos meses), `Entrada.cpp` (dias de cada mês), `Utilizador.cpp` (limites do IMC) |
| Ponteiros | Nós das estruturas, `Catalogo::procurarPorId`, `Actividade*` no catálogo |
| Alocação dinâmica | `new`/`delete` nas estruturas; `new[]`/`delete[]` e crescimento do array em `Catalogo.cpp` |
| Listas, pilhas e filas | `ListaTreinos` (treinos), `PilhaDesfazer` (desfazer último treino), `FilaSessoes` (sessões agendadas) |
| Classes, objectos, encapsulamento | Todas as classes (atributos privados) |
| Herança e polimorfismo | `Actividade` (abstracta) → `ActividadeCardio`, `ActividadeForca`, `ActividadeFlexibilidade` (`TiposActividade.*`) |
| Interfaces | `IRepositorio` (só métodos virtuais puros) |
| Métodos e atributos estáticos | `Treino::totalRegistados`, `Actividade::criar`, métodos de `Estatisticas` |
| Base de dados relacional | PostgreSQL via libpqxx: `Database`, `RepositorioPostgres`, `sql/esquema.sql` |

## Notas

- **Base de dados:** o PDF indica MySQL, PostgreSQL, Oracle ou SQL Server. O SQLite não consta da lista, por isso o projecto usa PostgreSQL.
- **Valores MET** (calorias) e **metas da OMS** são aproximados: confirmem as fontes e citem-nas no relatório.
- **Limitação conhecida:** concluir uma sessão grava o treino e apaga a sessão em duas operações separadas. Se a base de dados falhar entre as duas, a sessão pode ficar repetida.
