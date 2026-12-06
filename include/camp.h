/**
 * @file camp.h
 * @brief Funzioni per la gestione dell'accampamento e della squadra
 * @author Gaffo Luca
 */

#ifndef CAMP_H
#define CAMP_H

#include "types.h"

/**
 * @brief Funzione che inizializza i valori di partenza della partita
 * @param p Partita, l'oggetto che descrive la partita
 * 
*/
void inizializzaPartita(Partita *p);

/**
 * @brief Funzione che permette di poter intraprendere le azioni della partita
 * @param p Partita, che contiene i dati della partita corrente
 *
*/
void menuAccampamento(Partita *p);

/**
 * @brief Crea la lista concatenata che contiene i naufraghi appartenenti alla squadra
 * @param p Partita che contiene al suo interno la lista dei naufraghi
 * 
*/
void inizializzaLista(Partita *p);

/**
 * @brief Aggiunge all'interno della lista un nuovo naufrago
 * @param p Partita che contiene al suo interno la lista dei naufraghi
 * @param ps ovvero la quantità di ps da impostare al naufrago
 * 
*/
void aggiungiNaufrago(Partita *p, int ps);

/**
 * @brief Rimuove un naufrago all'interno della lista quando questo termina i PS e sistema i collegamenti tra gli elementi della lista
 * @param p Partita che contiene al suo interno la lista dei naufraghi
 * @param id L'identificatore del naufrago da rimuovere
 * 
*/
void rimuoviNaufrago(Partita *p, int id);

/**
 * @brief Funzione che svuota completamente la lista dei naufraghi
 * @param p Partita che contiene al suo interno la lista dei naufraghi
 * 
*/
void liberaLista(Partita *p);

/**
 * @brief Funzione che mostra il menu principale di avvio del gioco, gestendo l'inserimento del morse sos per i trucchi (intanto la metto qua)
 * @param p Partita, che contiene i dati del gioco da avviare
 * @return true per iniziare la partita, false per uscire dal programma
 *
*/
bool menuPrincipale(Partita *p);



#endif
