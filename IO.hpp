#ifndef IO_HPP
#define IO_HPP

#include "Graph.hpp"
#include "Algorithms.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>

class LeitorCSV {
public:
    static Grafo* carregarGrafo(const std::string& arquivoVertices, const std::string& arquivoArestas) {
        int numVertices = contarVertices(arquivoVertices);
        if (numVertices <= 0) return nullptr;

        Grafo* grafo = new Grafo(numVertices);
        if (!lerVertices(arquivoVertices, *grafo)) {
            delete grafo;
            return nullptr;
        }
        if (!lerArestas(arquivoArestas, *grafo)) {
            delete grafo;
            return nullptr;
        }
        return grafo;
    }

private:
    static bool lerVertices(const std::string& nomeArquivo, Grafo& grafo) {
        std::ifstream arquivo(nomeArquivo);
        if (!arquivo.is_open()) return false;

        std::string linha;
        if (std::getline(arquivo, linha)) {
            if (linha.find_first_not_of("0123456789,.-") == std::string::npos) {
                processarLinhaVertice(linha, grafo);
            }
        }
        while (std::getline(arquivo, linha)) {
            if (!linha.empty()) processarLinhaVertice(linha, grafo);
        }
        return true;
    }

    static bool lerArestas(const std::string& nomeArquivo, Grafo& grafo) {
        std::ifstream arquivo(nomeArquivo);
        if (!arquivo.is_open()) return false;

        std::string linha;
        if (std::getline(arquivo, linha)) {
            if (linha.find_first_not_of("0123456789,") == std::string::npos) {
                processarLinhaAresta(linha, grafo);
            }
        }
        while (std::getline(arquivo, linha)) {
            if (!linha.empty()) processarLinhaAresta(linha, grafo);
        }
        return true;
    }

    static void processarLinhaVertice(const std::string& linha, Grafo& grafo) {
        std::stringstream ss(linha);
        std::string campo;
        std::vector<std::string> campos;
        while (std::getline(ss, campo, ',')) campos.push_back(campo);

        if (campos.size() >= 3) {
            grafo.adicionarVertice(std::stoi(campos[0]), std::stod(campos[1]), std::stod(campos[2]));
        }
    }

    static void processarLinhaAresta(const std::string& linha, Grafo& grafo) {
        std::stringstream ss(linha);
        std::string campo;
        std::vector<std::string> campos;
        while (std::getline(ss, campo, ',')) campos.push_back(campo);

        if (campos.size() >= 2) {
            grafo.adicionarAresta(std::stoi(campos[0]), std::stoi(campos[1]));
        }
    }

    static int contarVertices(const std::string& nomeArquivo) {
        std::ifstream arquivo(nomeArquivo);
        if (!arquivo.is_open()) return -1;
        int count = 0;
        std::string linha;
        if (std::getline(arquivo, linha)) {
            if (linha.find_first_not_of("0123456789,.-") == std::string::npos) count++;
        }
        while (std::getline(arquivo, linha)) {
            if (!linha.empty()) count++;
        }
        return count;
    }
};

class GerenciadorResultados {
public:
    static void imprimirResultado(const std::string& algoritmo, const ResultadoAGM& resultado) {
        std::cout << "\n========================================" << std::endl;
        std::cout << "Algoritmo: " << algoritmo << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Grafo Conexo: " << (resultado.grafoConexo ? "Sim" : "Não") << std::endl;
        std::cout << "Número de arestas na AGM: " << resultado.arestas.size() << std::endl;
        std::cout << "Peso total da AGM: " << std::fixed << std::setprecision(2) << resultado.pesoTotal << std::endl;
        std::cout << "Tempo de execução: " << resultado.tempoExecucao << " µs" << std::endl;
        std::cout << "Uso estimado de memória: " << resultado.usoMemoria << " bytes" << std::endl;
        std::cout << "========================================\n" << std::endl;
    }

    static void salvarCSV(const std::string& nomeArquivo, const std::string& algoritmo, 
                         const ResultadoAGM& resultado, const std::string& instancia) {
        std::ofstream arquivo;
        bool arquivoExiste = std::ifstream(nomeArquivo).good();
        arquivo.open(nomeArquivo, std::ios::app);

        if (!arquivoExiste) {
            arquivo << "instancia,algoritmo,peso_total,tempo_us,memoria_bytes,num_arestas,conexo\n";
        }

        arquivo << instancia << ","
                << algoritmo << ","
                << std::fixed << std::setprecision(2) << resultado.pesoTotal << ","
                << resultado.tempoExecucao << ","
                << resultado.usoMemoria << ","
                << resultado.arestas.size() << ","
                << (resultado.grafoConexo ? "sim" : "nao") << "\n";
    }

    static void salvarAGM(const std::string& nomeArquivo, const ResultadoAGM& resultado) {
        std::ofstream arquivo(nomeArquivo);
        if (!arquivo.is_open()) return;

        arquivo << "vertice_u,vertice_v,peso\n";
        for (const auto& aresta : resultado.arestas) {
            arquivo << aresta.u << "," << aresta.v << "," 
                    << std::fixed << std::setprecision(6) << aresta.peso << "\n";
        }
    }
};

#endif // IO_HPP
