#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <cmath>
#include <algorithm>

struct Vertice {
    int id;
    double x, y;

    Vertice() : id(-1), x(0), y(0) {}
    Vertice(int id, double x, double y) : id(id), x(x), y(y) {}
};

struct Aresta {
    int u, v;
    double peso;

    Aresta() : u(-1), v(-1), peso(0) {}
    Aresta(int u, int v, double peso) : u(u), v(v), peso(peso) {}

    bool operator<(const Aresta& outra) const {
        return peso < outra.peso;
    }
};

class Grafo {
private:
    int numVertices;
    std::vector<Vertice> vertices;
    std::vector<std::vector<std::pair<int, double>>> listaAdj;
    std::vector<Aresta> arestas;

    double calcularDistancia(const Vertice& v1, const Vertice& v2) {
        double dx = v1.x - v2.x;
        double dy = v1.y - v2.y;
        return std::sqrt(dx * dx + dy * dy);
    }

public:
    Grafo(int n) : numVertices(n) {
        vertices.resize(n);
        listaAdj.resize(n);
    }

    void adicionarVertice(int id, double x, double y) {
        if (id >= 0 && id < numVertices) {
            vertices[id] = Vertice(id, x, y);
        }
    }

    void adicionarAresta(int u, int v) {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            double peso = calcularDistancia(vertices[u], vertices[v]);
            listaAdj[u].push_back({v, peso});
            listaAdj[v].push_back({u, peso});
            arestas.push_back(Aresta(u, v, peso));
        }
    }

    int getNumVertices() const { return numVertices; }
    const std::vector<Vertice>& getVertices() const { return vertices; }
    const std::vector<std::vector<std::pair<int, double>>>& getListaAdj() const { return listaAdj; }
    const std::vector<Aresta>& getArestas() const { return arestas; }

    bool ehConexo() const {
        std::vector<bool> visitado(numVertices, false);
        dfs(0, visitado);
        for (bool v : visitado) {
            if (!v) return false;
        }
        return true;
    }

private:
    void dfs(int v, std::vector<bool>& visitado) const {
        visitado[v] = true;
        for (const auto& [vizinho, peso] : listaAdj[v]) {
            if (!visitado[vizinho]) {
                dfs(vizinho, visitado);
            }
        }
    }
};

#endif // GRAPH_HPP
