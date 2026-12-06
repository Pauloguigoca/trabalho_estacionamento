#include "arvore_rn.h"
#include <stdio.h>
#include <stdlib.h>

struct no_rn
  {
  DadosTrecho dado;
  Cor cor;
  struct no_rn *esq, *dir, *pai;
  };

struct arvore_rn
  {
  NoRN* raiz;
  NoRN* nil;
  FuncaoComparacao cmp;
  };

static NoRN* criar_no(ArvoreRN* arv, DadosTrecho dado)
  {
  NoRN* novo = malloc(sizeof(NoRN));
  if (!novo) return NULL;
  novo->dado = dado;
  novo->cor = VERMELHO;
  novo->esq = arv->nil;
  novo->dir = arv->nil;
  novo->pai = arv->nil;
  return novo;
  }

ArvoreRN* rn_criar(FuncaoComparacao cmp)
  {
  ArvoreRN* arv = malloc(sizeof(ArvoreRN));
  if (!arv) return NULL;

  arv->nil = malloc(sizeof(NoRN));
  if (!arv->nil)
    {
    free(arv);
    return NULL;
    }
  arv->nil->cor = PRETO;
  arv->nil->esq = arv->nil->dir = arv->nil->pai = arv->nil;
  arv->raiz = arv->nil;
  arv->cmp = cmp;
  return arv;
  }

static void liberar_nos(ArvoreRN* arv, NoRN* no)
  {
  if (no == arv->nil) return;
  liberar_nos(arv, no->esq);
  liberar_nos(arv, no->dir);
  free(no);
  }

void rn_destruir(ArvoreRN* arv)
  {
  if (!arv) return;
  liberar_nos(arv, arv->raiz);
  free(arv->nil);
  free(arv);
  }

static void rotacao_esquerda(ArvoreRN* arv, NoRN* x)
  {
  NoRN* y = x->dir;
  x->dir = y->esq;
  if (y->esq != arv->nil)
    {
    y->esq->pai = x;
    }
  y->pai = x->pai;
  if (x->pai == arv->nil)
    {
    arv->raiz = y;
    }
  else if (x == x->pai->esq)
    {
    x->pai->esq = y;
    }
  else
    {
    x->pai->dir = y;
    }
  y->esq = x;
  x->pai = y;
  }

static void rotacao_direita(ArvoreRN* arv, NoRN* y)
  {
  NoRN* x = y->esq;
  y->esq = x->dir;
  if (x->dir != arv->nil)
    {
    x->dir->pai = y;
    }
  x->pai = y->pai;
  if (y->pai == arv->nil)
    {
    arv->raiz = x;
    }
  else if (y == y->pai->dir)
    {
    y->pai->dir = x;
    }
  else
    {
    y->pai->esq = x;
    }
  x->dir = y;
  y->pai = x;
  }

static void corrigir_insercao(ArvoreRN* arv, NoRN* z)
  {
  while (z->pai->cor == VERMELHO)
    {
    if (z->pai == z->pai->pai->esq)
      {
      NoRN* y = z->pai->pai->dir;
      if (y->cor == VERMELHO)
        {
        z->pai->cor = PRETO;
        y->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        z = z->pai->pai;
        }
      else
        {
        if (z == z->pai->dir)
          {
          z = z->pai;
          rotacao_esquerda(arv, z);
          }
        z->pai->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        rotacao_direita(arv, z->pai->pai);
        }
      }
    else
      {
      NoRN* y = z->pai->pai->esq;
      if (y->cor == VERMELHO)
        {
        z->pai->cor = PRETO;
        y->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        z = z->pai->pai;
        }
      else
        {
        if (z == z->pai->esq)
          {
          z = z->pai;
          rotacao_direita(arv, z);
          }
        z->pai->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        rotacao_esquerda(arv, z->pai->pai);
        }
      }
    }
  arv->raiz->cor = PRETO;
  }

