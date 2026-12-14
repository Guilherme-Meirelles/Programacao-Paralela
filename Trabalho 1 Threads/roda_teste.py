import csv
import re
import statistics
import subprocess

# ----------------------------- CONFIGURACAO -----------------------------
PROGRAMA_SEQUENCIAL = "./determinante_sequencial"   # no Windows: ".\\sequencial_original.exe"
PROGRAMA_PARALELO = "./determinante_paralelo"       # no Windows: ".\\paralelo_original.exe"
SUFIXO = "_original"             # evita sobrescrever os resultados da versao modificada

ORDENS = [10, 11, 12, 13]            # tamanhos N das matrizes
FLUXOS = [1, 2, 4, 8, 16]        # p = threads auxiliares + 1 (o programa recebe p - 1)
REPETICOES = 3                   # execucoes por configuracao (5 e melhor)
SEMENTE = 1                      # mesma matriz em todas as execucoes
VALOR_MAXIMO = 10                # elementos de 0 a 9 (evita estouro de inteiro)
VERIFICAR_CORRETUDE = True       # uma execucao com verificacao por configuracao
# ------------------------------------------------------------------------

PADRAO_TEMPO = re.compile(r"em microssegundos: ([0-9.]+)")


def executar(programa, entrada):
    """Roda o programa enviando 'entrada' pela entrada padrao e devolve a saida."""
    resultado = subprocess.run([programa], input=entrada, capture_output=True, text=True)
    return resultado.stdout


def tempo_em_ms(saida):
    """Extrai da saida o tempo em microssegundos e converte para milissegundos."""
    achado = PADRAO_TEMPO.search(saida)
    if achado is None:
        raise RuntimeError("Nao encontrei o tempo na saida do programa:\n" + saida)
    return float(achado.group(1)) / 1000.0


def tempo_sequencial(ordem):
    # ordem, aleatoria, n, semente, executar=1
    entrada = f"{ordem}\n0\n{VALOR_MAXIMO}\n{SEMENTE}\n1\n"
    return tempo_em_ms(executar(PROGRAMA_SEQUENCIAL, entrada))


def tempo_paralelo(ordem, fluxos):
    # ordem, aleatoria, n, semente, threads auxiliares, executar=1, verificar=0, continuar=0
    entrada = f"{ordem}\n0\n{VALOR_MAXIMO}\n{SEMENTE}\n{fluxos - 1}\n1\n0\n0\n"
    return tempo_em_ms(executar(PROGRAMA_PARALELO, entrada))


def verificacao_ok(ordem, fluxos):
    # igual a anterior, mas respondendo 1 na pergunta de verificacao
    entrada = f"{ordem}\n0\n{VALOR_MAXIMO}\n{SEMENTE}\n{fluxos - 1}\n1\n1\n0\n"
    return "Verificacao: OK" in executar(PROGRAMA_PARALELO, entrada)


def main():
    medicoes = []  # linhas de resultados: (programa, ordem, fluxos, repeticao, tempo_ms)

    for ordem in ORDENS:
        print(f"N = {ordem}: sequencial...")
        for repeticao in range(1, REPETICOES + 1):
            medicoes.append(("sequencial", ordem, 1, repeticao, tempo_sequencial(ordem)))
        for fluxos in FLUXOS:
            print(f"N = {ordem}: paralelo com p = {fluxos}...")
            for repeticao in range(1, REPETICOES + 1):
                medicoes.append(("paralelo", ordem, fluxos, repeticao, tempo_paralelo(ordem, fluxos)))

    with open(f"resultados{SUFIXO}.csv", "w", newline="") as arquivo:
        escritor = csv.writer(arquivo)
        escritor.writerow(["programa", "ordem", "fluxos", "repeticao", "tempo_ms"])
        escritor.writerows(medicoes)

    def media(programa, ordem, fluxos):
        tempos = [m[4] for m in medicoes if m[0] == programa and m[1] == ordem and m[2] == fluxos]
        return statistics.mean(tempos)

    # Tabela: tempo medio, speedup e eficiencia (a base do speedup e o programa sequencial)
    linhas_tabela = []
    for ordem in ORDENS:
        ts = media("sequencial", ordem, 1)
        for fluxos in FLUXOS:
            tp = media("paralelo", ordem, fluxos)
            speedup = ts / tp
            linhas_tabela.append((ordem, fluxos, ts, tp, speedup, speedup / fluxos))

    with open(f"tabela{SUFIXO}.csv", "w", newline="") as arquivo:
        escritor = csv.writer(arquivo)
        escritor.writerow(["ordem", "fluxos", "sequencial_ms", "paralelo_ms", "speedup", "eficiencia"])
        for linha in linhas_tabela:
            escritor.writerow([linha[0], linha[1], f"{linha[2]:.3f}", f"{linha[3]:.3f}",
                               f"{linha[4]:.3f}", f"{linha[5]:.3f}"])

    print("\n  N    p   sequencial(ms)  paralelo(ms)  speedup  eficiencia")
    for ordem, fluxos, ts, tp, speedup, eficiencia in linhas_tabela:
        print(f"{ordem:3d} {fluxos:4d} {ts:15.3f} {tp:13.3f} {speedup:8.2f} {eficiencia:10.2f}")

    if VERIFICAR_CORRETUDE:
        total = 0
        corretas = 0
        for ordem in ORDENS:
            for fluxos in FLUXOS:
                total += 1
                if verificacao_ok(ordem, fluxos):
                    corretas += 1
        print(f"\nVerificacao de corretude: {corretas} de {total} configuracoes OK")

    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        print("\nmatplotlib nao esta instalado: graficos nao gerados (pip install matplotlib).")
        return

    def grafico(indice_coluna, titulo, rotulo_y, nome_arquivo, reta_ideal=False, escala_log=False):
        plt.figure(figsize=(7, 4.5))
        for ordem in ORDENS:
            valores = [linha[indice_coluna] for linha in linhas_tabela if linha[0] == ordem]
            plt.plot(FLUXOS, valores, marker="o", label=f"N = {ordem}")
        if reta_ideal:
            plt.plot(FLUXOS, FLUXOS, linestyle="--", color="gray", label="ideal")
        if escala_log:
            plt.yscale("log")
        plt.xlabel("Fluxos de execucao (p = threads auxiliares + 1)")
        plt.ylabel(rotulo_y)
        plt.title(titulo)
        plt.xticks(FLUXOS)
        plt.grid(True, alpha=0.3)
        plt.legend()
        plt.tight_layout()
        plt.savefig(nome_arquivo, dpi=150)
        plt.close()

    grafico(3, "Tempo de execucao da versao paralela (original)", "Tempo (ms)",
            f"grafico_tempo{SUFIXO}.png", escala_log=True)
    grafico(4, "Speedup (original)", "Speedup (Ts / Tp)",
            f"grafico_speedup{SUFIXO}.png", reta_ideal=True)
    grafico(5, "Eficiencia (original)", "Eficiencia (speedup / p)",
            f"grafico_eficiencia{SUFIXO}.png")
    print(f"\nGraficos salvos: grafico_tempo{SUFIXO}.png, grafico_speedup{SUFIXO}.png, "
          f"grafico_eficiencia{SUFIXO}.png")


if __name__ == "__main__":
    main()