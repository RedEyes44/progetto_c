/**
 * @file utils.h
 * @brief Funzioni di utilit? del gioco
 * @author Francesco Pop Alessandro
*/

#ifndef UTILS_H
#define UTILS_H

/**
 * @brief Legge un carattere da tastiera ma considera solamente il primo carattere inserito, ignorando tutto il resto
 * @details Esempio: se l'utente, quando deve muovere un naufrago in spedizione, scrive "ww" per sbaglio, la funzione considera solo la prima "w", evitando problemi
 * @return Carattere inserito dall'utente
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
 * 
 */

void leggiCodiceFaro(int tentativo[]);

int leggiNaturale(void);

/**
 * @brief Ripulisce il terminale, indipendentemente dal sistema operativo
 * 
 */

void pulisciSchermo(void);

#endif
