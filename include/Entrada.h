#ifndef ENTRADA_H
#define ENTRADA_H

#include <string>

// Funcoes de leitura segura do teclado.
// Todas repetem a pergunta ate o utilizador dar um valor valido.

std::string lerTexto(const std::string& mensagem);
int         lerInteiro(const std::string& mensagem, int minimo, int maximo);
double      lerDecimal(const std::string& mensagem, double minimo, double maximo);
std::string lerData(const std::string& mensagem);   // formato DD/MM/AAAA

// Converte "15/11/2026" em "2026-11-15" (formato que a base de dados espera).
// A data tem de estar ja validada (usar lerData).
std::string dataParaISO(const std::string& data);

#endif