bool rn_inserir(ArvoreRN* arv, DadosTrecho dado)
  {
  NoRN* z = criar_no(arv, dado);
  if (!z) return false;

  NoRN* y = arv->nil;
  NoRN* x = arv->raiz;

  while (x != arv->nil)
    {
    y = x;
    int res = arv->cmp(z->dado, x->dado);
    if (res < 0)
      {
      x = x->esq;
      }
    else if (res > 0)
      {
      x = x->dir;
      }
    else
      {
      free(z);
      return false;
      }
    }

  z->pai = y;
  if (y == arv->nil)
    {
    arv->raiz = z;
    }
  else if (arv->cmp(z->dado, y->dado) < 0)
    {
    y->esq = z;
    }
  else
    {
    y->dir = z;
    }

  corrigir_insercao(arv, z);
  return true;
  }

static void transplantar(ArvoreRN* arv, NoRN* u, NoRN* v)
  {
  if (u->pai == arv->nil)
    {
    arv->raiz = v;
    }
  else if (u == u->pai->esq)
    {
    u->pai->esq = v;
    }
  else
    {
    u->pai->dir = v;
    }
  v->pai = u->pai;
  }

static NoRN* minimo_subarvore(ArvoreRN* arv, NoRN* x)
  {
  while (x->esq != arv->nil)
    {
    x = x->esq;
    }
  return x;
  }

static void corrigir_remocao(ArvoreRN* arv, NoRN* x)
  {
  while (x != arv->raiz && x->cor == PRETO)
    {
    if (x == x->pai->esq)
      {
      NoRN* w = x->pai->dir;
      if (w->cor == VERMELHO)
        {
        w->cor = PRETO;
        x->pai->cor = VERMELHO;
        rotacao_esquerda(arv, x->pai);
        w = x->pai->dir;
        }
      if (w->esq->cor == PRETO && w->dir->cor == PRETO)
        {
        w->cor = VERMELHO;
        x = x->pai;
        }
      else
        {
        if (w->dir->cor == PRETO)
          {
          w->esq->cor = PRETO;
          w->cor = VERMELHO;
          rotacao_direita(arv, w);
          w = x->pai->dir;
          }
        w->cor = x->pai->cor;
        x->pai->cor = PRETO;
        w->dir->cor = PRETO;
        rotacao_esquerda(arv, x->pai);
        x = arv->raiz;
        }
      }
    else
      {
      NoRN* w = x->pai->esq;
      if (w->cor == VERMELHO)
        {
        w->cor = PRETO;
        x->pai->cor = VERMELHO;
        rotacao_direita(arv, x->pai);
        w = x->pai->esq;
        }
      if (w->dir->cor == PRETO && w->esq->cor == PRETO)
        {
        w->cor = VERMELHO;
        x = x->pai;
        }
      else
        {
        if (w->esq->cor == PRETO)
          {
          w->dir->cor = PRETO;
          w->cor = VERMELHO;
          rotacao_esquerda(arv, w);
          w = x->pai->esq;
          }
        w->cor = x->pai->cor;
        x->pai->cor = PRETO;
        w->esq->cor = PRETO;
        rotacao_direita(arv, x->pai);
        x = arv->raiz;
        }
      }
    }
  x->cor = PRETO;
  }

static NoRN* buscar_no(ArvoreRN* arv, DadosTrecho chave)
  {
  NoRN* atual = arv->raiz;
  while (atual != arv->nil)
    {
    int res = arv->cmp(chave, atual->dado);
    if (res == 0) return atual;
    atual = (res < 0) ? atual->esq : atual->dir;
    }
  return arv->nil;
  }

