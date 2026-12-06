-- =====================================================================
--  BemViver - esquema da base de dados (PostgreSQL)
--
--  1) Criar a base de dados (uma vez, ligado como postgres):
--         CREATE DATABASE bemviver;
--  2) Ligado a base "bemviver", executar este ficheiro:
--         psql -U postgres -d bemviver -f sql/esquema.sql
--     (ou no pgAdmin: Query Tool sobre a base bemviver, colar e executar)
--
--  Se ja tinha uma versao anterior da base de dados, apague-a e crie-a de novo:
--         DROP DATABASE bemviver;   CREATE DATABASE bemviver;
-- =====================================================================

-- crypt() e gen_salt(): usadas para guardar as palavras-passe com hash (bcrypt)
CREATE EXTENSION IF NOT EXISTS pgcrypto;

CREATE TABLE IF NOT EXISTS utilizador (
    id_utilizador   SERIAL PRIMARY KEY,
    nome_utilizador VARCHAR(50) NOT NULL,
    password_hash   TEXT        NOT NULL,
    -- perfil (preenchido pelo utilizador depois de criar a conta)
    nome            VARCHAR(100),
    idade           INTEGER CHECK (idade BETWEEN 1 AND 120),
    peso            NUMERIC(5,2) CHECK (peso > 0),
    altura          NUMERIC(4,2) CHECK (altura > 0)
);

-- nomes de utilizador unicos, sem distinguir maiusculas de minusculas
CREATE UNIQUE INDEX IF NOT EXISTS idx_utilizador_nome
    ON utilizador (LOWER(nome_utilizador));

CREATE TABLE IF NOT EXISTS actividade (
    id_actividade INTEGER PRIMARY KEY,
    nome          VARCHAR(100) NOT NULL,
    descricao     VARCHAR(200),
    intensidade   VARCHAR(10)  NOT NULL,
    categoria     VARCHAR(20)  NOT NULL
                  CHECK (categoria IN ('Cardio', 'Forca', 'Flexibilidade')),
    met           NUMERIC(4,1) NOT NULL CHECK (met > 0)   -- equivalente metabolico (calorias)
);

CREATE TABLE IF NOT EXISTS treino (
    id_treino     SERIAL PRIMARY KEY,
    id_utilizador INTEGER NOT NULL REFERENCES utilizador(id_utilizador) ON DELETE CASCADE,
    id_actividade INTEGER NOT NULL REFERENCES actividade(id_actividade),
    duracao       INTEGER NOT NULL CHECK (duracao > 0),     -- minutos
    data_treino   DATE    NOT NULL
);

CREATE TABLE IF NOT EXISTS sessao_agendada (
    id_sessao        SERIAL PRIMARY KEY,
    id_utilizador    INTEGER NOT NULL REFERENCES utilizador(id_utilizador) ON DELETE CASCADE,
    id_actividade    INTEGER NOT NULL REFERENCES actividade(id_actividade),
    duracao_prevista INTEGER NOT NULL CHECK (duracao_prevista > 0),
    data_prevista    DATE    NOT NULL
);

-- Actividades iniciais. Os valores MET sao APROXIMADOS (Compendio de Actividades
-- Fisicas): confirmem e citem a fonte no relatorio.
INSERT INTO actividade (id_actividade, nome, descricao, intensidade, categoria, met) VALUES
    (1, 'Caminhada',   'Caminhar ao ar livre',        'Baixa', 'Cardio',        3.5),
    (2, 'Corrida',     'Corrida continua',            'Alta',  'Cardio',        9.8),
    (3, 'Ciclismo',    'Passeio de bicicleta',        'Media', 'Cardio',        7.5),
    (4, 'Musculacao',  'Exercicios com pesos',        'Alta',  'Forca',         6.0),
    (5, 'Natacao',     'Exercicios na agua',          'Media', 'Cardio',        5.8),
    (6, 'Yoga',        'Exercicios de flexibilidade', 'Baixa', 'Flexibilidade', 2.5),
    (7, 'Danca',       'Movimentos ritmicos',         'Media', 'Cardio',        5.0),
    (8, 'Alongamento', 'Flexibilidade muscular',      'Baixa', 'Flexibilidade', 2.3)
ON CONFLICT (id_actividade) DO NOTHING;

-- ---------------------------------------------------------------------
--  RECOMENDADO: um utilizador da base de dados so para a aplicacao,
--  em vez de usar o superutilizador "postgres". Retire os "--" e escolha
--  uma palavra-passe (a mesma que vai pôr em config.txt).
-- ---------------------------------------------------------------------
-- CREATE USER bemviver_app WITH PASSWORD 'escolha-uma-palavra-passe';
-- GRANT SELECT ON actividade TO bemviver_app;
-- GRANT SELECT, INSERT, UPDATE ON utilizador TO bemviver_app;
-- GRANT SELECT, INSERT, DELETE ON treino, sessao_agendada TO bemviver_app;
-- GRANT USAGE ON ALL SEQUENCES IN SCHEMA public TO bemviver_app;
