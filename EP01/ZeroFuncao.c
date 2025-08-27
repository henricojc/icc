#include <stdio.h>
#include <math.h>
#include <fenv.h>
#include "utils.h"
#include "ZeroFuncao.h"

// Retorna valor do erro quando método finalizou. Este valor depende de tipoErro
real_t newtonRaphson (Polinomio p, real_t x0, int criterioParada, int *it, real_t *raiz, int metRapido) {
	fesetround(FE_DOWNWARD);
	double x_atual = x0, x_prox, fx, dfx, erro;
	
	*it = 0;
	do {
		if (metRapido) 
			calcPolinomio_rapido(p, x_atual, &fx, &dfx);
		else
			calcPolinomio_lento(p, x_atual, &fx, &dfx);

		if (fabs(dfx < ZERO)) 
			return DBL_MAX; //Divisão por zero
		x_prox = x_atual - fx / dfx;
		erro = (criterioParada == 1) ? fabs(x_prox - x_atual) :
			   (criterioParada == 2) ? fabs(fx) : (fabs(x_prox - x_atual) / fmax(fabs(x_prox), ZERO));
		x_atual = x_prox;
		(*it)++;
	} while (erro > ((criterioParada == 3) ? 2 * ZERO : EPS) && *it < MAXIT);
	*raiz = x_atual;

	return erro;
}


// Retorna valor do erro quando método finalizou. Este valor depende de tipoErro
real_t bisseccao (Polinomio p, real_t a, real_t b, int criterioParada, int *it, real_t *raiz, int metRapido) {
	fesetround(FE_DOWNWARD);
	double fa, fb, fm, m, erro;
	
	if (metRapido){
		calcPolinomio_rapido(p, a, &fa, NULL);
		calcPolinomio_rapido(p, b, &fb, NULL);
	} else {
		calcPolinomio_lento(p, a, &fa, NULL);
		calcPolinomio_lento(p, b, &fb, NULL);
	}

	if (fa * fb > 0)
		return DBL_MAX; //Se existe raiz no intervalo
	*it = 0;
	do {
		m = (a + b) / 2.0;
		if (metRapido)
			calcPolinomio_rapido(p, m, &fm, NULL);
		else
			calcPolinomio_lento(p, m, &fm, NULL);
		if (fa * fm< 0) {
			b = m;
			fb = fm;
		} else {
			a = m;
			fa = fm;
		}
		erro = (criterioParada == 1) ? fabs(b - a) :
			   (criterioParada == 2) ? fabs(fm) : (fabs(b - a) / fmax(fabs(b), ZERO));
		(*it)++;
	} while (erro > ((criterioParada == 3) ? 2 * ZERO : EPS) && *it < MAXIT);
	*raiz = m;

	return erro;
}


void calcPolinomio_rapido(Polinomio p, real_t x, real_t *px, real_t *dpx){
	*px = p.p[p.grau];
	if (dpx)
		*dpx = 0.0;
	
	for (int i = p.grau - 1; i >= 0; i--){
		if (dpx)
			*dpx = (*dpx) * x + *px;
		*px = (*px) * x + p.p[i];
	}
}


void calcPolinomio_lento(Polinomio p, real_t x, real_t *px, real_t *dpx){
	*px = 0.0;
	if (dpx)
		*dpx = 0.0;
	
	for (int i = 0; i <= p.grau; i++){
		*px += p.p[i] * pow(x, i);
		if (dpx && i > 0)
			*dpx += i * p.p[i] * pow(x, i - 1);
	}
}