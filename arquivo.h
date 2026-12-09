#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "participante.h"
#include "jogo.h"

void carregar_dados(Participante participantes[], int *qtdP,
                    Jogo jogos[], int *qtdJ);
void salvar_dados(Participante participantes[], int qtdP,
                  Jogo jogos[], int qtdJ);

#endif
