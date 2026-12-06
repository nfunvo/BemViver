# BemViver

**Sistema de gestão de bem-estar e actividades físicas**, desenvolvido em C++ com base de dados PostgreSQL.

O BemViver permite a cada pessoa registar os seus treinos e medidas corporais, planear sessões futuras e acompanhar a sua evolução ao longo do tempo, tudo guardado numa base de dados relacional e protegido por conta pessoal.

Projecto de grupo desenvolvido no âmbito da unidade curricular de **Programação II**.

---

## O problema

Quem quer cuidar da saúde através da actividade física tem muitas vezes dificuldade em perceber se está a evoluir: os registos de treinos, as medidas corporais e as sessões planeadas ficam dispersos, perdem-se ou não permitem comparação ao longo do tempo.

O BemViver reúne tudo num só sítio e transforma os registos em indicadores simples de acompanhar.

## O que o sistema faz

- **Contas pessoais.** Cada utilizador cria a sua conta e entra com nome e palavra-passe. As palavras-passe nunca são guardadas em texto: ficam como *hash* (bcrypt).
- **Perfil e IMC.** O utilizador regista nome, idade, peso e altura. O sistema calcula o índice de massa corporal e, para adultos, indica a classificação.
- **Catálogo de actividades.** Caminhada, corrida, ciclismo, musculação, natação, yoga, dança e alongamento, organizadas em três tipos (cardio, força e flexibilidade). Cada tipo mostra a sua meta semanal de referência.
- **Registo de treinos.** Actividade, duração e data. Os treinos podem ser removidos, e o último treino pode ser desfeito.
- **Sessões agendadas.** O utilizador planeia treinos futuros; as sessões são concluídas pela ordem em que foram marcadas e, ao concluir, passam a treino realizado.
- **Estatísticas.** Total de treinos e de minutos, duração média, actividade mais frequente, minutos por mês (para ver a evolução) e uma estimativa de calorias gastas.
- **Persistência.** Perfil, treinos e sessões ficam na base de dados: ao sair e voltar a entrar, tudo continua lá.

> As calorias e as metas semanais são **valores aproximados** (baseados em equivalentes metabólicos e em recomendações da OMS para adultos). O BemViver é um projecto académico e não substitui aconselhamento médico ou de um profissional de saúde.

---

## Tecnologias

| | |
|---|---|
| Linguagem | C++20 |
| Base de dados | PostgreSQL |
| Ligação à base de dados | libpqxx |
| Segurança das palavras-passe | bcrypt, através da extensão `pgcrypto` do PostgreSQL |
| Interface | Consola (menus em texto) |

---

## Arquitectura

O programa está dividido em camadas, e cada uma só conhece a seguinte:

```
        main
          │
       Sistema ─────────── menus e fluxo do programa
        │   │
        │   └── Autenticacao ──┐
        │                      │
   (estruturas em memória)     ▼
   ListaTreinos            IRepositorio  ◄── interface (só métodos virtuais puros)
   PilhaDesfazer                ▲
   FilaSessoes                  │ implementa
   Catalogo                     │
                       RepositorioPostgres ─── único sítio com SQL
                                │
                             Database ─── ligação ao PostgreSQL
```

### Decisões de desenho

**O SQL está todo num só sítio.** Só `RepositorioPostgres` contém SQL. O resto do programa fala com a interface `IRepositorio`, que define *o que* é preciso da base de dados sem dizer *como* se faz. Isto traz duas vantagens: o código fica mais fácil de ler e de explicar, e foi possível testar o programa completo com uma implementação em memória (sem base de dados), o que prova que o sistema não depende do PostgreSQL.

**A base de dados é a fonte da verdade; a memória é uma cópia.** Quando o utilizador entra, os seus treinos e sessões são carregados para a lista ligada e para a fila. Cada alteração é gravada primeiro na base de dados (que gera os identificadores) e só depois reflectida na memória. Assim, um erro de gravação nunca deixa o programa com dados que a base de dados não tem.

**Consultas parametrizadas.** Todas as consultas usam parâmetros (`$1`, `$2`...) e nunca texto concatenado, o que evita erros com apóstrofos e injecção de SQL.

**Segredos fora do código.** Os dados de ligação à base de dados, incluindo a palavra-passe, ficam num ficheiro de configuração excluído do controlo de versões.

