/**
 * @file camp.c
 * @brief Funzioni per la gestione dell'accampamento e della squadra
 * @author Gaffo Luca
*/

#include "types.h"
#include "camp.h"
#include "events.h"
#include "utils.h"
#include "map.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

/**
 * @brief Funzione che mostra i nomi di chi ha lavorato al progetto del gioco
 *
*/
static void mostraCrediti(void);

/**
 * @brief Funzione che permette di impostare un valore personalizzato dei ps che i naufraghi hanno ad inizio partita
 * @param p Partita, che contiene i dati del gioco da avviare
 *
*/
static void impostaSalute(Partita *p);

/**
 * @brief Funzione che permette di impostare un numero personalizzato di naufraghi disponibili ad inizio partita
 * @param p Partita, che contiene i dati del gioco da avviare
 *
*/
static void numeroNaufraghi(Partita *p);

/**
 * @brief Funzione che permette di impostare un numero personalizzato di collezionabili presenti in magazzino ad inizio partita e di avere gia' le strutture avanzate
 * @param p Partita, che contiene i dati del gioco da avviare
 *
*/
static void impostaMagazzino(Partita *p);

/**
 * @brief Funzione che permette di rivelare o meno le caselle della mappa gia' all'inizio della partita
 * @param p Partita, che contiene i dati del gioco da avviare
 *
*/
static void rivelaCaselle(Partita *p);

/**
 * @brief Funzione che permette di rendere disponibile sin dal primo turno la missione finale da superare per vincere il gioco
 * @param p Partita, che contiene i dati del gioco da avviare
 *
*/
static void sbloccaMissioneFinale(Partita *p);

/**
 * @brief Funzione che dal menu principale permette di mostrare il menu dei trucchi
 * @param p Partita, che contiene i dati del gioco da avviare
 *
*/
static void menuTrucchi(Partita *p);

/**
 * @brief Funzione che permette di poter avanzare alla fase di sera della giornata e completare le operazioni associate
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void faseSera(Partita *p);

/**
 * @brief Funzione che conta il numero di naufraghi presenti in squadra
 * @param p Partita, che contiene i dati della partita in corso
 * @return acc il numero di naufraghi in squadra
 *
*/
static int contaNaufraghi(Partita *p);

/**
 * @brief Funzione che permette di visualizzare a schermo gli strumenti chiave ottenuti
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void stampaStrumentiChiave(Partita *p);

/**
 * @brief Funzione che permette di visualizzare la presenza di elementi che producono bonus extra 
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void stampaExtra(Partita *p);

/**
 * @brief Funzione che permette di poter visualizzare lo stato della partita in corso (giornata, condizioni dei naufraghi in squadra, materiale in magazzino, oggetti trovati e oggetti costruibili)
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void visualizzaStato(Partita *p);

/**
 * @brief Funzione che permette di poter visualizzare lo stato della partita in corso in breve
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void statoBreve(Partita *p);

/**
 * @brief Funzione che permette di poter visualizzare le condizioni dei naufraghi della squadra scorrendo la lista concatenata
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void stampaStatoSquadra(Partita *p);

/**
 * @brief Funzione che permette di verificare se ci sono naufraghi che possono essere curati con l'infuso di erbe
 * @param p Partita, che contiene i dati della partita in corso
 * @return true se c'e' almeno un naufrago da poter curare, false altrimenti
 *
*/
static bool curaPossibile(Partita *p);

/**
 * @brief Funzione che permette di poter cercare nella lista, a partire dall'id, il naufrago che si intende curare con l'infuso di erbe
 * @param p Partita, che contiene i dati della partita in corso
 * @param id l'id del naufrago da cercare
 * @return 0 se il naufrago con quell'id esiste, 1 se esso esiste ma non puo' essere curato perche' ha salute piena, 2 se non esiste
 *
*/
static int cercaNaufragoCura(Partita *p, int id);

/**
 * @brief Funzione che permette di curare con l'infuso un naufrago della squadra
 * @param n il puntatore al naufrago da curare
 *
*/
static void curaNaufrago(Naufrago *n);

/**
 * @brief Funzione del menu del laboratorio del magazzino, che permette di costruire oggetti e materiali a partire dall'equipaggiamento del magazzino
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void laboratorio(Partita *p);

/**
 * @brief Funzione che permette di implementare l'azione di riposo dei naufraghi della squadra, che permette loro di recuperare 3 PS
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void riposoNaufraghi(Partita *p);

/**
 * @brief Funzione che permette di implementare l'azione della raccolta delle risorse nelle vicinanze dell'accampamento
 * @param p Partita, che contiene i dati della partita in corso
 *
*/
static void raccogliRisorse(Partita *p);

/**
 * @brief Funzione di utilita' che permette di ritardare di un secondo l'azione successiva del programma
 *
*/
static void attendiSecondo(void);

/**
 * @brief Funzione che permette di verificare se sono presenti le condizioni per intraprendere una spedizione con un naufrago
 * @param p Partita, che contiene i dati della partita in corso
 * @return true se e' presente almeno un naufrago che ha i PS per andare in spedizione, false se questa condizione non e' rispettata
 *
*/
static bool spedizionePossibile(Partita *p);

