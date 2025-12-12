# Avaliação Computacional de Prim vs Kruskal

Este projeto implementa e compara os algoritmos de Prim e Kruskal para o problema da Árvore Geradora Mínima (AGM) em grafos Euclidianos.

## Requisitos

*   Compilador C++ compatível com C++17 (ex: g++)
*   Python 3 (opcional, para geração de gráficos)
*   Bibliotecas Python: utilize o arquivo `requirements.txt` para instalar as dependências necessárias. `pip install -r requirements.txt`

## Compilação

Para compilar o projeto, utilize o `make` na raiz do diretório:

```bash
make
```

Isso gerará o executável `agm`.

Para limpar os arquivos compilados e resultados anteriores:

```bash
make clean
```

## Execução

O programa aceita diversos argumentos via linha de comando.

### Sintaxe

```bash
./agm -v <arquivo_vertices> -a <arquivo_arestas> [opções]
```

### Argumentos Obrigatórios

*   `-v <arquivo>`: Caminho para o arquivo CSV contendo os vértices (formato: id, x, y).
*   `-a <arquivo>`: Caminho para o arquivo CSV contendo as arestas (formato: u, v).

### Opções Adicionais

*   `-alg <prim|kruskal|ambos>`: Define qual algoritmo executar. O padrão é `ambos`.
*   `-o <arquivo>`: Define um arquivo de saída (CSV) para anexar os resultados da execução (tempo, memória, etc.).
*   `-s <arquivo>`: Salva a lista de arestas da AGM gerada em um arquivo CSV.
*   `-h`: Exibe a ajuda.

## Exemplos de Uso

1.  **Executar ambos os algoritmos para o Grafo 1:**

    ```bash
    ./agm -v Grafo1/Nodes1.csv -a Grafo1/Edges1.csv
    ```

2.  **Executar apenas o Kruskal e salvar estatísticas:**

    ```bash
    ./agm -v Grafo2/Nodes2.csv -a Grafo2/Edges2.csv -alg kruskal -o resultados.csv
    ```

3.  **Executar Prim e salvar a árvore gerada:**

    ```bash
    ./agm -v Grafo1/Nodes1.csv -a Grafo1/Edges1.csv -alg prim -s agm_prim.csv
    ```

## Automação com Makefile

O `Makefile` inclui atalhos para gerar gráficos:

*   `make plot`: Executa o script Python para gerar os gráficos comparativos (requer `resultados.csv`).
