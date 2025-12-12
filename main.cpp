#include <iostream>
#include <string>
#include <vector>
#include "Graph.hpp"
#include "Algorithms.hpp"
#include "IO.hpp"

void exibirUso(const char* nomePrograma) {
    std::cout << "Uso: " << nomePrograma << " [opções]" << std::endl;
    std::cout << "\nOpções obrigatórias:" << std::endl;
    std::cout << "  -v <arquivo>    Arquivo CSV com vértices (formato: id,x,y)" << std::endl;
    std::cout << "  -a <arquivo>    Arquivo CSV com arestas (formato: u,v)" << std::endl;
    std::cout << "\nOpções:" << std::endl;
    std::cout << "  -alg <prim|kruskal|ambos>   Algoritmo a executar (padrão: ambos)" << std::endl;
    std::cout << "  -o <arquivo>    Arquivo de saída para resultados CSV" << std::endl;
    std::cout << "  -s <arquivo>    Salvar AGM em arquivo CSV" << std::endl;
    std::cout << "  -h              Exibe esta ajuda" << std::endl;
}

int main(int argc, char* argv[]) {
    std::string arquivoVertices = "";
    std::string arquivoArestas = "";
    std::string algoritmo = "ambos";
    std::string arquivoSaida = "";
    std::string arquivoAGM = "";

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            exibirUso(argv[0]);
            return 0;
        } else if (arg == "-v" && i + 1 < argc) {
            arquivoVertices = argv[++i];
        } else if (arg == "-a" && i + 1 < argc) {
            arquivoArestas = argv[++i];
        } else if (arg == "-alg" && i + 1 < argc) {
            algoritmo = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            arquivoSaida = argv[++i];
        } else if (arg == "-s" && i + 1 < argc) {
            arquivoAGM = argv[++i];
        }
    }

    if (arquivoVertices.empty() || arquivoArestas.empty()) {
        std::cerr << "Erro: arquivos de vértices e arestas são obrigatórios!" << std::endl;
        exibirUso(argv[0]);
        return 1;
    }

    std::cout << "Carregando grafo..." << std::endl;
    Grafo* grafo = LeitorCSV::carregarGrafo(arquivoVertices, arquivoArestas);

    if (grafo == nullptr) {
        std::cerr << "Erro ao carregar o grafo!" << std::endl;
        return 1;
    }

    std::cout << "Grafo carregado com sucesso!" << std::endl;
    std::cout << "Vértices: " << grafo->getNumVertices() << std::endl;
    std::cout << "Arestas: " << grafo->getArestas().size() << std::endl;
    std::cout << "Conexo: " << (grafo->ehConexo() ? "Sim" : "Não") << std::endl;

    std::string instancia = arquivoVertices;
    size_t pos = instancia.find_last_of("/\\");
    if (pos != std::string::npos) {
        instancia = instancia.substr(pos + 1);
    }

    if (algoritmo == "prim" || algoritmo == "ambos") {
        std::cout << "\nExecutando Prim..." << std::endl;
        ResultadoAGM resultadoPrim = Prim::executar(*grafo);
        GerenciadorResultados::imprimirResultado("PRIM", resultadoPrim);
        if (!arquivoSaida.empty()) {
            GerenciadorResultados::salvarCSV(arquivoSaida, "prim", resultadoPrim, instancia);
        }
        if (!arquivoAGM.empty() && algoritmo == "prim") {
            GerenciadorResultados::salvarAGM(arquivoAGM, resultadoPrim);
        }
    }

    if (algoritmo == "kruskal" || algoritmo == "ambos") {
        std::cout << "\nExecutando Kruskal..." << std::endl;
        ResultadoAGM resultadoKruskal = Kruskal::executar(*grafo);
        GerenciadorResultados::imprimirResultado("KRUSKAL", resultadoKruskal);
        if (!arquivoSaida.empty()) {
            GerenciadorResultados::salvarCSV(arquivoSaida, "kruskal", resultadoKruskal, instancia);
        }
        if (!arquivoAGM.empty() && algoritmo == "kruskal") {
            GerenciadorResultados::salvarAGM(arquivoAGM, resultadoKruskal);
        }
    }

    delete grafo;
    std::cout << "\nProcessamento concluído!" << std::endl;
    return 0;
}
