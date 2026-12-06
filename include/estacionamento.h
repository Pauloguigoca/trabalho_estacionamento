#ifndef ESTACIONAMENTO_H
#define ESTACIONAMENTO_H

#include <stdbool.h>

typedef struct estacionamento Estacionamento;

Estacionamento* est_criar(int comprimento_cm);
void est_destruir(Estacionamento* est);

void est_solicitar_entrada(Estacionamento* est, int id, int tamanho_cm);
void est_solicitar_saida(Estacionamento* est, int id);
void est_exibir_painel(Estacionamento* est);

#endif
