import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import os

def plot_metrics():
    if not os.path.exists('resultados.csv'):
        print("Arquivo resultados.csv não encontrado.")
        return

    df = pd.read_csv('resultados.csv')
    
    # Ordenar por tamanho do grafo (número de arestas) para visualizar crescimento
    df = df.sort_values(by='num_arestas')

    # Configuração do estilo
    sns.set_theme(style="whitegrid")
    
    # Gráfico de Tempo de Execução (Line Chart)
    plt.figure(figsize=(10, 6))
    sns.lineplot(data=df, x='instancia', y='tempo_us', hue='algoritmo', marker='o')
    plt.title('Tempo de Execução vs Tamanho do Grafo')
    plt.ylabel('Tempo (µs)')
    plt.xlabel('Instância (Ordenada por Tamanho)')
    plt.xticks(rotation=45)
    plt.tight_layout()
    plt.savefig('tempo_execucao.png')
    print("Gráfico tempo_execucao.png gerado.")
    
    # Gráfico de Uso de Memória (Line Chart)
    plt.figure(figsize=(10, 6))
    sns.lineplot(data=df, x='instancia', y='memoria_bytes', hue='algoritmo', marker='o')
    plt.title('Uso de Memória vs Tamanho do Grafo')
    plt.ylabel('Memória (Bytes)')
    plt.xlabel('Instância (Ordenada por Tamanho)')
    plt.xticks(rotation=45)
    plt.tight_layout()
    plt.savefig('uso_memoria.png')
    print("Gráfico uso_memoria.png gerado.")

if __name__ == "__main__":
    plot_metrics()
