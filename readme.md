# Estacionamento em uma Via

Projeto desenvolvido em linguagem C para a disciplina de Estrutura de Dados II, focado no gerenciamento linear de veículos ao longo de uma via de comprimento em metros.

## Estrutura das pastas

* `include/`: contém os arquivos de cabeçalho (`.h`) dos Tipos Abstratos de Dados (`arvore_rn.h`, `tabela_hash.h`, `fila.h` e `estacionamento.h`), definindo as interfaces e structs públicas do projeto.
* `src/`: contém as implementações (`.c`) de cada estrutura de dados e da lógica central do estacionamento (`arvore_rn.c`, `tabela_hash.c`, `fila.c` e `estacionamento.c`).
* `apps/`: contém o ponto de entrada da aplicação (`main.c`), responsável pela leitura inicial da via, menu interativo e conversão de medidas para centímetros.
* `Makefile`: automatiza a compilação do projeto com `gcc` usando as flags `-Wall -Wextra -pedantic -std=c11` e a limpeza do binário gerado.

## Pré-requisitos

* Compilador `gcc` (com suporte a C11)
* Utilitário `make`

Apenas bibliotecas padrão do C são utilizadas (`stdio.h`, `stdlib.h`, `stdbool.h`).

## Como compilar

Na pasta raiz do projeto, execute:

```bash
make all
```

## Como executar e limpar

Para rodar o programa:

```bash
./estacionamento
```

Para remover o executável compilado:

```bash
make clean
```
