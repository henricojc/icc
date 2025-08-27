#include <stdio.h>
#include <math.h>
#include <float.h>

#include "utils.h"
#include "ZeroFuncao.h"

#define RAPIDO 1
#define LENTO 0    

void imprimeResultado (Polinomio pol, double a, double b, int velocidade){

    for (int metodo = 0; metodo < 2; metodo++) { // 0: bisseccao, 1: newton
        for (int criterio = 1; criterio <= 3; criterio++) {
            int it;
            double raiz, erro, tempo;
            double inicio = timestamp();

            if (!metodo)
                erro = bisseccao(pol, a, b, criterio, &it, &raiz, velocidade);
            else
                erro = newtonRaphson(pol, (a + b) / 2.0, criterio, &it, &raiz, velocidade);

            tempo = timestamp() - inicio;

            printf("%s %.15e %.15e %d %.8e\n",
                   metodo == 0 ? "bissec" : "newton",
                   raiz, erro, it, tempo);
        }
    }
}

int main () {

    real_t a, b;
    Polinomio pol;

    scanf("%d", &pol.grau);
    pol.p = malloc((pol.grau + 1) * sizeof(double));
    if (pol.p == NULL) {
        fprintf(stderr, "Erro ao alocar memória.\n");
        return 1;
    }

    for (int i = pol.grau; i >= 0; --i)
        scanf("%lf", &pol.p[i]);

    scanf("%lf %lf", &a, &b); // intervalo onde está uma das raizes.
    
    printf("\nRAPIDO\n\n");
    imprimeResultado(pol, a, b, RAPIDO);

    printf("\nLENTO\n\n");
    imprimeResultado(pol, a, b, LENTO);
    printf("\n");
    free(pol.p);

    return 0;
}

