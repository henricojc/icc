# Como usar o Makefile para gerar todos os dados

make                # compila com LIKWID
make testes         # executa os testes e gera dados .out
make converter      # converte dados .out para .csv
make graficos       # gera os gráficos a partir dos CSVs

O diretorio **resultados** não foi incluído pelo grande tamanho que ocupa. Mas a versão filtrada e convertida para .csv foi incluída.

# Comparação entre as versões v1 e v2

Durante o desenvolvimento, várias melhorias foram feitas da versão 1 para a versão 2 do programa, e isso fica bem claro nos gráficos gerados.

- **Performance geral:**  
  A versão 2 é consistentemente mais rápida que a v1, especialmente para valores maiores de "N" e "K". Isso mostra que as otimizações feitas no código reduziram o tempo de execução.

- **Uso de cache (L3CACHE):**  
  A v2 conseguiu diminuir a taxa de cache miss L3 em comparação com a v1. Isso indica que o acesso à memória ficou mais eficiente, provavelmente com melhor organização dos dados e menos acessos aleatórios.

- **Consumo de energia (ENERGY):**  
  Em geral, a v2 gasta menos energia que a v1. Isso faz sentido porque um código mais rápido normalmente mantém a CPU ocupada por menos tempo, gastando menos energia no total.

- **Aproveitamento de instruções vetoriais (FLOPS AVX):**  
  Um dos destaques da v2 é o melhor uso das instruções AVX, que permitem processar vários dados em paralelo. Os gráficos mostram que a v2 atinge valores mais altos de FLOPS AVX, o que significa que o código está bem otimizado.

- **Estabilidade nos resultados:**  
  Além do desempenho, a v2 parece ter corrigido algumas instabilidades e erros presentes na v1, tornando o programa mais confiável para casos grandes e complexos.



# Análise dos Resultados dos Gráficos

Este documento traz uma visão geral dos gráficos gerados a partir dos testes realizados nas duas partes do programa:

- **(A) Montagem do sistema linear (montaSL)** usando o Método dos Mínimos Quadrados  
- **(B) Solução do sistema linear (resolveSL)** usando o Método da Eliminação de Gauss  

---

## 1. Tempo de Execução (timestamp)

Como esperado, o tempo de execução cresce conforme o número de pontos "K" aumenta — o gráfico mostra isso bem, com o eixo em escala logarítmica para facilitar a visualização.

- Para **N = 10** (polinômio de grau baixo), o tempo é relativamente pequeno e cresce de forma mais tranquila conforme "K" aumenta.  
- Para **N = 1000** (polinômio de grau alto), o tempo sobe bastante, especialmente para valores grandes de "K", mostrando que a complexidade cresce e o programa demanda mais processamento.  

Também é possível perceber que a **versão 2 (v2)** tende a ser mais rápida que a versão 1 (v1), o que indica que melhorias na implementação surtiram efeito e deixaram o código mais eficiente.

---

## 2. Cache Miss L3 (L3CACHE)

O cache L3 tem um papel fundamental no desempenho, pois ele armazena dados usados frequentemente para evitar acessos lentos à memória principal.

- Conforme aumentamos "K" e "N", o número de misses (falhas de cache) também aumenta — isso indica que o programa está acessando mais dados que não estão no cache, impactando a velocidade.  
- A versão 2 parece fazer um uso mais eficiente do cache, com uma taxa de misses menor, sugerindo melhor organização e acesso aos dados.

Esse comportamento reforça a importância de boas práticas de acesso à memória para programas de alto desempenho.

---

## 3. Energia Consumida (ENERGY)

O gráfico de energia mostra o quanto de energia elétrica o programa consome durante a execução.

- A energia consumida cresce junto com o tempo, o que faz sentido, já que mais processamento demanda mais energia.  
- Entradas maiores e graus mais altos (como N=1000) naturalmente gastam mais energia.  
- A versão 2, novamente, mostra uma leve vantagem, consumindo menos energia, possivelmente por rodar mais rápido e de forma mais otimizada.

---

## 4. Operações Aritméticas (FLOPS_DP_DP e FLOPS_DP_AVX)

- Os valores de FLOPS_AVX são geralmente maiores, indicando que o programa usa bem as instruções vetoriais para acelerar os cálculos.  
- A versão 2 atinge picos mais altos de FLOPS, mostrando que melhorias no uso do hardware foram feitas, aumentando o throughput.

---

## Considerações Finais

- A **escala logarítmica** no eixo "x" (e às vezes no eixo "y") ajuda a entender o crescimento da complexidade, que não é linear.  
- A versão 2 do programa se sai melhor na maioria dos testes, sendo mais rápida, consumindo menos energia e utilizando melhor o cache e as instruções AVX.  
- O grau do polinômio "N" tem impacto direto no desempenho: sistemas maiores demandam mais tempo, energia e geram mais cache misses.  

---