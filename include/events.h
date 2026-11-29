/**
 * @file events.h
 * @brief Funzioni per la gestione degli eventi delle spedizioni o di tipo speciale
 * @author Zia Cristiano
 */

#ifndef EVENTS_H
#define EVENTS_H

#include <stdbool.h>
#include "types.h"

/**
 * 
 * @brief Gestisce tutti i tipi di evento che possono capitare durante la spedizione
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella attuale, in cui si trova il naufrago e in cui si svolge l'evento
 * @return 0 se la spedizione prosegue, 1 se è stato vinto il Faro, 2 se è stato fallito
 * 
 */

int gestisciEvento(Partita *p, Naufrago *explorer, Casella *c);

/**
 * @brief Popola i 4 elementi del codice del faro
 * @param p Partita di riferimento
 * 
 */

void generaCodiceFaro(Partita *p);

#endif 