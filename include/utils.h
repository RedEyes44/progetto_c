/**
 * @file utils.h
 * @brief Funzioni di utilita' del gioco
 * @author Francesco Pop Alessandro
*/

#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include "types.h"

/**
 * @brief Legge un carattere da tastiera ma considera solamente il primo carattere inserito, ignorando tutto il resto
 * @details Esempio: se l'utente, quando deve muovere un naufrago in spedizione, scrive "ww" per sbaglio, la funzione considera solo la prima "w", evitando problemi
 * @return Carattere inserito dall'utente oppure '\0' in caso di EOF e per la relativa gestione
 */

char leggiChar(void);

/**
 * @brief Funzione che permette di pulire dai caratteri in eccesso il contenuto del buffer
 * 
*/

void pulisciBuffer(void);

/**
 * @brief Legge esclusivamente [Si/No] oppure [s/n] dall'utente, riproponendo la richiesta dell'input finche' la risposta dell'utente non e' valida
 * @return True se la risposta e' Si/s, False se e' No/n
 */

bool leggiSiNo(void);

/**
 * @brief Legge il tentativo dell'utente per indovinare il codice del faro
 * @param tentativo Array che conterra' le cifre che verranno inserite dall'utente durante un tentativo
 */

void leggiCodiceFaro(int tentativo[]);

/**
 * @brief Permette di leggere un numero naturale attraverso una stringa in input alla scanf, richiedendone l'inserimento se la stringa non e' valida
 * @details Se l'utente inserisce stringhe come 1c2, essa non sara' considerata valida e verra' richiesta di nuovo. La stringa, dunque, deve contenere solamente cifre per poter essere convertita in int
 * @return Un intero >=0 oppure -1 in caso di EOF per la conseguente gestione
 */

int leggiNaturale(void);

/**
 * @brief Ripulisce il terminale, indipendentemente dal sistema operativo
 * 
 */

void pulisciSchermo(void);

/**
 * @brief Stampa tutte le risorse del magazzino
 * @param p Partita di riferimento
 *
 * 
 */

void stampaMagazzino(Partita *p);
#endif
