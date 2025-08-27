#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <likwid.h>
#include "utils.h"

/////////////////////////////////////////////////////////////////////////////////////
//   AJUSTE DE CURVAS v_2
/////////////////////////////////////////////////////////////////////////////////////

// monta sistema linear com reuse de potências e soma acumulada
void montaSL(double **A, double *b, int n, long long int p, double *x, double *y) {
  double *S = (double *)calloc(2 * n - 1, sizeof(double)); // S[i] = somatório de x^i

  // zera b
  for (int i = 0; i < n; ++i)
    b[i] = 0.0;

  // acumula potências e produtos x^i * y[k]
  for (long long int k = 0; k < p; ++k) {
    double xk = x[k], yk = y[k];
    double xp = 1.0;

    for (int i = 0; i < 2 * n - 1; ++i) {
      S[i] += xp;
      if (i < n)
        b[i] += xp * yk;
      xp *= xk;
    }
  }

  // preenche matriz A com base na tabela S
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      A[i][j] = S[i + j];

  free(S);
}

// eliminação de Gauss com pivoteamento parcial (modificada para usar fabs)
void eliminacaoGauss(double **A, double *b, int n) {
  for (int i = 0; i < n; ++i) {
    int iMax = i;
    for (int k = i + 1; k < n; ++k)
      if (fabs(A[k][i]) > fabs(A[iMax][i]))
        iMax = k;

    if (iMax != i) {
      double *tmp = A[i]; A[i] = A[iMax]; A[iMax] = tmp;
      double aux = b[i]; b[i] = b[iMax]; b[iMax] = aux;
    }

    for (int k = i + 1; k < n; ++k) {
      double m = A[k][i] / A[i][i];
      A[k][i] = 0.0;
      for (int j = i + 1; j < n; ++j)
        A[k][j] -= A[i][j] * m;
      b[k] -= b[i] * m;
    }
  }
}

void retrossubs(double **A, double *b, double *x, int n) {
  for (int i = n-1; i >= 0; --i) {
    x[i] = b[i];
    for (int j = i+1; j < n; ++j)
      x[i] -= A[i][j]*x[j];
    x[i] /= A[i][i];
  }
}

// uso do esquema de Horner para avaliar o polinomio
double P(double x, int N, double *alpha) {
  double Px = alpha[N];
  for (int i = N - 1; i >= 0; --i)
    Px = Px * x + alpha[i];

  return Px;
}

int main() {
  LIKWID_MARKER_INIT;

  int N, n;
  long long int K, p;

  if (scanf("%d %lld", &N, &K) != 2) {
    fprintf(stderr, "Erro na leitura de N e K\n");
    return 1;
  }
  p = K;   // quantidade de pontos
  n = N+1; // tamanho do SL (grau N + 1)

  // vetores alinhados a 64 bytes para possível vetorização
  double *x __attribute__((aligned(64))) = aligned_alloc(64, sizeof(double) * p);
  double *y __attribute__((aligned(64))) = aligned_alloc(64, sizeof(double) * p);
  double *b __attribute__((aligned(64))) = aligned_alloc(64, sizeof(double) * n);
  double *alpha __attribute__((aligned(64))) = aligned_alloc(64, sizeof(double) * n);
 
  // ler numeros
  for (long long int i = 0; i < p; ++i) {
    if (scanf("%lf %lf", x+i, y+i) != 2) {
      fprintf(stderr, "Erro na leitura de ponto %lld\n", i);
      return 1;
    }
  }

  // matriz A cp, alocação de linhas alinhadas
  double **A = (double **)malloc(sizeof(double *) * n);
  for (int i = 0; i < n; ++i)
    A[i] = aligned_alloc(64, sizeof(double) * n);

  // (A) Gera SL
  LIKWID_MARKER_START ("montaSL");
  
  double tSL = timestamp();
  montaSL(A, b, n, p, x, y);
  tSL = timestamp() - tSL;

  LIKWID_MARKER_STOP ("montaSL");

  // (B) Resolve SL
  LIKWID_MARKER_START ("resolveSL");

  double tEG = timestamp();
  eliminacaoGauss(A, b, n); 
  retrossubs(A, b, alpha, n); 
  tEG = timestamp() - tEG;

  LIKWID_MARKER_STOP ("resolveSL");
  // Imprime coeficientes
  for (int i = 0; i < n; ++i)
    printf("%1.15e ", alpha[i]);
  puts("");

  // Imprime resíduos
  for (long long int i = 0; i < p; ++i)
    printf("%1.15e ", fabs(y[i] - P(x[i],N,alpha)) );
  puts("");

  // Imprime os tempos
  printf("%lld %1.10e %1.10e\n", K, tSL, tEG);

  for (int i = 0; i < n; ++i)
    free(A[i]);
  free(A);
  free(x); free(y); free(b); free(alpha);

  LIKWID_MARKER_CLOSE;

  return 0;
}
