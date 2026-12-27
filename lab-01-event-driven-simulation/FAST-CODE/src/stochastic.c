/*
 * Programa exemple del funcionament d'una simulacio orientada en events
 * basada en el codi donat en el llibre Jorba, Capitol 2
 * 
 * LLibreria de funcions estocastiques del sistema de cues
 * 
 * File:   stochastic.c
 * Author: Dolors Sala
 *
 * Modified for the Part VI fast-cashier extension by:
 * ADRIÀ DE LA CRUZ (U232997)
 * ALEJANDRO DEXEUS (U214563)
 * RUT CABÚS (U215073)
 * EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
 * ANNA VILACÍS (U232826)
 */

#include <math.h>
#include <stdlib.h>
#include "sev.h"
 
// A normalized random function giving values in the range [0..1]
double drand(void){
    double ret = 0.0;
    double r = 0;
    
    r = rand();
    ret = r / (double) RAND_MAX;
    return(ret);
} // drand

// Provides the next random value of an exponential distribution of mean m
float expo(float m){
    static double d = 0.0;

    do { d = drand(); } while (d <= 0.0); // avoid log(0)
#if (DEBUGalea == 1)
    fprintf(ofile, "Número aleatori: %lf -- ", d);
#endif
    return(-m*log(d));
}


