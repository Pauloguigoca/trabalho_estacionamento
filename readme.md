# Estacionamento em uma Via

Projeto desenvolvido em linguagem C para a disciplina de Estrutura de Dados, focado no gerenciamento linear de veículos ao longo de uma via de comprimento $M$ metros (armazenado internamente em centímetros inteiros).

O sistema coordena quatro estruturas principais para atender solicitações de entrada, saída, mescla de vagas livres adjacentes e fila de espera:

* **Árvore Rubro-Negra de posições:** armazena todos os trechos da via (livres e ocupados) ordenados pela posição inicial, permitindo percurso em ordem para montar o mapa da via e localizar trechos vizinhos (antecessor e sucessor) na saída de veículos.
* **Árvore Rubro-Negra de vagas:** armazena apenas as vagas livres ordenadas pelo tamanho e, em caso de empate, pela posição inicial, possibilitando buscar a menor vaga compatível com o veículo sem percorrer a árvore inteira.
* **Tabela Hash:** indexa os veículos (estacionados ou na fila) pela identificação única usando encadeamento separado e função de dispersão $h(k) = k \bmod m$ com tamanho primo, incluindo redimensionamento quando o fator de carga ultrapassa $0,75$.
* **Fila de espera:** mantém os veículos que não encontram vaga no momento da solicitação e verifica oportunidade de estacionar sempre que espaço é liberado.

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