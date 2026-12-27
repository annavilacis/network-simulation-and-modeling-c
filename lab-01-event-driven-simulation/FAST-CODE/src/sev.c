/* Part VI extension of the supplied supermarket-ncash code (Dolors Sala).
 * Original code: Dolors Sala
 * Fast-cashier extension by:
 * ADRIÀ DE LA CRUZ (U232997)
 * ALEJANDRO DEXEUS (U214563)
 * RUT CABÚS (U215073)
 * EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
 * ANNA VILACÍS (U232826)
 */
#include <errno.h>
#include <limits.h>
#include "sev.h"
#include "cua.h"
#include "agenda.h"

FILE *ofile;

/* Fast cashiers occupy [0,ncr); regular cashiers [ncr,ntc).
 * Both searches use the same eligibility rule and lowest-index tie break. */
int eligible(int products, int cashier, int ncr) {
    return products <= 10 || cashier >= ncr;
}

int choose_cashier(scua *queues, int ntc, int ncr, int products) {
    int best = NA;
    for (int k = 0; k < ntc; ++k)
        if (eligible(products, k, ncr) && !queues[k].caixa) return k;
    for (int k = 0; k < ntc; ++k)
        if (eligible(products, k, ncr) &&
            (best == NA || queues[k].lon_cua < queues[best].lon_cua)) best = k;
    return best;
}

/* Prepare one customer's arrival, basket and service requirement together.
 * Random draws do not depend on queueing or on the selected cashier. */
static void next_arrival(double now, int *id) {
    esdev e = crea_esdev(ARRIBADA, now + expo(ARRIVAL), NA);
    e.customer.id = ++*id;
    e.customer.products = 1 + (int)expo(20);
    e.customer.tse = 0.1 * e.customer.products + 0.5 + expo(0.5);
    e.customer.tar = e.quan;
    posa_agenda(now, e);
}

static void start_service(scua *queues, int k, el_cua c, double now,
                          double *maxwait, double *globalmax) {
    double wait = now - c.tar;
    if (wait > maxwait[k]) maxwait[k] = wait;
    if (wait > *globalmax) *globalmax = wait;
    queues[k].caixa = 1;
    esdev departure = crea_esdev(SORTIDA, now + c.tse, k);
    departure.customer = c;
    fprintf(ofile, "%.6f SERVICE customer=%d products=%d cashier=%d wait=%.6f duration=%.6f departure=%.6f\n",
            now, c.id, c.products, k, wait, c.tse, (double)departure.quan);
    posa_agenda(now, departure);
}

static int read_integer(const char *s, long low, long high, long *value) {
    char *end;
    errno = 0;
    long n = strtol(s, &end, 10);
    if (errno || !*s || *end || n < low || n > high) return 0;
    *value = n;
    return 1;
}