/**
 * @brief Funzione che restituisce il puntatore al naufrago che viene scelto per andare in missione
 * @param p Partita, che contiene i dati della partita in corso
 * @param id ovvero l'identificatore del naufrago che si vuole utilizzare
 * @return n, ovvero il puntatore al naufrago se esso e' disponibile per andare in missione, NULL se invece non e' utilizzabile
 *
*/
static Naufrago * ottieniNaufragoId(Partita *p, int id);

/**
 * @brief Funzione che permette di scegliere quale naufrago verra' utilizzato per andare in spedizione
 * @param p Partita, che contiene i dati della partita in corso
 * @return true se la spedizione termina con la vittoria del giocatore, false se invece si deve proseguire con la fase di sera successiva
 *
*/
static bool preliminareSpedizione(Partita *p);

void inizializzaPartita(Partita *p){
	p->giorno_corrente = 1;                       //imposto a 1 il giorno corrente
	p->count_id_naufraghi = 1;                    //imposto a 1 il contatore dei naufraghi, mi serve per dopo
	p->squadra = NULL;                            //imposto a NULL il puntatore della lista
	p->missione_finale = false;                   //imposto a false il flag per la missione finale
	p->num_naufraghi_iniziale = 4;                //imposto al default 4 il numero di naufraghi iniziale
	p->salute_naufraghi_iniziale = MAX_SALUTE;    //imposto al default MAX_SAlUTE la salute iniziale dei naufraghi
	p->sorgente = false;                          //imposto a false il flag della scoperta della sorgente
	p->magazzino.cisterna = false;                //imposto a false il flag della costruzione della cisterna
	p->trucchi_attivi = false;                    //imposto a false il flag dei trucchi attivi
	p->trucco_mostra_caselle = false;             //imposto a false il flag del trucco mostra caselle
	p->magazzino.chiave = false;                  //imposto a false i flag dell'acquisizione dei materiali della missione finale, ovvero chiave, lente e olio
	p->magazzino.lente = false;
	p->magazzino.olio = false;
	p->magazzino.rete = false;                    //imposto a false il flag della costruzione della rete
	p->magazzino.acqua = 8;                       //imposto al valore di default l'equipaggiamento del magazzino, ovvero 8 unita' di acqua e cibo e 0 unita' di corda e legna
	p->magazzino.cibo = 8;
	p->magazzino.corda = 0;
	p->magazzino.legna = 0;
	p->vittoria = false;                          //imposto a false il flag di stato della partita. Vuol dire che non si ha ancora vinto
	generaCodiceFaro(p);                          //gerero il codice del faro con la funzione ad hoc
}

void inizializzaLista(Partita *p){
	int i;
	
	for(i = 0; i < p->num_naufraghi_iniziale; i++){
		aggiungiNaufrago(p, p->salute_naufraghi_iniziale);          //ciclo per per aggiungere i naufraghi di partenza
	}
	
	return;
}

void aggiungiNaufrago(Partita *p, int ps){
	Naufrago *n = malloc(sizeof(Naufrago));
	
	if(n == NULL){
		exit(1);                     //errore nell'allocazione della memoria per il naufrago. Il programma si interrompe
	}
	
	n->id = p->count_id_naufraghi;   //assegno come identificatore del naufrago quello del naufrago corrente
	//controllo sui ps per verificare che non si superi il limite massimo dei ps se l'utente con i trucchi sceglie di giocare con meno ps del normale (es 5)
	if(ps > MAX_SALUTE){
		//se ps supera il valore massimo consentito (10), viene riportato al tetto massimo
		n->salute = MAX_SALUTE;
	}else{
		n->salute = ps;
	} 
	n->next = NULL;                  //imposto a NULL il puntatore al naufrago successivo
	p->count_id_naufraghi++;         //incremento il contatore per l'id del naufrago successivo
	
	if(p->squadra == NULL){
		p->squadra = n;
	}else{
		Naufrago *aus = p->squadra;   //salvo in un puntatore ausiliario la testa della lista squadra
		while(aus->next != NULL){
			aus = aus->next;          //scorro la lista ed esco quando il puntatore al successivo naufrago e' uguale a NULL
		}
		aus->next = n;                //a quel punto sovrascrivo quel puntatore a NULL con un puntatore al nuovo ultimo naufrago
	}
	return;
}

void rimuoviNaufrago(Partita *p, int id){
	Naufrago *aus = p->squadra;      //puntatore ausiliario alla testa della lista
	Naufrago *prec = NULL;           //puntatore all'elemento precedente, mi serve per tener traccia di elementi da reincollare nella nuova lista
	while(aus != NULL && aus->id != id){  
	                                 //ciclo nella lista finche' non raggiungo la coda e l'id del mio naufrago non e' uguale a quello da eliminare passato come parametro
		prec = aus;                  //visto che la condizione e' vera aggiorno prec facendolo puntare all'elemento puntato da aus
		aus = aus->next;             //di conseguenza aus punta ora al successivo elemento della lista
	}
	
	if(aus == NULL){                 //ho ciclato fino in fondo alla lista ma non ho mai trovato l'elemento con id desiderato. Esco dalla funzione senza far nulla
		return;
	}
	
	
	if(prec == NULL){               //controllo il valore di prec per vedere se devo fare una estrazione dalla testa o meno
		p->squadra = aus->next;     //caso estrazione testa: assegno come nuova testa della lista il secondo elemento, ovvero quello puntato da aus->next
		free(aus);                  //libero la memoria dell'elemento da eliminare
	}else{
		prec->next = aus->next;     //caso estrazione non da testa: assegno come puntatore next all'elemento puntato da prec quello puntato da aus->next, che sara' NULL in caso di estrazione dalla coda o il puntatore successivo in caso di estrazione dal mezzo della lista
		free(aus);                  //libero la memoria dell'elemento da eliminare
	}
	
	return;
}

