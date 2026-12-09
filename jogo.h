#ifndef JOGO_H
#define JOGO_H

#define MAX_JOGOS 1000

typedef struct {
    int id;
    int fase;
    int participante1;
    int participante2;
    int vencedor;
} Jogo;

void listar_jogos(Jogo jogos[], int qtd);

#endif
