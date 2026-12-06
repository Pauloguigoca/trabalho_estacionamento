#include "estacionamento.h"
#include "arvore_rn.h"
#include "tabela_hash.h"
#include "fila.h"
#include <stdio.h>
#include <stdlib.h>

struct estacionamento
  {
  int comprimento_total;
  int espaco_ocupado;
  ArvoreRN* arv_posicoes;
  ArvoreRN* arv_vagas;
  TabelaHash* tabela;
  Fila* fila_espera;
  };

static int cmp_por_posicao(DadosTrecho a, DadosTrecho b)
  {
  if (a.inicio < b.inicio) return -1;
  if (a.inicio > b.inicio) return 1;
  return 0;
  }

static int cmp_por_vaga(DadosTrecho a, DadosTrecho b)
  {
  if (a.tamanho < b.tamanho) return -1;
  if (a.tamanho > b.tamanho) return 1;
  if (a.inicio < b.inicio) return -1;
  if (a.inicio > b.inicio) return 1;
  return 0;
  }

Estacionamento* est_criar(int comprimento_cm)
  {
  Estacionamento* est = malloc(sizeof(Estacionamento));
  if (!est) return NULL;

  est->comprimento_total = comprimento_cm;
  est->espaco_ocupado = 0;
  est->arv_posicoes = rn_criar(cmp_por_posicao);
  est->arv_vagas = rn_criar(cmp_por_vaga);
  est->tabela = hash_criar(7);
  est->fila_espera = fila_criar();

  DadosTrecho inicial =
    {
    .inicio = 0,
    .tamanho = comprimento_cm,
    .livre = true,
    .id_veiculo = -1
    };
  rn_inserir(est->arv_posicoes, inicial);
  rn_inserir(est->arv_vagas, inicial);

  return est;
  }

void est_destruir(Estacionamento* est)
  {
  if (!est) return;
  rn_destruir(est->arv_posicoes);
  rn_destruir(est->arv_vagas);
  hash_destruir(est->tabela);
  fila_destruir(est->fila_espera);
  free(est);
  }

static void alocar_na_vaga(Estacionamento* est, Veiculo* v, DadosTrecho vaga_escolhida)
  {
  rn_remover(est->arv_vagas, vaga_escolhida);
  rn_remover(est->arv_posicoes, vaga_escolhida);

  DadosTrecho ocupado =
    {
    .inicio = vaga_escolhida.inicio,
    .tamanho = v->tamanho,
    .livre = false,
    .id_veiculo = v->id
    };
  rn_inserir(est->arv_posicoes, ocupado);

  int sobra = vaga_escolhida.tamanho - v->tamanho;
  if (sobra > 0)
    {
    DadosTrecho livre_restante =
      {
      .inicio = vaga_escolhida.inicio + v->tamanho,
      .tamanho = sobra,
      .livre = true,
      .id_veiculo = -1
      };
    rn_inserir(est->arv_posicoes, livre_restante);
    rn_inserir(est->arv_vagas, livre_restante);
    }

  v->inicio = vaga_escolhida.inicio;
  v->estado = 'E';
  est->espaco_ocupado += v->tamanho;
  }

void est_solicitar_entrada(Estacionamento* est, int id, int tamanho_cm)
  {
  if (tamanho_cm <= 0 || tamanho_cm > est->comprimento_total)
    {
    printf("Erro: tamanho invalido ou excede o comprimento da via (%.2f m).\n",
           est->comprimento_total / 100.0);
    return;
    }

  if (hash_buscar(est->tabela, id) != NULL)
    {
    printf("Erro: ja existe um veiculo com identificacao %d no sistema.\n", id);
    return;
    }

  DadosTrecho* vaga = rn_buscar_menor_vaga(est->arv_vagas, tamanho_cm);

  if (vaga != NULL)
    {
    DadosTrecho copia_vaga = *vaga;
    Veiculo novo = { .id = id, .tamanho = tamanho_cm, .inicio = -1, .estado = 'E' };
    hash_inserir(est->tabela, novo);
    Veiculo* ref_hash = hash_buscar(est->tabela, id);

    alocar_na_vaga(est, ref_hash, copia_vaga);
    printf("Sucesso: veiculo %d estacionado na posicao %.2f m.\n",
           id, ref_hash->inicio / 100.0);
    }
  else
    {
    Veiculo aguardando = { .id = id, .tamanho = tamanho_cm, .inicio = -1, .estado = 'A' };
    hash_inserir(est->tabela, aguardando);
    fila_enfileirar(est->fila_espera, id);
    printf("Aviso: nao ha vaga disponivel. Veiculo %d entrou na fila de espera.\n", id);
    }
  }

