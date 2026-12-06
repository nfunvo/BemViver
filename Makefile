# Compilar e testar o BemViver.   Uso (no terminal do MSYS2, com o pacote "make"):
#   make          compila o programa  -> build/BemViver
#   make teste    compila e corre os testes que NAO precisam de PostgreSQL
#   make limpar   apaga a pasta build
# (As mesmas instrucoes, sem o make, estao no README.md.)

CXX      ?= g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude

ifeq ($(OS),Windows_NT)
EXE := .exe
endif

LIBS_PG := $(shell pkg-config --libs libpqxx 2>/dev/null)
ifeq ($(strip $(LIBS_PG)),)
LIBS_PG := -lpqxx -lpq
endif

SRC_PG    := src/Database.cpp src/RepositorioPostgres.cpp
SRC_COMUM := $(filter-out $(SRC_PG),$(wildcard src/*.cpp))

all: build/BemViver$(EXE)

build/BemViver$(EXE): main.cpp $(SRC_COMUM) $(SRC_PG)
	mkdir -p build
	$(CXX) $(CXXFLAGS) main.cpp $(SRC_COMUM) $(SRC_PG) $(LIBS_PG) -o $@

build/testeBD$(EXE): testes/testeBD.cpp $(SRC_COMUM) $(SRC_PG)
	mkdir -p build
	$(CXX) $(CXXFLAGS) testes/testeBD.cpp $(SRC_COMUM) $(SRC_PG) $(LIBS_PG) -o $@

build/testeSistema$(EXE): testes/testeSistema.cpp $(SRC_COMUM)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -Itestes testes/testeSistema.cpp $(SRC_COMUM) -o $@

build/testeEstruturas$(EXE): testes/testeEstruturas.cpp $(SRC_COMUM)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -Itestes testes/testeEstruturas.cpp $(SRC_COMUM) -o $@

teste: build/testeEstruturas$(EXE) build/testeSistema$(EXE)
	./build/testeEstruturas$(EXE)
	./build/testeSistema$(EXE) < testes/entrada_exemplo.txt > /dev/null && echo "testeSistema: terminou sem erros"

limpar:
	rm -rf build

.PHONY: all teste limpar