void liberaLista(Partita *p){
    Naufrago *aus;
    while(p->squadra != NULL){
        aus = p->squadra;          //mantengo il nodo della lista attuale
        p->squadra = aus->next;    //vado a impostare come nuova testa della lista il successivo elemento. Se il vecchio primo era l'ultimo, ora la testa punta a NULL
        free(aus);                 //libero la memoria dell'elemento da eliminare
    }
}

static Naufrago * ottieniNaufragoId(Partita *p, int id){
	Naufrago *aus = p->squadra;
	Naufrago *daR = NULL;
	bool trovato = false;
	while(aus != NULL && trovato == false){
		if(aus->id == id){
			//ciclo nella lista fino a quando non trovo il naufrago con l'id desiderato
			trovato = true;
			if(aus->salute >= SALUTE_MIN_AZIONE){
				//se esso ha i ps necessari per andare in missione, imposto il puntatore al naufrago, altrimenti resta NULL
				daR = aus;
			}
		}
		aus = aus->next;
	}
	return daR;
}

bool menuPrincipale(Partita *p){
	char morse[] = {'.', '.', '.', '-', '-', '-', '.', '.', '.'};  //array che contiene la sequenza di cio' che va digitato per abilitare i trucchi
	int acc = 0;  //accumulatore per contare l'inserimento della sequenza di caratteri
	char opz = '\0', esci = '3'; 
	
	p->trucchi_attivi = false;   //ad inizio partita il flag dei trucchi deve essere settato a false
	
	do{
		
		//stampa a schermo gli elementi del menu
		printf("Menu principale del gioco \n");
		printf("1. Nuova partita \n");
		printf("2. Crediti \n");
		//se non sono ancora stati attivati mostra solo l'esci, altrimenti mostra anche l'accesso ai trucchi
		if(p->trucchi_attivi == false){
			printf("3. Esci \n");
		}else{
			printf("3. Trucchi \n");
			printf("4. Esci \n");
		}
		printf("Seleziona una delle opzioni del menu [1 - %c]: ", esci);
		opz = leggiChar();
		if(opz=='\0') return false;

		pulisciSchermo();
		
		
		//verifico se il carattere inserito corrisponde all'attuale della sequenza morse o se gia' si e' richiesto i trucchi. Se si incremento il contatore
		if(p->trucchi_attivi == false){
			if(opz == morse[acc]){
				acc++;
				if(acc == 9){
					//se il contatore raggiunge il valore 9 abilito la possibilita' di usare i trucchi
					p->trucchi_attivi = true;
					esci = '4';
				}
			}else{
				//altrimenti lo riporto a 0 e bisogna ripartire con la sequenza
				acc = 0;
			}
		}
		
		if(opz == '2'){
			mostraCrediti();  //chiama la funzione che mostra i nomi di chi ha lavorato al programma
		}else{
			if(opz == '3' && opz != esci){
				menuTrucchi(p);  //chiama la funzione che va ad attivare i trucchi
			}
		}
		
	}while(opz != '1' && opz != esci);
	
	if(opz == '1'){
		return true;
	}else if(opz == esci){
		printf("Uscita dal gioco \n");
		return false;    //fine del programma, si e' chiesto di uscire
	}else{
		exit(1); //qualche errore, esco dal programma
	}
	
}

static void mostraCrediti(void){
	printf("***CREDITI GIOCO***\n\n");
	printf("\t** Luca Gaffo: Modulo Accampamento, Squadra, Laboratorio e i vari Menu **\t\n");
	printf("\t** Riccardo Tonetto: Modulo Mappa Procedurale e Gestione Spedizione **\t\n");
	printf("\t** Cristiano Zia: Modulo Eventi, Combattimenti e Eventi Speciali **\t\n");
	printf("\t** Francesco Pop Alessandro: Modulo Flusso di Gioco e Revisione Finale **\t\n\n");
	return;
}

static void impostaSalute(Partita *p){
	int ps;
	bool errore = false;
	do{
		if(errore) printf("Valore fuori dai limiti!\n");

		printf("Inserisci il numero di ps (tra %d e %d compresi) che i naufraghi devono avere di default ad inizio partita: ", SALUTE_MIN_AZIONE, MAX_SALUTE);
		ps = leggiNaturale(); 

		errore = true; //errore viene messa a prescindere a true: se la condizione del do-while salta, il messaggio di errore non verra' mai stampato


		if(ps==-1) return;


	}while(ps < SALUTE_MIN_AZIONE || ps > MAX_SALUTE);
	//assegno come valore iniziale dei ps dei miei naufraghi quello scelto dall'utente
	p->salute_naufraghi_iniziale = ps;
	return;
}