static void verificar_fila_espera(Estacionamento* est)
  {
  while (!fila_vazia(est->fila_espera))
    {
    int id_primeiro = fila_frente(est->fila_espera);
    Veiculo* v = hash_buscar(est->tabela, id_primeiro);
    if (!v)
      {
      fila_desenfileirar(est->fila_espera);
      continue;
      }

    DadosTrecho* vaga = rn_buscar_menor_vaga(est->arv_vagas, v->tamanho);
    if (vaga == NULL)
      {
      break;
      }

    char resp;
    printf("\nHa vaga disponivel (%.2f m) para o veiculo %d (%.2f m) que aguarda na fila.\n",
           vaga->tamanho / 100.0, v->id, v->tamanho / 100.0);
    printf("Deseja estacionar este veiculo agora? (s/n): ");
    if (scanf(" %c", &resp) != 1) break;

    if (resp == 's' || resp == 'S')
      {
      fila_desenfileirar(est->fila_espera);
      DadosTrecho copia_vaga = *vaga;
      alocar_na_vaga(est, v, copia_vaga);
      printf("Veiculo %d saiu da fila e estacionou em %.2f m.\n",
             v->id, v->inicio / 100.0);
      }
    else
      {
      printf("Veiculo %d permanecera aguardando na fila.\n", v->id);
      break;
      }
    }
  }

void est_solicitar_saida(Estacionamento* est, int id)
  {
  Veiculo* v = hash_buscar(est->tabela, id);
  if (!v || v->estado != 'E')
    {
    printf("Erro: veiculo %d nao esta estacionado na via.\n", id);
    return;
    }

  int pos_inicio = v->inicio;
  int tam_liberado = v->tamanho;

  DadosTrecho chave_pos = { .inicio = pos_inicio };
  DadosTrecho* trecho_atual = rn_buscar(est->arv_posicoes, chave_pos);
  if (!trecho_atual) return;

  DadosTrecho* ant = rn_antecessor(est->arv_posicoes, pos_inicio);
  DadosTrecho* suc = rn_sucessor(est->arv_posicoes, pos_inicio);

  bool mescla_esq = (ant != NULL && ant->livre);
  bool mescla_dir = (suc != NULL && suc->livre);

  DadosTrecho copia_ant, copia_suc;
  if (mescla_esq) copia_ant = *ant;
  if (mescla_dir) copia_suc = *suc;

  rn_remover(est->arv_posicoes, *trecho_atual);
  hash_remover(est->tabela, id);
  est->espaco_ocupado -= tam_liberado;

  int novo_inicio = pos_inicio;
  int novo_tamanho = tam_liberado;

  if (mescla_esq)
    {
    rn_remover(est->arv_posicoes, copia_ant);
    rn_remover(est->arv_vagas, copia_ant);
    novo_inicio = copia_ant.inicio;
    novo_tamanho += copia_ant.tamanho;
    }

  if (mescla_dir)
    {
    rn_remover(est->arv_posicoes, copia_suc);
    rn_remover(est->arv_vagas, copia_suc);
    novo_tamanho += copia_suc.tamanho;
    }

  DadosTrecho vaga_final =
    {
    .inicio = novo_inicio,
    .tamanho = novo_tamanho,
    .livre = true,
    .id_veiculo = -1
    };

  rn_inserir(est->arv_posicoes, vaga_final);
  rn_inserir(est->arv_vagas, vaga_final);

  printf("Saida do veiculo %d registrada (vaga livre: %.2f m a %.2f m).\n",
         id, novo_inicio / 100.0, (novo_inicio + novo_tamanho) / 100.0);

  verificar_fila_espera(est);
  }

void est_exibir_painel(Estacionamento* est)
  {
  double pct = (est->comprimento_total > 0)
               ? ((double)est->espaco_ocupado / est->comprimento_total) * 100.0
               : 0.0;

  printf("\n============================================================\n");
  printf("Via: %.2f m | Ocupacao: %.2f m (%.2f%%)\n",
         est->comprimento_total / 100.0,
         est->espaco_ocupado / 100.0,
         pct);
  rn_imprimir_em_ordem_via(est->arv_posicoes);
  printf("------------------------------------------------------------\n");
  printf("Arvore de Vagas Disponiveis (Rubro-Negra):\n");
  rn_imprimir_arvore_vagas(est->arv_vagas);
  printf("------------------------------------------------------------\n");
  hash_imprimir(est->tabela);
  printf("------------------------------------------------------------\n");
  fila_imprimir(est->fila_espera);
  printf("============================================================\n");
  }
