#!/bin/bash

# Exporta a variável de ambiente para habilitar o modo marker
export LIKWID_MARKER_FORCE=1

# Executa com o grupo FLOPS_DP e extrai somente a métrica desejada
likwid-perfctr -C 0 -g FLOPS_DP -m ./resolveEDO | \
    grep -E 'Region|FP_ARITH_INST_RETIRED_SCALAR_DOUBLE' | \
    grep -A 1 'Region \[LU\]\|Region \[SOLVE\]' | \
    grep 'FP_ARITH_INST_RETIRED_SCALAR_DOUBLE' | \
    awk -F'|' '{print "FP_ARITH_INST_RETIRED_SCALAR_DOUBLE," $2}' | \
    sed 's/ //g'