static void numeroNaufraghi(Partita *p){
	int num;
	bool errore = false;
	do{

		if(errore) printf("Valore fuori dai limiti!\n");

		printf("Inserisci il numero di naufraghi (tra 1 e %d compresi) che desideri di avere di default ad inizio partita: ", MAX_NAUFRAGHI);
		num = leggiNaturale();

		errore = true; //errore viene messa a prescindere a true: se la condizione del do-while salta, il messaggio di errore non verra' mai stampato


		if(num==-1) return;

	}while(num<1 || num>MAX_NAUFRAGHI);
	//assegno come valore iniziale del numero dei miei naufraghi quello scelto dall'utente
	p->num_naufraghi_iniziale = num;
	return;
}

static void impostaMagazzino(Partita *p){
	int cibo, acqua, legna, corda, rete, cisterna;
	

	printf("Inserisci nell'ordine la quantita' [>=0] di oggetti desiderati ad inizio partita: \n");
		
	printf("1 -> [cibo]: "); cibo = leggiNaturale(); if(cibo==-1) return;

	printf("2 -> [acqua]: "); acqua = leggiNaturale(); if(acqua==-1) return;

	printf("3 -> [legna]: "); legna = leggiNaturale(); if(legna==-1) return;

	printf("4 -> [corda]: "); corda = leggiNaturale(); if(corda==-1) return;

	bool errore = false;

	do{ if(errore) printf("Valore fuori dai limiti! Reinserire: \n"); printf("5 -> [rete - max 1]: "); rete = leggiNaturale();   if(rete==-1) return; errore = true; }while(rete!=0 && rete!=1);

	errore = false;

	do{ if(errore) printf("Valore fuori dai limiti! Reinserire: \n"); printf("6 -> [cisterna - max 1]: ");  cisterna = leggiNaturale();  if(cisterna==-1) return; errore = true; }while(cisterna!=0 && cisterna!=1);

		
	p->magazzino.acqua = acqua;
	p->magazzino.legna = legna;
	p->magazzino.corda = corda;
	p->magazzino.rete = rete;
	p->magazzino.cisterna = cisterna;
	p->magazzino.cibo = cibo;
	printf("Impostazione dei valori avvenuta con successo. Si ritorna al menu dei trucchi \n");
			
		
	
	return;
}

static void rivelaCaselle(Partita *p){
	int attivo;
	bool errore = false;

	do{
		if(errore) printf("Valore fuori dai limiti!\n");
		printf("Inserisci 1 per rivelare le caselle della mappa, 0 per mantenerle nascoste: ");
		attivo = leggiNaturale();

		errore = true; //errore viene messa a prescindere a true: se la condizione del do-while salta, il messaggio di errore non verra' mai stampato

		if(attivo==-1) return;

	}while(attivo != 0 && attivo != 1);
	//salvo la scelta dell'utente riguardo alla volonta' di rivelare o meno all'inizio della partita le caselle della mappa
	p->trucco_mostra_caselle = attivo; 
	return;
}

static void sbloccaMissioneFinale(Partita *p){
	int attivo;

	bool errore = false;

	do{
		if(errore) printf("Valore fuori dai limiti!\n");

		printf("Inserisci 1 per sbloccare la missione finale, 0 per lasciarla da sbloccare: ");
		attivo = leggiNaturale();

		errore = true;

		if(attivo == -1) return;

	}while(attivo != 0 && attivo != 1);
	
	if(attivo == 1){
		//se l'utente ha scelto di rendere disponibile sin da subito la missione finale rendo disponibile i materiali necessari nell'inventario e attivo il flag dedicato
		p->magazzino.lente = true;
		p->magazzino.olio = true;
		p->magazzino.chiave = true;
		p->missione_finale = true;
	}else{
		//altrimenti si riporta alla situazione normale, ovvero che la missione va sbloccata giocando col passare dei turni
		p->magazzino.lente = false;
		p->magazzino.olio = false;
		p->magazzino.chiave = false;
		p->missione_finale = false;
	}
	return;
}

static void menuTrucchi(Partita *p){
	int opz;
	
	do{
		printf("Menu trucchi: \n");
		printf("1. Imposta i PS iniziali dei naufraghi \n");
		printf("2. Imposta il numero iniziale dei naufraghi \n");
		printf("3. Imposta le quantita' del magazzino \n");
		printf("4. Rivela le caselle della mappa di gioco \n");
		printf("5. Sblocca la missione finale \n");
		printf("6. Esci \n");
		printf("Seleziona una delle opzioni del menu [1 - 6]: ");
		
		opz = leggiNaturale();

		pulisciSchermo();

		if(opz == -1) return;
		
		
		
		if(opz == 1){
			//chiamo la funzione che permette di impostare i ps iniziali dei naufraghi
			impostaSalute(p);
		}else if(opz == 2){
			//chiamo la funzione che permette di impostare il numero iniziale di naufraghi
			numeroNaufraghi(p);
		}else if(opz == 3){
			//chiamo la funzione che permette di impostare le quantita' iniziale dell'equipaggiamento
			impostaMagazzino(p);
		}else if(opz == 4){
			//chiamo la funzione che permette di impostare la rivelazione o meno delle caselle della mappa ad inizio partita
			rivelaCaselle(p);
		}else if(opz == 5){
			//chiamo la funzione che permette di impostare come disponibile da subito o meno la missione finale
			sbloccaMissioneFinale(p);
		}else if(opz == 6){
			//esco dal menu trucchi
			printf("Uscita dal menu trucchi \n");
		}else{
			//input inserito non valido: avviso l'utente con un messaggio
			printf("Input inserito non valido \n");
		}
		
	}while(opz != 6);
	//se opz = 6 vuol dire che l'utente desidera uscire dal menu trucchi, quindi termina l'esecuzione della funzione	
	return;
}

