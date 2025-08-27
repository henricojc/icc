//Nome: Henrico José Cornelio
//Matrícula: GRR20234398

#ifndef __EQDIFF_H__
#define __EQDIFF_H__

typedef double real_t;

#define FORMAT "%23.15e"
#define TIME "%23.8e"

// Sistema linear Tri-diagonal
typedef struct {
  real_t *D, *Di, *Ds, *B;
  int n;
} Tridiag;

// Equação Diferencial Ordinária
typedef struct {
  int n; // número de pontos internos na malha
  real_t a, b; // intervalo
  real_t ya, yb; // condições contorno
  real_t p, q, r1, r2, r3, r4; // coeficientes EDO genérica
} EDo;

// Funções auxiliares

Tridiag *genTridiag (EDo *edoeq);
void prnEDOsl (EDo *edoeq);
void prnSolucaoEDO(real_t *x, int n);
void recebeEDO(EDo *edo);

// Funções de execução para resolver a EDO por SL Tridiagonais
void fatoraLU(Tridiag *sl); //Faz a fatoracao LU 
void resolveEDO(Tridiag *sl, real_t *X, int id); //Resolve o SL para obter a solução da EDO
real_t **lerCoeficientesR(int *numEDOs); //Leitura dos coef r1, r2, r3, r4 de cada EDO
void initSLTridiag(Tridiag *sl, EDo *edo); //Inicializa a parte fixa da matriz tridiagonal
void recalculaB(Tridiag *sl, EDo *edo, real_t *r); //Recalcula o vetor B

// Funções que liberar a memória alocada para os SL
void liberaSLTridiag(Tridiag *sl); //Libera SL
void liberaCoeficientesR(real_t **rVetores, int numEDOs); //Libera os vetores B


#endif // __EQDIFF_H__
