/* 
 * Programa exemple del funcionament d'una simulacio orientada en events
 * basada en el codi donat en el llibre Jorba, Capitol 2
 * 
 * Declaracions per la implementacio de l'agenda d'events
 * 
 * File:   agenda.h
 * Author: Dolors Sala
 *
 * Modified for the Part VI fast-cashier extension by:
 * ADRIÀ DE LA CRUZ (U232997)
 * ALEJANDRO DEXEUS (U214563)
 * RUT CABÚS (U215073)
 * EMMANUEL KWABENA COOPER ACHEAMPONG (U236098)
 * ANNA VILACÍS (U232826)
 */

#ifndef AGENDA_H
#define	AGENDA_H

// Declaracions per l'agenda d'events

typedef struct {
    float quan;
    int que;
    int on;          // cashier for departures
    el_cua customer; // arrival payload; not used for control events
}esdev;

void ini_agenda(int n);
esdev crea_esdev(int que, float quan, int on);
void posa_agenda(float ta, esdev e);
int treu_agenda(float ta, esdev *e);
void buida_agenda(void);
void allibera_agenda(void);


#endif	/* AGENDA_H */

