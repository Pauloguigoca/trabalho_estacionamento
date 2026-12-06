#include "tabela_hash.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct no_hash
  {
  Veiculo dado;
  struct no_hash* prox;
  } NoHash;

struct tabela_hash
  {
  NoHash** baldes;
  int tamanho;
  int qtd_elementos;
  };

static bool eh_primo(int n)
  {
  if (n <= 1) return false;
  if (n <= 3) return true;
  if (n % 2 == 0 || n % 3 == 0) return false;
  for (int i = 5; i * i <= n; i += 6)
    {
    if (n % i == 0 || n % (i + 2) == 0) return false;
    }
  return true;
  }

static int proximo_primo(int n)
  {
  while (!eh_primo(n))
    {
    n++;
    }
  return n;
  }

static int funcao_hash(int id, int m)
  {
  return id % m;
  }

TabelaHash* hash_criar(int tamanho_inicial)
  {
  int m = proximo_primo(tamanho_inicial);
  TabelaHash* th = malloc(sizeof(TabelaHash));
  if (!th) return NULL;

  th->baldes = calloc((size_t)m, sizeof(NoHash*));
  if (!th->baldes)
    {
    free(th);
    return NULL;
    }
  th->tamanho = m;
  th->qtd_elementos = 0;
  return th;
  }

void hash_destruir(TabelaHash* th)
  {
  if (!th) return;
  for (int i = 0; i < th->tamanho; i++)
    {
    NoHash* atual = th->baldes[i];
    while (atual)
      {
      NoHash* temp = atual;
      atual = atual->prox;
      free(temp);
      }
    }
  free(th->baldes);
  free(th);
  }

static void redimensionar(TabelaHash* th)
  {
  int novo_tam = proximo_primo(th->tamanho * 2 + 1);
  NoHash** novos_baldes = calloc((size_t)novo_tam, sizeof(NoHash*));
  if (!novos_baldes) return;

  for (int i = 0; i < th->tamanho; i++)
    {
    NoHash* atual = th->baldes[i];
    while (atual)
      {
      NoHash* prox = atual->prox;
      int idx = funcao_hash(atual->dado.id, novo_tam);
      atual->prox = novos_baldes[idx];
      novos_baldes[idx] = atual;
      atual = prox;
      }
    }

  free(th->baldes);
  th->baldes = novos_baldes;
  th->tamanho = novo_tam;
  }

double hash_fator_carga(TabelaHash* th)
  {
  if (!th || th->tamanho == 0) return 0.0;
  return (double)th->qtd_elementos / (double)th->tamanho;
  }

bool hash_inserir(TabelaHash* th, Veiculo v)
  {
  if (hash_buscar(th, v.id) != NULL)
    {
    return false;
    }

  if ((double)(th->qtd_elementos + 1) / (double)th->tamanho > 0.75)
    {
    redimensionar(th);
    }

  int idx = funcao_hash(v.id, th->tamanho);
  NoHash* novo = malloc(sizeof(NoHash));
  if (!novo) return false;

  novo->dado = v;
  novo->prox = th->baldes[idx];
  th->baldes[idx] = novo;
  th->qtd_elementos++;
  return true;
  }

Veiculo* hash_buscar(TabelaHash* th, int id)
  {
  int idx = funcao_hash(id, th->tamanho);
  NoHash* atual = th->baldes[idx];
  while (atual)
    {
    if (atual->dado.id == id)
      {
      return &(atual->dado);
      }
    atual = atual->prox;
    }
  return NULL;
  }

bool hash_remover(TabelaHash* th, int id)
  {
  int idx = funcao_hash(id, th->tamanho);
  NoHash* atual = th->baldes[idx];
  NoHash* ant = NULL;

  while (atual)
    {
    if (atual->dado.id == id)
      {
      if (ant)
        {
        ant->prox = atual->prox;
        }
      else
        {
        th->baldes[idx] = atual->prox;
        }
      free(atual);
      th->qtd_elementos--;
      return true;
      }
    ant = atual;
    atual = atual->prox;
    }
  return false;
  }

void hash_imprimir(TabelaHash* th)
  {
  printf("Tabela Hash (m = %d, fator de carga = %.2f):\n",
         th->tamanho, hash_fator_carga(th));
  for (int i = 0; i < th->tamanho; i++)
    {
    printf("  [%d]: ", i);
    NoHash* atual = th->baldes[i];
    if (!atual)
      {
      printf("NULL");
      }
    while (atual)
      {
      if (atual->dado.estado == 'E')
        {
        printf("[id:%d | %.2fm | ini:%.2f | E] -> ",
               atual->dado.id,
               atual->dado.tamanho / 100.0,
               atual->dado.inicio / 100.0);
        }
      else
        {
        printf("[id:%d | %.2fm | -- | A] -> ",
               atual->dado.id,
               atual->dado.tamanho / 100.0);
        }
      atual = atual->prox;
      }
    if (th->baldes[i]) printf("NULL");
    printf("\n");
    }
  }
