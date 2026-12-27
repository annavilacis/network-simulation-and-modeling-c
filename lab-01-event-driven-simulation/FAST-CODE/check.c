/* Part VI contributors:
 * ADRIÀ DE LA CRUZ (U232997)
 * ALEJANDRO DEXEUS (U214563)
 * RUT CABÚS (U215073)
 * EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
 * ANNA VILACÍS (U232826)
 */
/* Focused checks for routing boundaries and preservation of queued customers. */
#define main simulation_main
#include "src/sev.c"
#undef main
#include <assert.h>

int main(int argc, char **argv) {
    ofile = argc == 2 ? fopen(argv[1], "w") : tmpfile();
    assert(ofile);
    fprintf(ofile,"CONTRIBUTORS: %s\n",CONTRIBUTORS);
    fprintf(ofile,"CONTROLLED focused routing assertions, circular FIFO wraparound and stored-service checks\n");
    scua *q = NULL;
    crea_cues(&q, 10, 3);
    assert(choose_cashier(q,3,1,10) == 0);
    assert(choose_cashier(q,3,1,11) == 1);
    q[0].caixa = 1;
    assert(choose_cashier(q,3,1,10) == 1); /* regular fallback */
    q[1].caixa = q[2].caixa = 1;
    q[0].lon_cua = 2; q[1].lon_cua = 1; q[2].lon_cua = 3;
    assert(choose_cashier(q,3,1,10) == 1);
    assert(choose_cashier(q,3,1,11) == 1);
    q[0].lon_cua = 0;
    assert(choose_cashier(q,3,1,11) == 1); /* exclude short fast queue */
    q[1].lon_cua = q[2].lon_cua = 0;
    assert(choose_cashier(q,3,1,10) == 0); /* tie */
    assert(choose_cashier(q,3,0,11) == 0); /* zero fast cashiers */
    el_cua a = {.id=1,.products=10,.tar=1,.tse=2,.on=0};
    el_cua b = {.id=2,.products=1,.tar=2,.tse=3,.on=0}, out;
    assert(posa_cua(&q[0],2,a)); assert(posa_cua(&q[0],2,b));
    for(int i=0;i<15;i++) { /* keep queue nonempty to exercise wraparound */
        assert(treu_cua(&q[0],3,&out) && out.id==1 && out.tse==2 && out.products==10);
        assert(posa_cua(&q[0],3,a));
        assert(treu_cua(&q[0],3,&out) && out.id==2 && out.tse==3);
        assert(posa_cua(&q[0],3,b));
    }
    assert(treu_cua(&q[0],3,&out) && out.id==1);
    assert(treu_cua(&q[0],3,&out) && out.id==2);
    assert(!treu_cua(&q[0],3,&out));
    double maxwait[3] = {0}, global = 0;
    ini_agenda(5);
    start_service(q,0,a,5,maxwait,&global);
    esdev e;
    assert(treu_agenda(5,&e) && e.quan==7 && e.customer.id==1);
    assert(maxwait[0]==4 && global==4);
    allibera_agenda();
    for(int k=0;k<3;k++) free(q[k].elem);
    free(q); fclose(ofile);
    puts("Routing, FIFO, stored service time and exact waiting-time checks passed.");
    return 0;
}
