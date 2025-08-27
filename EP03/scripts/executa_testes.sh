#!/bin/bash

# Diretórios de saída
mkdir -p resultados/timestamp resultados/L3CACHE resultados/ENERGY resultados/FLOPS_DP

# Parametrização
Ns=(10 1000)
Ks=(64 128 200 256 512 600 800 1024 2000 3000 4096 6000 7000 10000 50000 100000)
Ks_extra=(1000000 10000000 100000000)
core=3
GRUPOS=(L3CACHE ENERGY FLOPS_DP)

# Adiciona extras apenas para N=10
declare -A Kmap
Kmap[10]="${Ks[*]} ${Ks_extra[*]}"
Kmap[1000]="${Ks[*]}"

# Versões
VERSOES=(v1 v2)

# Loop principal de execução
for versao in "${VERSOES[@]}"; do
  for N in "${Ns[@]}"; do
    for K in ${Kmap[$N]}; do
      echo "Executando ajustePol_$versao com N=$N, K=$K"

      # (1) Teste de timestamp (sem LIKWID)
      ./bin/gera_entrada $K $N | ./bin/ajustePol_$versao \
        > resultados/timestamp/N${N}_K${K}_$versao.out

      # (2) Testes com LIKWID
      for grp in "${GRUPOS[@]}"; do
        ./bin/gera_entrada $K $N | likwid-perfctr -C $core -g $grp -m -O \
          ./bin/ajustePol_$versao > resultados/$grp/N${N}_K${K}_$versao.out
      done

    done
  done
done