**Leitura robusta do teclado.** Todas as leituras são feitas linha a linha e convertidas depois, com validação do formato e do intervalo. Letras onde se esperam números, datas inexistentes (como 31/02) ou campos vazios são rejeitados sem bloquear o programa. Aceita-se tanto `1.65` como `1,65`.

**Erros da base de dados não fecham o programa.** Uma falha pontual mostra uma mensagem e devolve o utilizador ao menu.

---

## Estruturas de dados feitas à mão

Em vez de usar contentores prontos da biblioteca padrão, as estruturas principais foram implementadas de raiz, com ponteiros e alocação dinâmica de memória:

| Estrutura | Para que serve | Característica |
|---|---|---|
| **Lista ligada** (`ListaTreinos`) | Guarda os treinos do utilizador | Inserção no fim em tempo constante; remoção em qualquer posição |
| **Pilha** (`PilhaDesfazer`) | "Desfazer último treino" | LIFO: só se mexe no topo |
| **Fila** (`FilaSessoes`) | Sessões agendadas | FIFO: entra-se no fim, sai-se do início |
| **Array dinâmico** (`Catalogo`) | Catálogo de actividades | Array de ponteiros que cresce quando enche |

Todas libertam a memória no destrutor e têm a cópia proibida, porque duas cópias apontariam para os mesmos nós e libertariam a mesma memória duas vezes.

## Programação orientada a objectos

- **Herança e polimorfismo.** `Actividade` é uma classe abstracta, da qual derivam `ActividadeCardio`, `ActividadeForca` e `ActividadeFlexibilidade`. Cada tipo responde de forma própria à sua categoria e à sua recomendação semanal. O catálogo guarda ponteiros para a classe-base, e uma mesma chamada produz resultados diferentes conforme o tipo.
- **Interface.** `IRepositorio` é uma interface pura, implementada pelo repositório PostgreSQL (e por uma versão em memória usada nos testes).
- **Encapsulamento.** Todos os atributos são privados, com métodos de acesso.
- **Membros estáticos.** Um contador de treinos registados, uma função estática que cria o tipo certo de actividade a partir do seu nome, e a classe de estatísticas, que só tem métodos estáticos.

---

## Modelo de dados

```
utilizador ──< treino >── actividade
     │                        │
     └──< sessao_agendada >───┘
```

| Tabela | Conteúdo |
|---|---|
| `utilizador` | Conta (nome de utilizador único, sem distinguir maiúsculas; palavra-passe com hash) e perfil (nome, idade, peso, altura) |
| `actividade` | Catálogo: nome, descrição, intensidade, categoria e valor MET |
| `treino` | Treinos realizados: utilizador, actividade, duração e data |
| `sessao_agendada` | Sessões planeadas: utilizador, actividade, duração prevista e data |

As relações usam chaves estrangeiras, e há restrições de validade na própria base de dados (idade, peso, altura e durações positivas; categorias permitidas).

---

## Testes

- **Estruturas de dados.** Testes automáticos da lista, da pilha e da fila, com os casos limite que costumam falhar: remover o primeiro, o do meio e o último elemento, esvaziar a estrutura e voltar a inserir, e operar sobre estruturas vazias.
- **Programa completo sem base de dados.** Um cenário de ponta a ponta (criar conta, entrar, preencher o perfil, registar, remover e desfazer treinos, agendar e concluir sessões, ver estatísticas, sair e voltar a entrar) corre contra o repositório em memória.
- **Memória.** Estes testes foram corridos com um detector de fugas de memória e de comportamento indefinido (AddressSanitizer e UBSan), sem qualquer erro reportado.
- **Ligação real.** Um teste separado liga ao PostgreSQL e lê o catálogo.

---

## Estrutura do repositório

```
main.cpp              ponto de entrada
include/ e src/       código: um .h e um .cpp por classe
sql/esquema.sql       tabelas, restrições e actividades iniciais
testes/               testes e repositório em memória
```

---

## Limitações e evolução possível

- Concluir uma sessão grava o treino e apaga a sessão em duas operações separadas; uma falha entre as duas poderia deixar a sessão repetida. O ideal seria uma única transacção.
- A interface é de consola, e a palavra-passe fica visível enquanto se escreve.
- As estatísticas são simples; poderiam incluir comparação entre períodos e metas personalizadas.
- O sistema não impede agendar sessões em datas passadas.
- Os valores de calorias são estimativas gerais, que não consideram idade, sexo nem condição física.