static void faseSera(Partita *p){
	//inizializzo i miei due puntatori ausiliari per scorrere la lista dei naufraghi
	Naufrago *aus = p->squadra; 
	Naufrago *aus2 = NULL;
	while(aus != NULL){
		//se in magazzino c'e' acqua per il naufrago, egli la beve, quindi si decrementa di uno la quantita'. Altrimenti il naufrago perde 2 ps
		if(p->magazzino.acqua > 0){
			p->magazzino.acqua--;
		}else{
			printf("ACQUA FINITA! Il naufrago %d perde 2 PS...\n", aus->id);

			aus->salute = aus->salute - 2;
		}
		
		if(p->magazzino.cibo > 0){
			p->magazzino.cibo--;
		}else{
			printf("CIBO FINITO! Il naufrago %d perde 2 PS...\n", aus->id);

			aus->salute = aus->salute - 2;
		}
		
		//se il naufrago non supera la notte visto che non ha ps a sufficienza avviso l'utente della scomparsa e libero la sua cella in memoria.
		//in ogni caso si passa o per l'aggiornamento della lista con la funzione rimuoviNaufrago o esplicitamente al naufrago successivo
		if(aus->salute <= 0){
			aus2 = aus->next;
			printf("Il naufrago %d non ha superato la notte ed e' morto... \n", aus->id);
			rimuoviNaufrago(p, aus->id);
			aus = aus2;
		}else{
			aus = aus->next;
		}
	}
	
	//verifico se cisterna e rete sono presenti. Se si, aggijngo un'unita' di acqua e di cibo, altrimenti non succede nulla
	if(p->magazzino.cisterna == true){
		printf("BONUS CISTERNA! +1 acqua\n");
		p->magazzino.acqua++;
	}
	if(p->magazzino.rete == true){
		printf("BONUS RETE DA PESCA! +1 cibo\n");
		p->magazzino.cibo++;
	}
	
	//se la squadra ha almeno un'unita' incremento il contatore dei giorni e si passa alla giornata successiva
	if(p->squadra != NULL){
		p->giorno_corrente++;
	}
	return;
}

static int contaNaufraghi(Partita *p){
	Naufrago *aus = p->squadra;
	int acc = 0;
	while(aus != NULL){
		//aumento di uno l'accumulatore dei naufraghi
		aus = aus->next;
		acc++;
	}
	return acc;
}

static void stampaStrumentiChiave(Partita *p){
	bool trovati = false;
	printf("Strumenti chiave trovati:\n");
	//controllo con degli if se i vari strumenti chiave sono presenti o meno
	if(p->magazzino.chiave == true){
		printf("\t->Chiave del faro\n");
		trovati = true;
	}
	if(p->magazzino.lente == true){
		printf("\t->Lente del faro\n");
		trovati = true;
	}
	if(p->magazzino.olio == true){
		printf("\t->Olio della lampada\n");
		trovati = true;
	}
	if(trovati == false){
		printf("\t->nessuno\n");
	}
	printf("\n");
	return;
}

static void stampaExtra(Partita *p){
	//controllo con degli if se i vari elementi extra sono presenti o meno
	if(p->sorgente == true){
		printf("Sorgente trovata \n");
	}else{
		printf("Sorgente non trovata \n");
	}
	if(p->magazzino.cisterna == true){
		printf("Cisterna costruita \n");
	}else{
		printf("Cisterna non costruita \n");
	}
	if(p->magazzino.rete == true){
		printf("Rete per pesci costruita \n");
	}else{
		printf("Rete per pesci non costruita \n");
	}
	return;
}

static void visualizzaStato(Partita *p){
	
	printf("STATO PARTITA: \n");
	printf("Giorno %d di %d\n", p->giorno_corrente, MAX_GIORNI);  //specifico il giorno attuale
	
	printf("Naufraghi rimanenti: \n");
	stampaStatoSquadra(p);
	
	//mostro quante unita' di ogni strumento sono presenti nel magazzino
	printf("Materiali in magazzino: %d acqua, %d cibo, %d corda, %d legna; \n", p->magazzino.acqua, p->magazzino.cibo, p->magazzino.corda, p->magazzino.legna);
	
	//faccio vedere quali strumenti collezionabili sono stati gia' trovati
	stampaStrumentiChiave(p);
	
	//si avvisa l'utente se ha gia' costruito cisterna e rete e trovato la sorgente o meno
	stampaExtra(p);
	
	return;
}

static void statoBreve(Partita *p){
	//stampo il giorno corrente, i materiali in magazzino e che strumenti chiave sono presenti
	printf("Giorno %d di %d - Naufraghi rimanenti: %d \n", p->giorno_corrente, MAX_GIORNI ,contaNaufraghi(p));
	printf("Materiali in magazzino: %d acqua, %d cibo, %d corda, %d legna; \n", p->magazzino.acqua, p->magazzino.cibo, p->magazzino.corda, p->magazzino.legna);
	stampaStrumentiChiave(p);
	return;
}