int main(int argc, char **argv) {
    long total, fast, seed = RANSEED;
    if (argc < 3 || argc > 5 ||
        !read_integer(argv[1], 1, INT_MAX - 2, &total) ||
        !read_integer(argv[2], 0, total - 1, &fast) ||
        (argc >= 4 && !read_integer(argv[3], 1, UINT_MAX, &seed))) {
        fprintf(stderr, "Usage: %s TOTAL FAST [SEED [LOGFILE]]\n"
                        "Require TOTAL >= 1 and 0 <= FAST < TOTAL (at least one regular cashier).\n", argv[0]);
        return EXIT_FAILURE;
    }
    int ntc = (int)total, ncr = (int)fast;
    const char *path = argc == 5 ? argv[4] : OUTFILENAME;
    ofile = fopen(path, "w");
    if (!ofile) { perror(path); return EXIT_FAILURE; }
    srand((unsigned)seed);
    fprintf(ofile, "CONFIG total=%d fast=%d seed=%ld opening=%.1f closing=%.1f arrival_mean=%d queue_capacity=%d agenda_capacity=%d threshold=10\n",
            ntc, ncr, seed, OBRIRTIME, TANCARTIME, ARRIVAL, CUA_MAX, ntc + 2);
    fprintf(ofile, "CONTRIBUTORS: %s\n", CONTRIBUTORS);
    fprintf(ofile, "MODEL products=1+floor(expo(20)); service=0.1*products+0.5+expo(0.5)\n");
    scua *queues = NULL;
    double *maxwait = calloc(ntc, sizeof(*maxwait));
    int *served = calloc(ntc, sizeof(*served));
    if (!maxwait || !served) { fprintf(stderr,"Allocation failed\n"); return EXIT_FAILURE; }
    ini_agenda(ntc + 2);
    crea_cues(&queues, CUA_MAX, ntc);
    posa_agenda(0, crea_esdev(OBRIR, OBRIRTIME, NA));
    posa_agenda(0, crea_esdev(TANCAR, TANCARTIME, NA));
    int open = 0, id = 0, admitted = 0, completed = 0;
    double now = 0, globalmax = 0;
    esdev e;
    while (treu_agenda(now, &e)) {
        now = e.quan; /* advance the clock for every event, including closing */
        switch (e.que) {
        case OBRIR:
            open = 1;
            next_arrival(now, &id);
            break;
        case ARRIBADA: {
            if (!open || now >= TANCARTIME) {
                fprintf(ofile,"%.6f ARRIVAL_IGNORED customer=%d closed=1\n",now,e.customer.id);
                break;
            }
            el_cua c = e.customer;
            int k = choose_cashier(queues, ntc, ncr, c.products);
            c.on = k;
            ++admitted;
            for (int j = 0; j < ntc; ++j)
                fprintf(ofile,"%.6f ROUTE_STATE customer=%d cashier=%d type=%s eligible=%d busy=%d waiting=%d\n",
                        now,c.id,j,j<ncr?"fast":"regular",eligible(c.products,j,ncr),queues[j].caixa,queues[j].lon_cua);
            fprintf(ofile,"%.6f ARRIVAL customer=%d products=%d eligible=%s cashier=%d type=%s action=%s\n",
                    now,c.id,c.products,c.products <= 10 ? "all" : "regular",
                    k,k < ncr ? "fast" : "regular",queues[k].caixa ? "queue" : "serve");
            if (!queues[k].caixa) start_service(queues,k,c,now,maxwait,&globalmax);
            else {
                fprintf(ofile,"%.6f ENQUEUE customer=%d products=%d cashier=%d stored_duration=%.6f\n",
                        now,c.id,c.products,k,c.tse);
                posa_cua(&queues[k],now,c);
            }
            next_arrival(now,&id);
            break;
        }
        case SORTIDA: {
            int k = e.on;
            ++served[k];
            ++completed;
            fprintf(ofile,"%.6f DEPARTURE customer=%d cashier=%d served=%d\n",now,e.customer.id,k,completed);
            el_cua c;
            if (treu_cua(&queues[k],now,&c)) start_service(queues,k,c,now,maxwait,&globalmax);
            else {
                queues[k].caixa = 0;
                fprintf(ofile,"%.6f IDLE cashier=%d\n",now,k);
            }
            break;
        }
        case TANCAR:
            open = 0;
            fprintf(ofile,"%.6f CLOSE admitted=%d completed=%d; drain existing customers\n",now,admitted,completed);
            break;
        default:
            fprintf(stderr,"Unknown event\n"); return EXIT_FAILURE;
        }
    }
    fprintf(ofile,"RESULT admitted=%d served=%d max_wait=%.6f\n",admitted,completed,globalmax);
    for (int k=0; k<ntc; ++k)
        fprintf(ofile,"CASHIER index=%d type=%s served=%d max_wait=%.6f\n",k,k<ncr?"fast":"regular",served[k],maxwait[k]);
    printf("Served: %d; maximum queue wait: %.6f; log: %s\n",completed,globalmax,path);
    /* Termination requires all admitted customers to have completed service. */
    int status = admitted == completed ? EXIT_SUCCESS : EXIT_FAILURE;
    allibera_agenda();
    for(int k=0;k<ntc;++k) free(queues[k].elem);
    free(queues); free(maxwait); free(served); fclose(ofile);
    return status;
}
