//Nome: Henrico José Cornelio
//Matrícula: GRR20234398s

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fenv.h>
#include "edo.h"
#include "utils.h"
#include "likwid.h"

int main() {
    fesetround(FE_DOWNWARD);

    LIKWID_MARKER_INIT;
    
    EDo edo;
    recebeEDO(&edo);

    int numEDOs = 0;
    real_t **rVetores = lerCoeficientesR(&numEDOs);

    Tridiag *sl = malloc(sizeof(Tridiag));
    initSLTridiag(sl, &edo);
    fatoraLU(sl);

    for (int k = 0; k < numEDOs; k++){
        recalculaB(sl, &edo, rVetores[k]);

        real_t *x = calloc(edo.n, sizeof(real_t));
        
	    rtime_t tempo = timestamp();
        resolveEDO(sl, x, k + 1);
        tempo = timestamp() - tempo;

        prnEDOsl(&edo);
        prnSolucaoEDO(x, edo.n);
        printf(TIME, tempo);
        printf("\n");

        free(x);
    }
	
    liberaCoeficientesR(rVetores, numEDOs);
    liberaSLTridiag(sl);
	
    LIKWID_MARKER_CLOSE;

    return 0;
}
