#ifndef FILA_H
#define FILA_H

#include <stdbool.h>

typedef struct fila Fila;

Fila* fila_criar(void);
void fila_destruir(Fila* f);

bool fila_vazia(Fila* f);
void fila_enfileirar(Fila* f, int id_veiculo);
int fila_desenfileirar(Fila* f);
int fila_frente(Fila* f);

void fila_imprimir(Fila* f);

#endif
