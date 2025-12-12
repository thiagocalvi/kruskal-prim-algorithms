#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "Graph.hpp"
#include <vector>
#include <algorithm>
#include <queue>
#include <chrono>

struct ResultadoAGM {
    std::vector<Aresta> arestas;
    double pesoTotal;
    long long tempoExecucao;
    size_t usoMemoria;
    bool grafoConexo;

    ResultadoAGM() : pesoTotal(0), tempoExecucao(0), usoMemoria(0), grafoConexo(true) {}
};

class UnionFind {
private:
    std::vector<int> pai;
    std::vector<int> rank;
    int numConjuntos;

public:
    UnionFind(int n) : numConjuntos(n) {
        pai.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) pai[i] = i;
    }

    int encontrar(int x) {
        if (pai[x] != x) pai[x] = encontrar(pai[x]);
        return pai[x];
    }

    bool unir(int x, int y) {
        int raizX = encontrar(x);
        int raizY = encontrar(y);
        if (raizX == raizY) return false;

        if (rank[raizX] < rank[raizY]) pai[raizX] = raizY;
        else if (rank[raizX] > rank[raizY]) pai[raizY] = raizX;
        else {
            pai[raizY] = raizX;
            rank[raizX]++;
        }
        numConjuntos--;
        return true;
    }
};

class Kruskal {
public:
    static ResultadoAGM executar(const Grafo& grafo) {
        auto inicio = std::chrono::high_resolution_clock::now();
        ResultadoAGM resultado;
        int n = grafo.getNumVertices();
        resultado.grafoConexo = grafo.ehConexo();

        std::vector<Aresta> arestas = grafo.getArestas();
        std::sort(arestas.begin(), arestas.end());

        UnionFind uf(n);
        for (const auto& aresta : arestas) {
            if (uf.unir(aresta.u, aresta.v)) {
                resultado.arestas.push_back(aresta);
                resultado.pesoTotal += aresta.peso;
                if (resultado.arestas.size() == (size_t)n - 1) break;
            }
        }

        auto fim = std::chrono::high_resolution_clock::now();
        resultado.tempoExecucao = std::chrono::duration_cast<std::chrono::microseconds>(fim - inicio).count();
        resultado.usoMemoria = sizeof(UnionFind) + n * 2 * sizeof(int) + arestas.size() * sizeof(Aresta);
        return resultado;
    }
};

class Prim {
public:
    static ResultadoAGM executar(const Grafo& grafo) {
        auto inicio = std::chrono::high_resolution_clock::now();
        ResultadoAGM resultado;
        int n = grafo.getNumVertices();
        resultado.grafoConexo = grafo.ehConexo();
        const auto& listaAdj = grafo.getListaAdj();

        std::vector<bool> incluido(n, false);
        std::vector<double> chave(n, INFINITY);
        std::vector<int> pai(n, -1);
        std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;

        int verticeInicial = 0;
        chave[verticeInicial] = 0;
        pq.push({0, verticeInicial});

        while (!pq.empty()) {
            int u = pq.top().second;
            double pesoAtual = pq.top().first;
            pq.pop();

            if (incluido[u]) continue;
            incluido[u] = true;

            if (pai[u] != -1) {
                resultado.arestas.push_back(Aresta(pai[u], u, pesoAtual));
                resultado.pesoTotal += pesoAtual;
            }

            for (const auto& [v, peso] : listaAdj[u]) {
                if (!incluido[v] && peso < chave[v]) {
                    chave[v] = peso;
                    pai[v] = u;
                    pq.push({peso, v});
                }
            }
        }

        if (!resultado.grafoConexo) {
             for (int i = 0; i < n; i++) {
                if (!incluido[i]) {
                    processarComponente(grafo, i, incluido, resultado);
                }
            }
        }

        auto fim = std::chrono::high_resolution_clock::now();
        resultado.tempoExecucao = std::chrono::duration_cast<std::chrono::microseconds>(fim - inicio).count();
        resultado.usoMemoria = n * (sizeof(bool) + sizeof(double) + sizeof(int)) + sizeof(pq) + pq.size() * sizeof(std::pair<double, int>);
        return resultado;
    }

private:
    static void processarComponente(const Grafo& grafo, int inicio, std::vector<bool>& incluido, ResultadoAGM& resultado) {
        int n = grafo.getNumVertices();
        const auto& listaAdj = grafo.getListaAdj();
        std::vector<double> chave(n, INFINITY);
        std::vector<int> pai(n, -1);
        std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;

        chave[inicio] = 0;
        pq.push({0, inicio});

        while (!pq.empty()) {
            int u = pq.top().second;
            double pesoAtual = pq.top().first;
            pq.pop();

            if (incluido[u]) continue;
            incluido[u] = true;

            if (pai[u] != -1) {
                resultado.arestas.push_back(Aresta(pai[u], u, pesoAtual));
                resultado.pesoTotal += pesoAtual;
            }

            for (const auto& [v, peso] : listaAdj[u]) {
                if (!incluido[v] && peso < chave[v]) {
                    chave[v] = peso;
                    pai[v] = u;
                    pq.push({peso, v});
                }
            }
        }
    }
};

#endif // ALGORITHMS_HPP