static void stampaStatoSquadra(Partita *p){
	Naufrago *aus = p->squadra;
	while(aus != NULL){
		//per ogni naufrago vado a mostrare il suo identificatore e i suoi ps
		printf("Naufrago %d - PS rimanenti: %d \n", aus->id, aus->salute);
		aus = aus->next;
	}
	return;
}

static bool curaPossibile(Partita *p){
	Naufrago *aus = p->squadra;
	bool flag = false;
	while(aus != NULL && flag == false){
		//se almeno un naufrago non ha ps massimi imposto il flag a true e si puo' procedere con la creazione dell'infuso
		if(aus->salute < MAX_SALUTE){
			flag = true;
		}
		aus = aus->next;
	}
	return flag;
}

static void curaNaufrago(Naufrago *n){
	int cura = (rand() % 6) + 1;
	n->salute = n->salute + cura;
	if(n->salute > MAX_SALUTE){
		n->salute = MAX_SALUTE;
	}
	//ho estratto il numero casuale e ho curato del tot di ps estratti il naufrago, nel limite del tetto dei ps massimo
	printf("L'infuso di erbe cura il naufrago %d di %d PS: PS attuali del naufrago: %d \n", n->id, cura, n->salute);
	return;
}

static int cercaNaufragoCura(Partita *p, int id){
	Naufrago *aus = p->squadra; int stato = 2;
	//ciclo nella lista fino a quando non trovo il naufrago con id richiesto
	while(aus != NULL && stato == 2){
		if(aus->id == id){
			//lo ho trovato, verifico che possa essere curato. Se si avviene il processo di cura
			if(aus->salute < MAX_SALUTE){
				curaNaufrago(aus);
				stato = 0;
			}else{
				//altrimenti si interrompe solo il ciclo nella lista e si chiede all'utente di provare un naufrago diverso, visto che esso ha i ps massimi
				stato = 1;
			}
		}
		aus = aus->next;
	}
	return stato;
}

static void laboratorio(Partita *p){
	int opz, numNaufrago;
	
	do{
		printf("Menu del laboratorio: \n");
		printf("1. Costruisci una corda [richiede 2 di Legna]\n");
		printf("2. Crea un infuso curativo [richiede 2 di Cibo]\n");
		printf("3. Costruisci la rete per pesci [richiede 2 di Legna e 2 di Corda] [ATTENZIONE: costruzione singola] \n");
		printf("4. Costruisci la cisterna per l'acqua [richiede 4 di Legna e 1 di Corda] [ATTENZIONE: costruzione singola] \n");
		printf("5. Esci \n");

		printf("***RIEPILOGO RISORSE***\n");

		stampaMagazzino(p);

		printf("\n\n");

		printf("Seleziona una delle opzioni del menu [1 - 5]: ");
		
		opz = leggiNaturale();

		pulisciSchermo();
		
		if(opz == -1) return;
		
		if(opz == 1){
			//si e' scelto di costruire una corda: prima di tutto verifico che ci siano le risorse necessarie
			if(p->magazzino.legna >= 2){
				//si hanno almeno due unita' di legna: le trasformo in una corda
				p->magazzino.legna = p->magazzino.legna - 2;
				p->magazzino.corda++;
				printf("Corda creata con successo \n");
			}else{
				//non si hanno le due di legna, quindi avviso l'utente dell'errore
				printf("Creazione corda fallita, non si possiede la legna a sufficienza [2 unita'] \n");
			}
		}else if(opz == 2){
			//si e' scelto di creare l'infuso curativo
			//controllo di avere le risorse necessarie
			if(p->magazzino.cibo >= 2){
				//le ho, controllo se ha senso creare l'infuso
				if(curaPossibile(p) == true){
					//c'e' almeno un naufrago che puo' essere curato, quindi posso creare l'infuso
					p->magazzino.cibo = p->magazzino.cibo - 2;
					int stato = 2;
					do{
						//si chiede all'utente di inserire l'identificatore del naufrago da curare
						stampaStatoSquadra(p);
						printf("Inserisci l'ID del naufrago che si vuole curare: ");
						numNaufrago = leggiNaturale();
						if(numNaufrago==-1){
							return;
						}else{
							stato = cercaNaufragoCura(p, numNaufrago);
							if(stato == 2){
								printf("Identificatore inserito non valido \n");
							}else if(stato == 1){
								printf("Naufrago con salute piena, l'azione non ha effetto \n");
							}
						}
						//si continua fino a quando non si trova il naufrago da curare e avviene il processo di cura
					}while(stato != 0);
				}else{
					printf("Creazione infuso fallita, non ci sono naufraghi da poter curare, sono tutti a salute piena \n");
				}
			}else{
				printf("Creazione infuso fallita, non si possiede cibo a sufficienza [2 unita'] \n");
			}
		}else if(opz == 3){
			//si e' scelto di costruire la rete per pesci. Verifico se ci sono le condizioni per costruirla
			if(p->magazzino.rete == true){
				//si ha gia' la rete, la costruzione fallisce di conseguenza
				printf("Errore, rete gia' costruita! \n");
			}else{
				//la rete non e' ancora presente. Verifico se ho i materiali per costruirla
				if(p->magazzino.legna >= 2 && p->magazzino.corda >= 2){
					//li ho. posso costruire la rete
					p->magazzino.legna = p->magazzino.legna - 2;
					p->magazzino.corda = p->magazzino.corda - 2;
					p->magazzino.rete = true;
					printf("Rete per pesci costruita con successo! \n");
				}else{
					//non li ho, la creazione fallisce di conseguenza
					printf("Creazione rete fallita, non si hanno le risorse necessarie [2 unita' di corda] [2 unita' di legna] \n");
				}
			}
		}else if(opz == 4){
			//si e' scelto di costruire la cisterna per l'acqua. Verifico se ci sono le condizioni per costruirla
			if(p->magazzino.cisterna == true){
				//si ha gia' la cisterna, la costruzione fallisce di conseguenza
				printf("Errore, cisterna gia' costruita! \n");
			}else{
				//la cisterna non e' ancora presente. Verifico se ho i materiali per costruirla
				if(p->magazzino.legna >= 4 && p->magazzino.corda >= 1){
					//li ho. posso costruire la cisterna
					p->magazzino.legna = p->magazzino.legna - 4;
					p->magazzino.corda = p->magazzino.corda - 1;
					p->magazzino.cisterna = true;
					printf("Cisterna per l'acqua costruita con successo! \n");
				}else{
					//non li ho, la creazione fallisce di conseguenza
					printf("Creazione cisterna fallita, non si hanno le risorse necessarie [1 unita' di corda] [4 unita' di legna] \n");
				}
			}
		}else if(opz == 5){
			//si ritorna al menu dell'accampamento
			printf("Si ritorna al menu dell'accampamento \n");
		}else{
			//input inserito non valido: avviso l'utente con un messaggio
			printf("Input inserito non valido \n");
		}
		
	}while(opz != 5);
	
		
	return;
}

