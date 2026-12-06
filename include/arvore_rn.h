#ifndef ARVORE_RN_H
#define ARVORE_RN_H

#include <stdbool.h>

typedef enum { VERMELHO, PRETO } Cor;

typedef struct
  {
  int inicio;
  int tamanho;
  bool livre;
  int id_veiculo;
  } DadosTrecho;

typedef struct no_rn NoRN;
typedef struct arvore_rn ArvoreRN;

typedef int (*FuncaoComparacao)(DadosTrecho a, DadosTrecho b);

ArvoreRN* rn_criar(FuncaoComparacao cmp);
void rn_destruir(ArvoreRN* arv);

bool rn_inserir(ArvoreRN* arv, DadosTrecho dado);
bool rn_remover(ArvoreRN* arv, DadosTrecho chave);
DadosTrecho* rn_buscar(ArvoreRN* arv, DadosTrecho chave);

DadosTrecho* rn_buscar_menor_vaga(ArvoreRN* arv, int tamanho_req);

DadosTrecho* rn_antecessor(ArvoreRN* arv, int inicio_atual);
DadosTrecho* rn_sucessor(ArvoreRN* arv, int inicio_atual);

void rn_imprimir_em_ordem_via(ArvoreRN* arv);
void rn_imprimir_arvore_vagas(ArvoreRN* arv);

#endif
