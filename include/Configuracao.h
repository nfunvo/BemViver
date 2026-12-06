#ifndef CONFIGURACAO_H
#define CONFIGURACAO_H

#include <string>

// Le o texto de ligacao a base de dados de um ficheiro (por exemplo config.txt).
// Ignora linhas vazias e linhas que comecam por '#'.
// Lanca std::runtime_error se o ficheiro nao existir ou estiver vazio.
// A palavra-passe fica no ficheiro, e nunca no codigo nem no Git.
std::string lerLigacao(const std::string& ficheiro);

#endif
