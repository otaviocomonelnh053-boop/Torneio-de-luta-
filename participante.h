#ifndef PARTICIPANTE_H
#define PARTICIPANTE_H

#define MAX_PARTICIPANTES 100
#define TAM_NOME 50

typedef struct {
    int id;
    int ativo;
    char nome[TAM_NOME];
} Participante;

void cadastrar_participante(Participante participantes[], int *qtd);
void listar_participantes(Participante participantes[], int qtd);
void buscar_participante(Participante participantes[], int qtd);
void alterar_participante(Participante participantes[], int qtd);
void excluir_participante(Participante participantes[], int qtd);
int contar_ativos(Participante participantes[], int qtd);
int indice_por_id(Participante participantes[], int qtd, int id);

#endif
