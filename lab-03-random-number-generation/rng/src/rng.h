/*
 * Program for the analysis and verification of the pseudo-random number generators 
 *   
 * File:   rng.h
 * Author: Dolors Sala
 */

#ifndef _SXS_SP2_RNG_H
#define	_SXS_SP2_RNG_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// MACROS used for the printouts instead of using f/printfs so that all prints
// in the program are treated the same way.
// Use TRACE when this printout is used for debugging and it is turned off for final runs, it does a flush to get the message immediately
// Use MESSAGE when the print out is part of the output of the program
// Use ERROR when the print out informs of a problem in the program and it must abort but printing statistics before finishing

#define WITHSTATS   1 // when an error occurs, print stats before exiting
#define NOSTATS     0 // when an error occurs, do not print stats before exiting
                        
// =======================================================================
// ERROR: fatal error, it logs in ofile, collects statistics if stats flag is 1, and exits
// usage: ERROR("Invalid parameter '%s'", "filename.txt");
// =======================================================================
#define ERROR(fmt, ...) do { \
    fprintf(ofile, "\n[ERROR] (%s:%d in %s)\n", __FILE__, __LINE__, __func__); \
    fprintf(ofile, fmt, ##__VA_ARGS__); \
    fprintf(ofile, "\n---------------------------------------------\n"); \
    fprintf(stderr, "[ERROR] see output file for details\n"); \
    exit(EXIT_FAILURE); \
} while (0)

// =======================================================================
// MESSAGE: normal informational output in ofile
// usage: same as a printf function (variable number of arguments)
// example: MESSAGE("Simulation started with %d stations", nstns);
// =======================================================================
#define MESSAGE(fmt, ...) do { \
    fprintf(ofile, fmt, ##__VA_ARGS__); \
} while (0)

// =======================================================================
// TRACE: debugging trace messages in ofile (flush immediately)
// usage: same as a printf function (variable number of arguments)
// example: TRACE("Value of x is %d", x);
// =======================================================================
#define TRACE(fmt, ...) do { \
    MESSAGE(fmt, ##__VA_ARGS__); \
    fflush(ofile); \
} while (0)

#define NA       -1
#define ON        1
#define OFF       0

#define SOLUTION  1
#define RUNRAND   ON // execute or not the RAND analysis: ON/OFF
#define RUNRAND48 OFF // execute or not the rand48 analysis: ON/OFF (not in used)

// DEBUG flags to generate traces when ON: ON = 1, OFF = 0
#define DEBUG        1 // TRACE with all messages
#define DEBUGsamples 1 // TRACE to debug/track the generation of random samples
#define DEBUGhist    1 // TRACE to debug histograms

// Identifiers of the different random number generators (RNG)
#define RNG_D48      0 // RNG based on drand48
#define RNG_RND      1 // RNG based on rand
#define NUM_RNGS     2 // how many different RNGs

// Program constants
#define MAX_LONG        RAND_MAX  // Maximum number of the drand48
#define EULER_NUM       2.7182818 // e constant
#define NUM_COLUMNS     10        // Number of columns to print the vectors/histograms (typically set to 10)
                                  // set to 1 when you want to gather the raw random numbers to operate outside

#define FILENAME        "./log/out.txt" // Name of the output file

extern FILE *ofile;                      // file to store all program output

void init_rngs(long seed);
//double  CdfExponential(double m, double x);
double  CdfExponential(double m, double x);
double  RandInvCdfExponential(double m);
double  RandInvCdfPareto(double m);
double  CdfPareto(double m, double x);
void print_vector_l(double *v, int length, char *msg, int num_col);
void print_vector_d(double *v, int length, char *msg, int num_col);
double verify_RNG(double *v, int num_samples, int num_bins, double size, char dist);
//double corr(double *v, double *w, long dimh, int num_bins, double size);
double corr(double *v, double *w, long dimh);
//double  random_sample( char fd, double m);
//double *gen_num(char fd, char numtype, double m, int num_samples);

#endif	// _SXS_SP2_RNG_H 

