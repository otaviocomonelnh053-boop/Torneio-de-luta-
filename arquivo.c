#include <stdio.h>
#include "arquivo.h"

void carregar_dados(Participante participantes[], int *qtdP,
                    Jogo jogos[], int *qtdJ) {
    FILE *arquivo;
    char linha[150];

    *qtdP = 0;
    *qtdJ = 0;

    arquivo = fopen("participantes.txt", "r");
    if (arquivo != NULL) {
        while (fgets(linha, sizeof(linha), arquivo) != NULL &&
               *qtdP < MAX_PARTICIPANTES) {
            Participante p;
            if (sscanf(linha, "%d;%d;%49[^\n]",
                       &p.id, &p.ativo, p.nome) == 3) {
                participantes[*qtdP] = p;
                (*qtdP)++;
            }
        }
        fclose(arquivo);
    }

    arquivo = fopen("jogos.txt", "r");
    if (arquivo != NULL) {
        while (fgets(linha, sizeof(linha), arquivo) != NULL &&
               *qtdJ < MAX_JOGOS) {
            Jogo j;
            if (sscanf(linha, "%d;%d;%d;%d;%d",
                       &j.id, &j.fase, &j.participante1,
                       &j.participante2, &j.vencedor) == 5) {
                jogos[*qtdJ] = j;
                (*qtdJ)++;
            }
        }
        fclose(arquivo);
    }
}

void salvar_dados(Participante participantes[], int qtdP,
                  Jogo jogos[], int qtdJ) {
    FILE *arquivo;
    int i;

    arquivo = fopen("participantes.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao salvar participantes.\n");
        return;
    }
    for (i = 0; i < qtdP; i++)
        fprintf(arquivo, "%d;%d;%s\n", participantes[i].id,
                participantes[i].ativo, participantes[i].nome);
    fclose(arquivo);

    arquivo = fopen("jogos.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao salvar jogos.\n");
        return;
    }
    for (i = 0; i < qtdJ; i++)
        fprintf(arquivo, "%d;%d;%d;%d;%d\n", jogos[i].id,
                jogos[i].fase, jogos[i].participante1,
                jogos[i].participante2, jogos[i].vencedor);
    fclose(arquivo);
}
