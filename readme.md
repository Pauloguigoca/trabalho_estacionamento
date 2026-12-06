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
make
```

Caso prefira compilar manualmente sem o `make`:

```bash
gcc -Wall -Wextra -pedantic -std=c11 -Iinclude src/arvore_rn.c src/tabela_hash.c src/fila.c src/estacionamento.c apps/main.c -o estacionamento
```

Se o `make` apresentar aviso de data de modificação no futuro após extrair o arquivo compactado, execute antes de compilar:

```bash
find . -exec touch {} +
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
