#ifndef TABELA_HASH_H
#define TABELA_HASH_H

#include <stdbool.h>

typedef struct
  {
  int id;
  int tamanho;
  int inicio;
  char estado;
  } Veiculo;

typedef struct tabela_hash TabelaHash;

TabelaHash* hash_criar(int tamanho_inicial);
void hash_destruir(TabelaHash* th);

bool hash_inserir(TabelaHash* th, Veiculo v);
Veiculo* hash_buscar(TabelaHash* th, int id);
bool hash_remover(TabelaHash* th, int id);

void hash_imprimir(TabelaHash* th);
double hash_fator_carga(TabelaHash* th);

#endif