static void riposoNaufraghi(Partita *p){
	Naufrago *aus = p->squadra;
	while(aus != NULL){
		//ad ogni naufrago sommo tre al numero di ps
		aus->salute = aus->salute + 3;
		if(aus->salute > MAX_SALUTE){
			//se hanno piu' del numero massimo di ps (10 senza trucchi, potenzialmente diverso con), esso viene portato al tetto massimo
			aus->salute = MAX_SALUTE;
		}
		aus = aus->next;
	}
	return;
}

static void raccogliRisorse(Partita *p){
	Naufrago *aus = p->squadra;
	while(aus != NULL){
		//ciclo la lista dei naufraghi. Se hanno piu' di due ps, possono partire in spedizione
		if(aus->salute >= SALUTE_MIN_AZIONE){
			//estraggo il numero random da 1 a 6
			int random = (rand() % 6) + 1;
			//uso uno switch-case per esaminare il caso in base al numero estratto
			printf("Numero estratto: %d \n", random);
			switch(random){
				case 1: 
					aus->salute = aus->salute - 2;
					printf("Il naufrago %d si e' ferito e ha perso 2 PS. Ora ha %d PS \n", aus->id, aus->salute);
					break;
				case 2:
					p->magazzino.legna = p->magazzino.legna + 2;
					printf("Il naufrago %d ha trovato 2 unita' di legna \n", aus->id);
					break;
				case 3:
					p->magazzino.cibo = p->magazzino.cibo + 2;
					printf("Il naufrago %d ha trovato 2 unita' di cibo \n", aus->id);
					break;
				case 4:
					p->magazzino.acqua = p->magazzino.acqua + 2;
					printf("Il naufrago %d ha trovato 2 unita' di acqua \n", aus->id);
					break;
				case 5:
					p->magazzino.cibo = p->magazzino.cibo + 1;
					p->magazzino.acqua = p->magazzino.acqua + 1;
					printf("Il naufrago %d ha trovato 1 unita' di acqua e 1 unita' di cibo \n", aus->id);
					break;
				case 6:
					p->magazzino.cibo = p->magazzino.cibo + 2;
					p->magazzino.acqua = p->magazzino.acqua + 2;
					printf("Il naufrago %d ha trovato 2 unita' di acqua e 2 unita' di cibo \n", aus->id);
					break;
				default:
					break;	
			}
			//faccio attendere un secondo, cosi' da dare un effetto grafico che penso essere carino, quindi sequenzialita' del rientro uno dopo l'altro alla base, mostrando
			//l'esito delle spedizioni in momenti diversi invece che tutte assieme
			attendiSecondo();
		}
		aus = aus->next;
	}
	
	if(p->sorgente == true){
		printf("BONUS SORGENTE: +2 acqua\n");
		p->magazzino.acqua = p->magazzino.acqua + 2;
	}
	
	return;
}

static void attendiSecondo(void){
	time_t inizio = time(NULL);  //time_t tipo specifico per lavorare col tempo
	while(difftime(time(NULL), inizio) < 1){  //controllo la differenza di tempo tra il tempo attuale e quello di partenza, restando bloccati fino a quando non passa un secondo
		//aspetto un secondo...
	}
	return;
}

