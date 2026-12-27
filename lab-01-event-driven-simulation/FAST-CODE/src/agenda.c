/* 
 * Programa exemple del funcionament d'una simulacio orientada en events
 * basada en el codi donat en el llibre Jorba, Capitol 2
 * 
 * LLibreria de funcions de l'agenda d'events
 * 
 * File:   agenda.c
 * 
 * Author: Dolors Sala
 *
 * Modified for the Part VI fast-cashier extension by:
 * ADRIÀ DE LA CRUZ (U232997)
 * ALEJANDRO DEXEUS (U214563)
 * RUT CABÚS (U215073)
 * EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
 * ANNA VILACÍS (U232826)
 */

#include "sev.h"
#include "agenda.h"

static esdev *agenda;
static int capacity;
static int ara ;  // ultim component plena de l'agenda ordenada de major a menor del 0 a ara

// Inicialitza l'agenda amb n posicions per tenir n events esperant a ser executats
void ini_agenda(int n){
    capacity = n;
    agenda = (esdev*) malloc(n * sizeof (esdev));
    if (agenda == NULL){
        puts("Agenda: falta memoria");
        exit(EXIT_FAILURE);
    }
    ara = -1;
}
void imprimir_element_agenda(int i){
    fprintf(ofile,"(%c, %8.4lf, %2d)",agenda[i].que, agenda[i].quan, agenda[i].on);
}
void imprimir_agenda(){
    int i;
    fprintf(ofile,"Agenda (%2d): ",ara);
    for (i = 0; i <= ara; i++){
        imprimir_element_agenda(i);
    }
    fprintf(ofile,"\n");
}
// Crea un esdeveniment per l'agenda
esdev crea_esdev(int que, float quan, int on){
    esdev e = {0};
    e.que = que;
    e.quan = quan;
    e.on = on;
    return (e);
}

// Afegeix l'event e a l'agenda ordenat cronologicament segons el "quan"
// El ta és el temps actual per imprimir en les traces de seguiment
void posa_agenda(float ta, esdev e) {
    int i;
    
    ++ara;
    if (ara == capacity){
        puts("Error, agenda plena");
        exit(EXIT_FAILURE);
    }
    for (i = ara; i > 0; i--){
        if(e.quan <= agenda[i-1].quan)
                break;
        agenda[i] = agenda[i-1];
    }
    agenda[i]=e;
    
#if DEBUGagenda == 1 
   fprintf(ofile,"%.4lf Posa AGENDA %2d: ", ta, ara);
   imprimir_agenda();
#endif
} // posa_agenda

// Elimina l'element e de l'agenda
// El ta és el temps actual per imprimir en les traces de seguiment
int treu_agenda(float ta, esdev *e){

    if (ara == -1) return 0;

#if DEBUGagenda == 1
    fprintf(ofile,"%.4lf Treu AGENDA %2d ", ta, ara);
    if(ara != -1) imprimir_element_agenda(ara);
    //fprintf(ofile,": ", ta, ara);
#endif
    if(ara == -1) {// agenda buida
        return(0); 
    }
    *e = agenda[ara];
    --ara;
    
#if DEBUGagenda == 1 
    //fprintf(ofile,"%.4lf Treu AGENDA %2d: ", ta, ara);
    imprimir_agenda();
#endif
    
    return(1);
}//treu_agenda

void buida_agenda(void){
    ara = -1;
}

void allibera_agenda(void){
    free(agenda);
}
