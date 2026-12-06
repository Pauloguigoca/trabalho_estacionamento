#include "estacionamento.h"
#include <stdio.h>

static int metros_para_cm(double metros)
  {
  return (int)(metros * 100.0 + 0.5);
  }

int main(void)
  {
  double m_via;
  printf("Informe o comprimento total da via (em metros): ");
  if (scanf("%lf", &m_via) != 1 || m_via <= 0.0)
    {
    printf("Comprimento invalido.\n");
    return 1;
    }

  Estacionamento* est = est_criar(metros_para_cm(m_via));
  if (!est)
    {
    printf("Erro ao alocar memoria para o sistema.\n");
    return 1;
    }

  int opcao = -1;
  while (opcao != 0)
    {
    est_exibir_painel(est);
    printf("\nOperacoes:\n");
    printf("  1 - Estacionar veiculo\n");
    printf("  2 - Saida de veiculo\n");
    printf("  0 - Encerrar programa\n");
    printf("Escolha: ");

    if (scanf("%d", &opcao) != 1)
      {
      while (getchar() != '\n');
      opcao = -1;
      continue;
      }

    if (opcao == 1)
      {
      int id;
      double tam;
      printf("Identificacao do veiculo (natural): ");
      scanf("%d", &id);
      printf("Tamanho do veiculo (em metros): ");
      scanf("%lf", &tam);

      if (id < 0)
        {
        printf("Erro: a identificacao deve ser um numero natural.\n");
        }
      else
        {
        est_solicitar_entrada(est, id, metros_para_cm(tam));
        }
      }
    else if (opcao == 2)
      {
      int id;
      printf("Identificacao do veiculo para saida: ");
      scanf("%d", &id);
      est_solicitar_saida(est, id);
      }
    else if (opcao != 0)
      {
      printf("Opcao invalida.\n");
      }
    }

  est_destruir(est);
  printf("Programa encerrado e memoria liberada.\n");
  return 0;
  }
