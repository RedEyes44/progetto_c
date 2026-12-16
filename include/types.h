/**
 * @file types.h
 * @brief Strutture e tipi di dato principali e costanti globali.
 * @author Riccardo Tonetto, Luca Gaffo, Cristiano Zia, Francesco Pop Alessandro
 */

#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>


#define DIM_MAPPA 9 /**< Dimensione della mappa (9X9) */
#define CENTRO_MAPPA 4 /**< Posizione dell'accampamento (4X4) */
#define MAX_SALUTE 10 /**< Salute massima del naufrago */
#define SALUTE_MIN_AZIONE 3 /**< Salute minima per iniziare una spedizione o raccogliere risorse */
#define SALUTE_NAUFRAGO_NUOVO 6 /**< Salute di un nuovo naufrago trovato sulla spiaggia*/
#define MAX_PASSI 8 /**< Numero di passi massimi in una spedizione */
#define MAX_GIORNI 30 /**< Massimo di giorni per finire il gioco */
#define DIM_CODICE_FARO 4 /**< Cifre del codice del faro */
#define MAX_TENTATIVI_FARO 8 /**< Numero massimo di tentativi */
#define MAX_NAUFRAGHI 20 /**< Numero massimo di naufraghi che si possono settare con i trucchi */

/**
 * @brief Tipi di terreno possibili per la singola casella della mappa.
 */

typedef enum Terreno{

	ACCAMPAMENTO, /**< Casella dell'Accampamento (il centro)*/
	SPIAGGIA, /**< Casella Spiaggia (tutto il bordo) */
	FORESTA, /**< Casella Foresta (casuale) */
	PALUDE, /**< Casella Palude (casuale) */
	COLLINA, /**< Casella Collina (casuale) */
	SORGENTE, /**< Casella Sorgente (casuale, ce ne dev'essere almeno una per partita) */
	SENTIERO, /**< Casella Sentiero (casuale) */
	FARO, /**< Casella Evento Speciale Faro (casuale, ce ne dev'essere uno per partita) */
	RELITTO, /**< Casella Evento Speciale Relitto (casuale, ce ne dev'essere uno per partita) */
	GROTTA, /**< Casella Evento Speciale Grotta (casuale, ce ne dev'essere una per partita)*/
	TANA /**< Casella Evento Speciale Tana del Giaguaro (casuale, ce ne dev'essere una per partita)*/

}Terreno;

/**
 * @brief Stato per la singola casella.
 */

typedef enum Stato_Casella{

	NASCOSTA, /**< Caselle con ?*/
	RIVELATA, /**< Lettera minuscola, vista da una collina o tramite un sentiero*/
	VISITATA  /**< Lettera maiuscola, un naufrago ci è "passato sopra"*/


}Stato_Casella;


/**
 * @brief Struttura del singolo naufrago, servirà per la squadra dei naufraghi.
 */
typedef struct Naufrago{

	int id;                 /**< Identificatore unico del naufrago */
	int salute;             /**<  Punti salute del naufrago*/
	struct Naufrago *next;  /**<  Puntatore al naufrago successivo nella squadra*/

}Naufrago;

/**
 * @brief Struttura per la singola casella della mappa.
 */

typedef struct Casella{

	Terreno terreno;   /**< Tipo di terreno della casella*/
	Stato_Casella stato; /**< Stato di visibilità della casella*/  
	bool evento_completato;  /**< Se il terreno non prevede un evento, passa a true appena la casella viene calpestata*/


}Casella;

/**
 * @brief Struttura del magazzino, con tutti i consumabili, i materiali e gli oggetti speciali
 * 
 */


typedef struct Magazzino{

	int cibo; /**<  Quantita' di cibo (consumabili) */
	int acqua; /**<  Quantita' di acqua (consumabili)*/
	int legna; /**<  Quantita' di legna (materiali)*/
	int corda;  /**<  Quantita' di corde (materiali)*/
	bool olio; /**<  Olio ottenuto (elementi chiave del faro)*/
	bool lente; /**<  Lente ottenuta (elementi chiave del faro)*/
	bool chiave; /**<  Chiave ottenuta (elementi chiave del faro)*/
	bool rete; /**< Rete costruita (oggetti "raccoglitori" fabbricabili). Se e' a true, +1 di cibo per ogni fase Sera*/
	bool cisterna;  /**< Cisterna costruita (oggetti "raccoglitori" fabbricabili). Se e' a true, +1 di acqua ad ogni fase Sera*/

}Magazzino;

/**
 * @brief Struttura della partita. Contiene tutte le variabili che mutano nel tempo.
 * 
 *  */



typedef struct Partita{

	int giorno_corrente; /**< Giorno corrente, se supera 30, la partita è persa */

	Naufrago *squadra;  /**< Puntatore alla testa della lista dinamica della squadra */

	int count_id_naufraghi;  /**<  Tiene traccia dell'id dell'ultimo naufrago arrivato. 
	Ogni volta che si aggiunge un naufrago viene incrementato (così facendo, se ad esempio il naufrago 4 muore, il nuovo naufrago non avrà come numero il 4 ma il 5)  */

	Casella mappa[DIM_MAPPA][DIM_MAPPA];  /**< La matrice della mappa, di dimensione 9X9 */

	Magazzino magazzino;  /**< Magazzino delle risorse */

	bool sorgente;  /**< Se è true, la raccolta all'accampamento fornisce +2 acqua in magazzino ad ogni azione "raccogli risorse" */

	int codice_faro[DIM_CODICE_FARO];  /**< Array con le 4 cifre del codice del faro */

	bool trucchi_attivi;  /**< Flag generico per i trucchi */
	
	bool trucco_mostra_caselle; /**< Flag per indicare se è attivo il trucco di rivelare le caselle */
	
	bool missione_finale; /**< Flag per indicare se è disponibile la missione finale. Di default è falso, può diventare vero dall'inizio grazie ai trucchi oppure in partita trovando i tre oggetti speciali */
	
	int num_naufraghi_iniziale; /**< Numero iniziale di naufraghi presenti, di default 4, cambia se ci sono i trucchi */
	
	int salute_naufraghi_iniziale; /**< Numero iniziale dei ps dei naufraghi. Di default 10, può cambiare con i trucchi */
	
	bool vittoria; /**< Flag per indicare se la partita è stata vinta, di default false, diventa true in caso di vittoria */


}Partita;


 
#endif