static bool spedizionePossibile(Partita *p){
	Naufrago *aus = p->squadra;
	bool flag = false;
	while(aus != NULL && flag == false){
		if(aus->salute >= SALUTE_MIN_AZIONE){
			flag = true;
		}
		aus = aus->next;
	}
	return flag;
}

static bool preliminareSpedizione(Partita *p){
	Naufrago* n = NULL;
	int numNaufrago;
	do{
		//si chiede all'utente di inserire l'identificatore del naufrago da mandare in spedizione
		stampaStatoSquadra(p);
		printf("Inserisci l'ID del naufrago da mandare in spedizione: ");
		
		numNaufrago = leggiNaturale();

		if(numNaufrago == -1){
			return false;
		}else{
			n = ottieniNaufragoId(p, numNaufrago);
			if(n == NULL){
				printf("ID naufrago errato o naufrago con meno di %d PS \n", SALUTE_MIN_AZIONE);
			}
		}
		//si continua fino a quando l'utente non sceglie un naufrago eleggibile per la spedizione
	}while(n == NULL);
	bool res = gestisciSpedizione(p, n);
	return res;
}

void menuAccampamento(Partita *p){
	int opz;
	
	do{
		printf("\n\n");

		printf("Menu dell'accampamento: \n");
		statoBreve(p);
		printf("1. Intraprendi una spedizione \n");
		printf("2. Raccogli risorse nelle vicinanze \n");
		printf("3. Riposa \n");
		printf("4. Magazzino, squadra e stato partita \n");
		printf("5. Laboratorio \n");
		printf("6. Esci \n");
		printf("Seleziona una delle opzioni del menu [1 - 6]: ");
		
		opz = leggiNaturale();

		pulisciSchermo();
		
		if(opz == -1) break;
		
		if(opz == 1){
			//controllo che almeno un naufrago sia in condizione di intraprendere una spedizione
			if(spedizionePossibile(p) == true){
				//c'e' almeno un naufrago che puo' andare in spedizione
				bool esito = preliminareSpedizione(p);
				if(esito == false && p->squadra != NULL){
					//vuol dire che non si ha ancora chiuso il gioco
					faseSera(p);
					printf("Giornata corrente terminata \n");
				}else{
					if(esito==true) p->vittoria=true;
				}
			}else{
				printf("Nessun naufrago ha i PS necessari [%d] per poter intraprendere una spedizione \n", SALUTE_MIN_AZIONE);
			}
		}else if(opz == 2){
			if(spedizionePossibile(p)){
				//chiamo la funzione che permette di raccogliere risorse nelle vicinanze dell'accampamento
				raccogliRisorse(p);
				//chiamo la funzione che permette di procedere con la nuova giornata calcolando il nuovo valore dell'equipaggiamento e lo stato dei naufraghi
				faseSera(p);
				printf("Giornata corrente terminata \n");
			}else{
				printf("Nessun naufrago ha i PS necessari [%d] per poter raccogliere risorse \n", SALUTE_MIN_AZIONE);

			}
		}else if(opz == 3){
			//chiamo la funzione che permette di far riposare i miei naufraghi
			riposoNaufraghi(p);
			//chiamo la funzione che permette di procedere con la nuova giornata calcolando il nuovo valore dell'equipaggiamento e lo stato dei naufraghi
			faseSera(p);
			printf("***STATO NAUFRAGHI A FINE GIORNATA: ***\n");
			stampaStatoSquadra(p);
			printf("Giornata corrente terminata \n");
		}else if(opz == 4){
			//chiamo la funzione che permette di visualizzare lo stato della partita, dei naufraghi, del magazzino e dell'equipaggiamento
			visualizzaStato(p);
		}else if(opz == 5){
			//chiamo la funzione che permette di accedere al laboratorio per costruire equipaggiamento
			laboratorio(p);
		}else if(opz == 6){
			printf("Sei sicuro di voler uscire? Cosi' perderai tutti i progressi della partita. [Si/No]: ");
			if(!leggiSiNo()){
				opz = 0;
			}else{
				printf("Fine partita. Ritorno al menu principale \n");
			}
		}else{
			//input inserito non valido: avviso l'utente con un messaggio
		printf("Input inserito non valido \n");
	}
		
	}while(opz != 6 && p->giorno_corrente <= MAX_GIORNI && p->vittoria == false && p->squadra != NULL);
	//se la condizione non e' piu' valida vuol dire che la partita, nel bene o nel male, e' terminata. Si avvisa l'utente su come e' finita. In ogni caso libero la lista
	if(p->giorno_corrente > MAX_GIORNI){
		printf("\n\nE' arrivato l'uragano e i naufraghi non sono sopravvissuti.\nGAME OVER \n\n\n");
	}else if(p->vittoria == true){
		printf("\n\nCongratulazioni, hai vinto. Il faro e' stato riacceso e i naufraghi sono in salvo! \n");
		printf("La vittoria e' avvenuta al giorno %d \n", p->giorno_corrente);
		printf("Naufraghi sopravvissuti: \n");
		stampaStatoSquadra(p);
		printf("\n\n\n");
	}else if(p->squadra == NULL){
		printf("\n\nTutti i naufraghi sono morti.\nGAME OVER \n\n\n");
	}
	liberaLista(p);	
	return;
}

