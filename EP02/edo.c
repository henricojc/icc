//Nome: Henrico José Cornelio
//Matrícula: GRR20234398

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "likwid.h"
#include "utils.h"
#include "edo.h"

Tridiag *genTridiag (EDo *edo)
{
  Tridiag *sl;
  real_t x, rx;
  int n = edo->n;
  
  sl = (Tridiag *) malloc (sizeof(Tridiag));
  sl->n = edo->n;

  sl->D = (real_t *) calloc(n, sizeof(real_t));
  sl->Di = (real_t *) calloc(n, sizeof(real_t));
  sl->Ds = (real_t *) calloc(n, sizeof(real_t));
  sl->B = (real_t *) calloc(n, sizeof(real_t));

  real_t h = (edo->b - edo->a)/(n+1);

  for (int i=0; i < n; ++i) {
    x = edo->a + (i+1)*h;
    rx = edo->r1*x + edo->r2*x*x + edo->r3*cos(x) + edo->r4*exp(x);
    
    sl->B[i] = h*h * rx;
    sl->Di[i] = 1 - h * edo->p/2.0;
    sl->D[i] = -2 + h*h * edo->q;
    sl->Ds[i] = 1 + h * edo->p/2.0;
  }

  sl->B[0] -= edo->ya * (1 - h*edo->p/2.0);
  sl->B[n-1] -= edo->yb * (1 + h*edo->p/2.0);
  
  return sl;
}


// Exibe SL na saída padrão
void prnEDOsl (EDo *edoeq)
{
  int n = edoeq->n, i, j;
  real_t x, b, d, di, ds,rx;
  real_t h = (edoeq->b - edoeq->a)/(n+1);

  printf ("%d\n", n);

  for (i=0; i < n; ++i) {
    x = edoeq->a + (i+1)*h;
    rx = edoeq->r1*x + edoeq->r2*x*x + edoeq->r3*cos(x) + edoeq->r4*exp(x);
    
    b = h*h * rx; 
    di = 1 - h * edoeq->p/2.0;
    d = -2 + h*h * edoeq->q;
    ds = 1 + h * edoeq->p/2.0;
      
    for (j=0; j < n; ++j) {
      if (i == j)
	printf (FORMAT,d);
      else if (j == i-1 && i)
	printf (FORMAT,di);
      else if (j == i+1 && i != n-1)
	printf (FORMAT,ds);
      else
	printf(FORMAT, 0.0);
    }
      
    if (i == 0)
      b -= edoeq->ya * (1 - h*edoeq->p/2.0);
    else if (i == n-1)
      b -= edoeq->yb * (1 + h*edoeq->p/2.0);

    printf (FORMAT, b);
      
    printf ("\n");
  }
}

void prnSolucaoEDO(real_t *x, int n){
  for (int i = 0; i < n; ++i)
      printf(FORMAT, x[i]);
  
  printf("\n");
}

real_t *aloca_vetor(int n){
    real_t *v = (real_t *)malloc(n * sizeof(real_t));
    if (!v) {
        fprintf(stderr, "Erro ao alocar vetor\n");
        exit(0);
    }
    return v;
}

//Executa a fatoração LU para o SL
void fatoraLU(Tridiag *sl){
    //Acesso direto aos ponteiros
    int n = sl->n;
    real_t *Di = sl->Di; 
    real_t *D = sl->D;  
    real_t *Ds = sl->Ds; 
    
    LIKWID_MARKER_START("LU");
    
    //Fatoração LU
    for (int i = 1; i < n; i++){
        Di[i] /= D[i - 1];
        D[i] -= Di[i] * Ds[i - 1]; 
    }

    LIKWID_MARKER_STOP("LU");
}

//Resolve o SL Trigiagonal
void resolveEDO(Tridiag *sl, real_t *X, int id){
    int n = sl->n;
    real_t *Di = sl->Di;
    real_t *D = sl->D;
    real_t *Ds = sl->Ds;
    real_t *B = sl->B;
    real_t *Y = aloca_vetor(n);
   
    char reg[32];
    snprintf(reg, sizeof(reg), "SOLVE_EDO_%d", id);
    LIKWID_MARKER_START(reg);

    //Substituição direta
    Y[0] = B[0];
    for (int i = 1; i < n; i++)
        Y[i] = B[i] - Di[i] * Y[i - 1];

    //Substituição retroativa
    X[n - 1] = Y[n - 1] / D[n - 1];
    for (int i = n - 2; i >= 0; i--)
        X[i] = (Y[i] - Ds[i] * X[i + 1]) / D[i];

    LIKWID_MARKER_STOP(reg);

    free (Y);
}

//Inicializa a parte fixa da matriz tridiagonal (D, Di, Ds)
void initSLTridiag(Tridiag *sl, EDo *edo){
    sl->n = edo->n;
    sl->D  = calloc(edo->n, sizeof(real_t));
    sl->Di = calloc(edo->n, sizeof(real_t));
    sl->Ds = calloc(edo->n, sizeof(real_t));
    sl->B  = calloc(edo->n, sizeof(real_t));

    real_t h = (edo->b - edo->a) / (edo->n + 1);
    for (int i = 0; i < edo->n; i++){
        sl->Di[i] = 1 - h * edo->p / 2.0;
        sl->D[i]  = -2 + h * h * edo->q;
        sl->Ds[i] = 1 + h * edo->p / 2.0;
    }
}

//Leitura dos coeficientes r1, r2, r3, r4 de cada EDO
real_t **lerCoeficientesR(int *numEDOs){
    real_t **rVetores = NULL;
    real_t r1, r2, r3, r4;
    *numEDOs = 0;

    while (scanf("%lf %lf %lf %lf", &r1, &r2, &r3, &r4) == 4){
        rVetores = realloc(rVetores, (*numEDOs + 1) * sizeof(real_t *));
        rVetores[*numEDOs] = malloc(4 * sizeof(real_t));
        rVetores[*numEDOs][0] = r1;
        rVetores[*numEDOs][1] = r2;
        rVetores[*numEDOs][2] = r3;
        rVetores[*numEDOs][3] = r4;
        (*numEDOs)++;
    }

    return rVetores;
}

//Recebe as entradas para montar a EDO
void recebeEDO(EDo *edo){
    scanf("%d", &edo->n);
    scanf("%lf %lf", &edo->a, &edo->b);
    scanf("%lf %lf", &edo->ya, &edo->yb);
    scanf("%lf %lf", &edo->p, &edo->q);
}

//Recalcula o vetor B com base nos coeficientes r e nos dados da EDO
void recalculaB(Tridiag *sl, EDo *edo, real_t *r){
    real_t h = (edo->b - edo->a) / (edo->n + 1);

    for (int i = 0; i < edo->n; i++){
        real_t x = edo->a + (i + 1) * h;
        real_t rx = r[0] * x + r[1] * x * x + r[2] * cos(x) + r[3] * exp(x);
        sl->B[i] = h * h * rx;
    }

    sl->B[0] -= edo->ya * (1 - h * edo->p / 2.0);
    sl->B[edo->n-1] -= edo->yb * (1 + h * edo->p / 2.0);
}

//Libera a memória alocada para o SL
void liberaSLTridiag(Tridiag *sl){
    free(sl->D);
    free(sl->Di);
    free(sl->Ds);
    free(sl->B);
    free(sl);
}

//Libera a memória alocada para os coeficientes de B
void liberaCoeficientesR(real_t **rVetores, int numEDOs){
    for (int i = 0; i < numEDOs; i++)
        free(rVetores[i]);
    free(rVetores);
}