bool rn_remover(ArvoreRN* arv, DadosTrecho chave)
  {
  NoRN* z = buscar_no(arv, chave);
  if (z == arv->nil) return false;

  NoRN* y = z;
  NoRN* x;
  Cor cor_original_y = y->cor;

  if (z->esq == arv->nil)
    {
    x = z->dir;
    transplantar(arv, z, z->dir);
    }
  else if (z->dir == arv->nil)
    {
    x = z->esq;
    transplantar(arv, z, z->esq);
    }
  else
    {
    y = minimo_subarvore(arv, z->dir);
    cor_original_y = y->cor;
    x = y->dir;
    if (y->pai == z)
      {
      x->pai = y;
      }
    else
      {
      transplantar(arv, y, y->dir);
      y->dir = z->dir;
      y->dir->pai = y;
      }
    transplantar(arv, z, y);
    y->esq = z->esq;
    y->esq->pai = y;
    y->cor = z->cor;
    }

  free(z);
  if (cor_original_y == PRETO)
    {
    corrigir_remocao(arv, x);
    }
  return true;
  }

DadosTrecho* rn_buscar(ArvoreRN* arv, DadosTrecho chave)
  {
  NoRN* no = buscar_no(arv, chave);
  return (no != arv->nil) ? &(no->dado) : NULL;
  }

DadosTrecho* rn_buscar_menor_vaga(ArvoreRN* arv, int tamanho_req)
  {
  NoRN* atual = arv->raiz;
  NoRN* candidato = arv->nil;

  while (atual != arv->nil)
    {
    if (atual->dado.tamanho >= tamanho_req)
      {
      candidato = atual;
      atual = atual->esq;
      }
    else
      {
      atual = atual->dir;
      }
    }

  return (candidato != arv->nil) ? &(candidato->dado) : NULL;
  }

DadosTrecho* rn_antecessor(ArvoreRN* arv, int inicio_atual)
  {
  DadosTrecho chave = { .inicio = inicio_atual };
  NoRN* x = buscar_no(arv, chave);
  if (x == arv->nil) return NULL;

  if (x->esq != arv->nil)
    {
    NoRN* max = x->esq;
    while (max->dir != arv->nil) max = max->dir;
    return &(max->dado);
    }

  NoRN* y = x->pai;
  while (y != arv->nil && x == y->esq)
    {
    x = y;
    y = y->pai;
    }
  return (y != arv->nil) ? &(y->dado) : NULL;
  }

DadosTrecho* rn_sucessor(ArvoreRN* arv, int inicio_atual)
  {
  DadosTrecho chave = { .inicio = inicio_atual };
  NoRN* x = buscar_no(arv, chave);
  if (x == arv->nil) return NULL;

  if (x->dir != arv->nil)
    {
    NoRN* min = minimo_subarvore(arv, x->dir);
    return &(min->dado);
    }

  NoRN* y = x->pai;
  while (y != arv->nil && x == y->dir)
    {
    x = y;
    y = y->pai;
    }
  return (y != arv->nil) ? &(y->dado) : NULL;
  }

static void percurso_via(ArvoreRN* arv, NoRN* no)
  {
  if (no == arv->nil) return;
  percurso_via(arv, no->esq);
  if (no->dado.livre)
    {
    printf("[livre %.2f] ", no->dado.tamanho / 100.0);
    }
  else
    {
    printf("[%d %.2f] ", no->dado.id_veiculo, no->dado.tamanho / 100.0);
    }
  percurso_via(arv, no->dir);
  }

void rn_imprimir_em_ordem_via(ArvoreRN* arv)
  {
  percurso_via(arv, arv->raiz);
  printf("\n");
  }

static void percurso_vagas_rec(ArvoreRN* arv, NoRN* no, int nivel)
  {
  if (no == arv->nil) return;
  percurso_vagas_rec(arv, no->dir, nivel + 1);
  for (int i = 0; i < nivel; i++) printf("    ");
  printf("-> tam: %.2fm | ini: %.2fm [%s]\n",
         no->dado.tamanho / 100.0,
         no->dado.inicio / 100.0,
         no->cor == VERMELHO ? "V" : "P");
  percurso_vagas_rec(arv, no->esq, nivel + 1);
  }

void rn_imprimir_arvore_vagas(ArvoreRN* arv)
  {
  if (arv->raiz == arv->nil)
    {
    printf("  (nenhuma vaga disponivel)\n");
    return;
    }
  percurso_vagas_rec(arv, arv->raiz, 0);
  }
