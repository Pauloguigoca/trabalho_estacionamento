#include "fila.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct no_fila
  {
  int id_veiculo;
  struct no_fila* prox;
  } NoFila;

struct fila
  {
  NoFila* inicio;
  NoFila* fim;
  };

Fila* fila_criar(void)
  {
  Fila* f = malloc(sizeof(Fila));
  if (!f) return NULL;
  f->inicio = NULL;
  f->fim = NULL;
  return f;
  }

void fila_destruir(Fila* f)
  {
  if (!f) return;
  while (!fila_vazia(f))
    {
    fila_desenfileirar(f);
    }
  free(f);
  }

bool fila_vazia(Fila* f)
  {
  return (f == NULL || f->inicio == NULL);
  }

void fila_enfileirar(Fila* f, int id_veiculo)
  {
  NoFila* novo = malloc(sizeof(NoFila));
  if (!novo) return;
  novo->id_veiculo = id_veiculo;
  novo->prox = NULL;

  if (fila_vazia(f))
    {
    f->inicio = novo;
    }
  else
    {
    f->fim->prox = novo;
    }
  f->fim = novo;
  }

int fila_desenfileirar(Fila* f)
  {
  if (fila_vazia(f)) return -1;
  NoFila* temp = f->inicio;
  int id = temp->id_veiculo;
  f->inicio = f->inicio->prox;
  if (f->inicio == NULL)
    {
    f->fim = NULL;
    }
  free(temp);
  return id;
  }

int fila_frente(Fila* f)
  {
  if (fila_vazia(f)) return -1;
  return f->inicio->id_veiculo;
  }

void fila_imprimir(Fila* f)
  {
  printf("Fila de espera: ");
  if (fila_vazia(f))
    {
    printf("(vazia)\n");
    return;
    }
  NoFila* atual = f->inicio;
  while (atual)
    {
    printf("[%d] ", atual->id_veiculo);
    atual = atual->prox;
    }
  printf("\n");
  }
