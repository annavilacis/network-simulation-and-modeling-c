/* Part VI contributors:
 * ADRIÀ DE LA CRUZ (U232997)
 * ALEJANDRO DEXEUS (U214563)
 * RUT CABÚS (U215073)
 * EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
 * ANNA VILACÍS (U232826)
 */
/* Controlled verification inputs, not stochastic performance results.
 * Only expo() is substituted. The production main, handlers, queues and agenda
 * are executed unchanged. Service still equals .1*products+.5+residual.
 */
#define expo controlled_expo
#define main production_main
#include "src/sev.c"
#undef main
#undef expo
#include <assert.h>
#include <string.h>

typedef struct { float arrival; int products; float residual; } Input;
static const Input *inputs;
static int count, draw;
static const char *label;

float controlled_expo(float mean) {
    int row = draw / 3, field = draw++ % 3;
    assert(row < count);
    if (field == 0) {
        assert(mean == ARRIVAL);
        if (row == 0) fprintf(ofile,"CONTROLLED scenario=%s; expo draws supplied by verification driver, not random sampling\n",label);
        return inputs[row].arrival - (row ? inputs[row-1].arrival : 0);
    }
    if (field == 1) {
        assert(mean == 20);
        return inputs[row].products - 1 + 0.25f;
    }
    assert(mean == 0.5f);
    return inputs[row].residual;
}

int main(int argc, char **argv) {
    static const Input mixed[] = {
        {1,10,.5f},{1.1f,11,.5f},{1.2f,20,.5f},
        {1.3f,10,.5f},{1.4f,11,.5f},{1.5f,11,.5f},
        {1.6f,1,.5f},{1.7f,1,.5f},
        {99,40,.5f},{99.1f,11,.5f},{99.2f,11,.5f},{101,1,.5f}
    };
    static const Input fallback[] = {{1,10,5},{1.1f,1,.5f},{101,1,.5f}};
    static const Input twofast[] = {
        {1,10,.5f},{1.1f,10,.5f},{1.2f,11,.5f},
        {1.3f,1,.5f},{1.4f,1,.5f},{1.5f,11,.5f},{101,1,.5f}
    };
    static const Input nofast[] = {{1,10,.5f},{1.1f,11,.5f},{101,1,.5f}};
    static const Input boundary[] = {{100,10,.5f}};
    static const Input overflow[] = {
        {1,100,100},{1.1f,11,.5f},{1.2f,11,.5f},{1.3f,11,.5f},
        {1.4f,11,.5f},{1.5f,11,.5f},{1.6f,11,.5f},{1.7f,11,.5f},
        {1.8f,11,.5f},{1.9f,11,.5f},{2,11,.5f},{2.1f,11,.5f}
    };
    char *total, *fast;
    if(argc != 3) { fprintf(stderr,"Usage: %s mixed|fallback|twofast|nofast|boundary|overflow LOGFILE\n",argv[0]); return 1; }
    label = argv[1];
    if(!strcmp(label,"mixed")) { inputs=mixed; count=sizeof(mixed)/sizeof(*mixed); total="3"; fast="1"; }
    else if(!strcmp(label,"fallback")) { inputs=fallback; count=sizeof(fallback)/sizeof(*fallback); total="2"; fast="1"; }
    else if(!strcmp(label,"twofast")) { inputs=twofast; count=sizeof(twofast)/sizeof(*twofast); total="3"; fast="2"; }
    else if(!strcmp(label,"nofast")) { inputs=nofast; count=sizeof(nofast)/sizeof(*nofast); total="1"; fast="0"; }
    else if(!strcmp(label,"overflow")) { inputs=overflow; count=sizeof(overflow)/sizeof(*overflow); total="1"; fast="0"; }
    else if(!strcmp(label,"boundary")) { inputs=boundary; count=1; total="2"; fast="1"; }
    else { fprintf(stderr,"Unknown scenario\n"); return 1; }
    char *args[] = {argv[0], total, fast, "56721", argv[2]};
    int status=production_main(5,args);
    assert(draw==count*3);
    return status;
}
