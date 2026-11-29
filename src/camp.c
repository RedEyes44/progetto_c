/**
 * @file camp.c
 * @brief Funzioni per la gestione dell'accampamento e della squadra
 * @author Gaffo Luca
*/

#include "types.h"
#include "camp.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

void inizializzaPartita(Partita *p){
	p->giorno_corrente = 1;                       //imposto a 1 il giorno corrente
	p->count_id_naufraghi = 1;                    //imposto a 1 il contatore dei naufraghi, mi serve per dopo
	p->squadra = NULL;                            //imposto a NULL il puntatore della lista
	p->missione_finale = false;                   //imposto a false il flag per la missione finale
	p->num_naufraghi_iniziale = 4;                //imposto al default 4 il numero di naufraghi iniziale
	p->salute_naufraghi_iniziale = MAX_SALUTE;    //imposto al default MAX_SAlUTE la salute iniziale dei naufraghi
	p->sorgente = false;                          //imposto a false il flag della scoperta della sorgente
	p->magazzino->cisterna = false;               //imposto a false il flag della costruzione della cisterna
	p->trucchi_attivi = false;                    //imposto a false il flag dei trucchi attivi
	p->trucco_mostra_caselle = false;             //imposto a false il flag del trucco mostra caselle
	p->magazzino->chiave = false;                 //imposto a false i flag dell'acquisizione dei materiali della missione finale, ovvero chiave, lente e olio
	p->magazzino->lente = false;
	p->magazzino->olio = false;
	p->magazzino->rete = false;                   //imposto a false il flag della costruzione della rete
	p->magazzino->acqua = 8;                      //imposto al valore di default l'equipaggiamento del magazzino,, ovvero 8 unità di acqua e cibo e 0 unità di corda e legna
	p->magazzino->cibo = 8;
	p->magazzino->corda = 0;
	p->magazzino->legna = 0;
	p->vittoria = false;                          //imposto a false il flag di stato della partita. Vuol dire che non si ha ancora vinto
}

void inizializzaLista(Partita *p){
	int i;
	
	for(i = 0; i < p->num_naufraghi_iniziale; i++){
		aggiungiNaufrago(p);          //ciclo per  per aggiungere i naufraghi di partenza
	}
	
	return;
}

void aggiungiNaufrago(Partita *p){
	Naufrago *n = malloc(sizeof(Naufrago));
	
	if(n == NULL){
		exit(1);                     //errore nell'allocazione della memoria per il naufrago. Il programma si interrompe (intanto lo gestisco così)
	}
	
	n->id = p->count_id_naufraghi;   //assegno come identificatore del naufrago quello del naufrago corrente
	n->salute = MAX_SALUTE;          //assegno come salute iniziale del naufrago il valore MAX_SALUTE
	n->next = NULL;                  //imposto a NULL il puntatore al naufrago successivo
	p->count_id_naufraghi++;         //incremento il contatore per l'id del naufrago successivo
	
	if(p->squadra == NULL){
		p->squadra = n;
	}else{
		Naufrago *aus = p->squadra;   //salvo in un puntatore ausiliario la testa della lista squadra
		while(aus->next != NULL){
			aus = aus->next;          //scorro la lista ed esco quando il puntatore al successivo naufrago è uguale a NULL
		}
		aus->next = n;                //a quel punto sovrascrivo quel puntatore a NULL con un puntatore al nuovo ultimo naufrago
	}
	return;
}

void rimuoviNaufrago(Partita *p, int id){
	Naufrago *aus = p->squadra;      //puntatore ausiliario alla testa della lista
	Naufrago *prec = NULL;           //puntatore all'elemento precedente, mi serve per tener traccia di elementi da reincollare nella nuova lista
	while(aus != NULL && aus->id != id){  
	                                 //ciclo nella lista finchè non raggiungo la coda e l'id del mio naufrago non è uguale a quello da eliminare passato come parametro
		prec = aus;                  //visto che la condizione è vera aggiorno prec facendolo puntare all'elemento puntato da aus
		aus = aus->next;             //di conseguenza aus punta ora al successivo elemento della lista
	}
	
	if(aus == NULL){                 //ho ciclato fino in fondo alla lista ma non ho mai trovato l'elemento con id desiderato. Esco dalla funzione senza far nulla
		return;
	}
	
	
	if(prec == NULL){               //controllo il valore di prec per vedere se devo fare una estrazione dalla testa o meno
		p->squadra = aus->next;     //caso estrazione testa: assegno come nuova testa della lista il secondo elemento, ovvero quello puntato da aus->next
		free(aus);                  //libero la memoria dell'elemento da eliminare
	}else{
		prec->next = aus->next;     //caso estrazione non da testa: assegno come puntatore next all'elemento puntato da prec quello puntato da aus->next, che sarà NULL in caso di estrazione dalla coda o il puntatore successivo in caso di estrazione dal mezzo della lista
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

bool menuPrincipale(Partita *p){
	char morse[] = {'.', '.', '.', '-', '-', '-', '.', '.', '.'};  //array che contiene la sequenza di ciò che va digitato per abilitare i trucchi
	int acc = 0;   //accumulatore per contare l'inserimento della sequenza di caratteri
	char opz, esci = '3'; 
	
	p->trucchi_attivi = false;   //ad inizio partita il flag dei trucchi deve essere settato a false
	
	do{
		
		//stampa a schermo gli elementi del menu
		printf("Menu principale del gioco\n");
		printf("1. Nuova partita\n");
		printf("2. Crediti\n");
		//se non sono ancora stati attivati mostra solo l'esci, altrimenti mostra anche l'accesso ai trucchi
		if(p->trucchi_attivi == false){
			printf("3. Esci\n");
		}else{
			printf("3. Trucchi\n");
			printf("4. Esci\n");
		}
		printf("Seleziona una delle opzioni del menu [1 - %c]: ", esci);
		scanf(" %c", &opz);  //prendo in input il carattere, che può essere il numero da 1 a 3/4 o il carattere della sequenza morse
		
		//verifico se il carattere inserito corrisponde all'attuale della sequenza morse o se già si è richiesto i trucchi. Se si incremento il contatore
		if(p->trucchi_attivi == false){
			if(opz == morse[acc]){
				acc++;
				if(acc == 9){
					//se il contatore raggiunge il valore 9 abilito la possibilità di usare i trucchi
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
				menuTrucchi(p);  //chiama la funzione che va ad attivare i trucchi (probabile necessità di modificare l'oggetto partita con altri parametri per i trucchi specifici)
			}
		}
		
	}while(opz != '1' && opz != esci);
	
	if(opz == '1'){
		return true;
	}else if(opz == esci){
		printf("Uscita dal gioco\n");
		return false;    //fine del programma, si è chiesto di uscire
	}else{
		exit(1); //qualche errore, esco dal programma
	}
	
}

void mostraCrediti(){
	//intanto la metto così, quello che va scritto lo determiniamo con calma in un secondo momento
	printf("CREDITI GIOCO: \n");
	return;
}

void menuTrucchi(Partita *p){
	int opz, value;
	
	do{
		printf("Menu trucchi: \n");
		printf("1. Imposta i PS iniziali dei naufraghi \n");
		printf("2. Imposta il numero iniziale dei naufraghi \n");
		printf("3. Imposta le quantità del magazzino \n");
		printf("4. Rivela le caselle della mappa di gioco \n");
		printf("5. Sblocca la missione finale \n");
		printf("6. Esci \n");
		printf("Seleziona una delle opzioni del menu [1 - 6]: ");
		
		value = scanf(" %d", &opz);
		
		//gestione dell'errore di input nel caso di tipo di dato errato
		if(value != 1){
			pulisciBuffer();
			opz = 0; //metto opz a 0 così da forzare la ripetizione del ciclo
		}
		
		if(opz == 1){
			//chiamo la funzione che permette di impostare i ps iniziali dei naufraghi
			impostaSalute(p);
		}else if(opz == 2){
			//chiamo la funzione che permette di impostare il numero iniziale di naufraghi
			numeroNaufraghi(p);
		}else if(opz == 3){
			//chiamo la funzione che permette di impostare la quantità iniziale dell'equipaggiamento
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

void menuAccampamento(Partita *p){
	int opz, value; char sicuro;
	
	do{
		printf("Menu dell'accampamento: \n");
		printf("1. Intraprendi una spedizione \n");
		printf("2. Raccogli risorse nelle vicinanze \n");
		printf("3. Riposa \n");
		printf("4. Magazzino, squadra e stato partita \n");
		printf("5. Laboratorio \n");
		printf("6. Esci \n");
		printf("Seleziona una delle opzioni del menu [1 - 6]: ");
		
		value = scanf(" %d", &opz);
		pulisciBuffer();
		
		//gestione dell'errore di input nel caso di tipo di dato errato
		if(value != 1){
			opz = 0; //metto opz a 0 così da forzare la ripetizione del ciclo
		}
		
		if(opz == 1){
			//chiamo la funzione che permette di intraprendere una spedizione, non credo sia mia
			//intraprendiSpedizione(p);
			//chiamo la funzione che permette di procedere con la nuova giornata calcolando il nuovo valore dell'equipaggiamento e lo stato dei naufraghi
			faseSera(p);
			printf("Giornata corrente terminata \n");
		}else if(opz == 2){
			//chiamo la funzione che permette di raccogliere risorse nelle vicinanze dell'accampamento
			//raccogliRisorse(p);
			//chiamo la funzione che permette di procedere con la nuova giornata calcolando il nuovo valore dell'equipaggiamento e lo stato dei naufraghi
			faseSera(p);
			printf("Giornata corrente terminata \n");
		}else if(opz == 3){
			//chiamo la funzione che permette di far riposare i miei naufraghi
			riposoNaufraghi(p);
			stampaStatoSquadra(p);
			//chiamo la funzione che permette di procedere con la nuova giornata calcolando il nuovo valore dell'equipaggiamento e lo stato dei naufraghi
			faseSera(p);
			printf("Giornata corrente terminata \n");
		}else if(opz == 4){
			//chiamo la funzione che permette di visualizzare lo stato della partita, dei naufraghi, del magazzino e dell'equipaggiamento
			visualizzaStato(p);
		}else if(opz == 5){
			//chiamo la funzione che permette di accedere al laboratorio per costruire equipaggiamento
			laboratorio(p);
		}else if(opz == 6){
			do{
				printf("Sei sicuro di voler uscire? Cosi' perderai tutti i progressi della partita. \nInserisci S per confermare la scelta, N per continuare la partita: ");
				scanf(" %c", &sicuro);
				pulisciBuffer();
				if(sicuro != 'S' && sicuro != 'N'){
					printf("Input inserito non valido \n");
				}
			}while(sicuro != 'S' && sicuro != 'N');
			if(sicuro == 'N'){
				opz = 0;
			}else{
				printf("Fine partita. Ritorno al menu principale \n");
			}
		}else{
			//input inserito non valido: avviso l'utente con un messaggio
			printf("Input inserito non valido \n");
		}
		
	}while(opz != 6 && p->giorno_corrente <= 30 && p->vittoria == false && p->squadra != NULL);
	//se la condizione non è più valida vuol dire che la partita, nel bene o nel male, è terminata. Si avvisa l'utente su come è finita. In ogni caso libero la lista
	if(p->giorno_corrente > 30){
		printf("E' arrivato l'uragano e i naufraghi non sono sopravvissuti. Game Over. \n");
	}else if(p->vittoria == true){
		printf("Congratulazioni, hai vinto. Il faro e' stato riacceso e i naufraghi sono in salvo! \n");
	}else if(p->squadra == NULL){
		printf("Tutti i naufraghi sono morti. Game Over. \n");
	}
	liberaLista(p);	
	return;
}

void pulisciBuffer(){
	int aus = getchar();
	while(aus != '\n' && aus != EOF){
		aus = getchar();  //ciclo man mano i caratteri salvati nel buffer, così da eliminare quello che non interessa e che può risultare dannoso per l'esecuzione del programma
	}
	return;	
}

void impostaSalute(Partita *p){
	int ps, value;
	do{
		printf("Inserisci il numero di ps (> 1) che i naufraghi devono avere di default ad inizio partita: ");
		value = scanf("%d", &ps);
		if(value != 1){
			pulisciBuffer();
			ps = -1;
		}
	}while(ps <= 1);
	//assegno come valore iniziale dei ps dei miei naufraghi quello scelto dall'utente
	p->salute_naufraghi_iniziale = ps;
	return;
}

void numeroNaufraghi(Partita *p){
	int num, value;
	do{
		printf("Inserisci il numero di naufraghi (>= 1) che desideri di avere di default ad inizio partita: ");
		value = scanf("%d", &num);
		if(value != 1){
			pulisciBuffer();
			num = -1;
		}
	}while(num < 1);
	//assegno come valore iniziale del numero dei miei naufraghi quello scelto dall'utente
	p->num_naufraghi_iniziale = num;
	return;
}

void impostaMagazzino(Partita *p){
	int cibo, acqua, legna, corda, rete, cisterna, value;
	bool flag = false;
	do{
		printf("Inserisci nell'ordine la quantità' di oggetti desiderati ad inizio partita: [cibo] [acqua] [legna] [corda] [rete - max 1] [cisterna - max 1]: ");
		value = scanf("%d %d %d %d %d %d", &cibo, &acqua, &legna, &corda, &rete, &cisterna);
		if(value == 6 && cibo >= 0 && acqua >= 0 && legna >= 0 && corda >= 0 && (rete == 0 || rete == 1) && (cisterna == 0 || cisterna == 1)){
			//se l'utente ha inserito come richiesto i valori per i materiali dell'inventario, li si imposta 
			p->magazzino.acqua = acqua;
			p->magazzino.legna = legna;
			p->magazzino.corda = corda;
			p->magazzino.rete = rete;
			p->magazzino.cisterna = cisterna;
			p->magazzino.cibo = cibo;
			printf("Impostazione dei valori avvenuta con successo. Si ritorna al menu dei trucchi \n");
			flag = true;
		}else{
			//altrimenti pulisco il buffer e si fa riprovare l'utente
			pulisciBuffer();
			printf("Errore nell'inserimento dei dati \n");
		}
	}while(flag == false);
	return;
}

void rivelaCaselle(Partita *p){
	int attivo, value;
	do{
		printf("Inserisci 1 per rivelare le caselle della mappa, 0 per mantenerle nascoste: ");
		value = scanf("%d", &attivo);
		if(value != 1){
			pulisciBuffer();
			attivo = -1;
		}
	}while(attivo != 0 && attivo != 1);
	//salvo la scelta dell'utente riguardo alla volontò di rivelare o meno all'inizio della partita le caselle della mappa
	p->trucco_mostra_caselle = attivo; 
	return;
}

void sbloccaMissioneFinale(Partita *p){
	int attivo, value;
	do{
		printf("Inserisci 1 per sbloccare la missione finale, 0 per lasciarla da sbloccare: ");
		value = scanf("%d", &attivo);
		if(value != 1){
			pulisciBuffer();
			attivo = -1;
		}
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


void faseSera(Partita *p){
	//inizializzo i miei due puntatori ausiliari per scorrere la lista dei naufraghi
	Naufrago *aus = p->squadra; 
	Naufrago *aus2 = NULL;
	while(aus != NULL){
		//se in magazzino c'è acqua per il naufrago, egli la beve, quindi si decrementa di uno la quantità. Altrimenti il naufrago perde 2 ps
		if(p->magazzino.acqua > 0){
			p->magazzino.acqua--;
		}else{
			aus->salute = aus->salute - 2;
		}
		//se il naufrago è ancora vivo faccio lo stesso controllo con il cibo e agisco nello stesso modo
		if(aus->salute > 0){
			if(p->magazzino.cibo > 0){
				p->magazzino.cibo--;
			}else{
				aus->salute = aus->salute - 2;
			}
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
	
	//verifico se cisterna e rete sono presenti. Se si, aggijngo un'unità di acqua e di cibo, altrimenti non succede nulla
	if(p->magazzino.cisterna == true){
		p->magazzino.acqua++;
	}
	if(p->magazzino.rete == true){
		p->magazzino.cibo++;
	}
	
	//se la squadra ha almeno un'unitò incremento il contatore dei giorni e si passa alla giornata successiva
	if(p->squadra != NULL){
		p->giorno_corrente++;
	}
	return;
}


void visualizzaStato(Partita *p){
	Naufrago *aus = p->squadra;
	
	printf("STATO PARTITA: \n");
	printf("Giorno %d di 30\n", p->giorno_corrente);  //specifico il giorno attuale
	
	printf("Naufraghi rimanenti: \n");
	stampaStatoSquadra(p);
	
	//mostro quante unità di ogni strumento sono presenti nel magazzino
	printf("Materiali in magazzino: %d acqua, %d cibo, %d corda, %d legna; \n", p->magazzino.acqua, p->magazzino.cibo, p->magazzino.corda, p->magazzino.legna);
	
	//faccio vedere quali strumenti collezionabili sono stati già trovati
	printf("Strumenti trovati: ");
	if(p->magazzino.chiave == true){
		printf("Chiave del faro - ");
	}
	if(p->magazzino.lente == true){
		printf("Lente del faro - ");
	}
	if(p->magazzino.olio == true){
		printf("Olio della lampada -");
	}
	printf("\n");
	
	//si avvisa l'utente se ha già costruito cisterna e rete e trovato la sorgente o meno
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

void laboratorio(Partita *p){
	int opz, value, v2, numNaufrago;
	
	do{
		printf("Menu del laboratorio: \n");
		printf("1. Costruisci una corda \n");
		printf("2. Crea un infuso curativo a base di erbe \n");
		printf("3. Costruisci la rete per pesci [ATTENZIONE: costruzione singola] \n");
		printf("4. Costruisci la cisterna per l'acqua [ATTENZIONE: costruzione singola] \n");
		printf("5. Esci \n");
		printf("Seleziona una delle opzioni del menu [1 - 5]: ");
		
		value = scanf(" %d", &opz);
		pulisciBuffer();
		
		//gestione dell'errore di input nel caso di tipo di dato errato
		if(value != 1){
			opz = 0; //metto opz a 0 così da forzare la ripetizione del ciclo
		}
		
		if(opz == 1){
			//si è scelto di costruire una corda: prima di tutto verifico che ci siano le risorse necessarie
			if(p->magazzino.legna >= 2){
				//si hanno almeno due unità di legna: trasformo due unità di legna in una di corda
				p->magazzino.legna = p->magazzino.legna - 2;
				p->magazzino.corda++;
				printf("Corda creata con successo \n");
			}else{
				//non si hanno le due di legna, quindi avviso l'utente dell'errore
				printf("Creazione corda fallita, non si possiede la legna a sufficienza [2 unita'] \n");
			}
		}else if(opz == 2){
			//si è scelto di creare l'infuso curativo
			//controllo di avere le risorse necessarie
			if(p->magazzino.cibo >= 2){
				//le ho, creo l'infuso
				p->magazzino.cibo = p->magazzino.cibo - 2;
				bool continua = true;
				do{
					//si chiede all'utente di inserire l'identificatore del naufrago da curare
					stampaStatoSquadra(p);
					printf("Inserisci l'ID del naufrago che si vuole curare: ");
					v2 = scanf(" %d", &numNaufrago);
					pulisciBuffer();
					if(v2 != 1){
						printf("Inserire un input valido \n");
					}else{
						continua = cercaNaufragoCura(p, numNaufrago);
						if(continua == true){
							printf("Identificatore inserito non valido \n");
						}
					}
					//si continua fino a quando non si trova il naufrago da curare e avviene il processo di cura
				}while(continua == true);
			}else{
				printf("Creazione infuso fallita, non si possiede cibo a sufficienza [2 unita'] \n");
			}
		}else if(opz == 3){
			//si è scelto di costruire la rete per pesci. Verifico se ci sono le condizioni per costruirla
			if(p->magazzino.rete == true){
				//si ha già la rete, la costruzione fallisce di conseguenza
				printf("Errore, rete gia' costruita! \n");
			}else{
				//la rete non è ancora presente. Verifico se ho i materiali per costruirla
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
			//si è scelto di costruire la cisterna per l'acqua. Verifico se ci sono le condizioni per costruirla
			if(p->magazzino.cisterna == true){
				//si ha già la cisterna, la costruzione fallisce di conseguenza
				printf("Errore, cisterna gia' costruita! \n");
			}else{
				//la cisterna non è ancora presente. Verifico se ho i materiali per costruirla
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

void stampaStatoSquadra(Partita *p){
	Naufrago *aus = p->squadra;
	while(aus != NULL){
		//per ogni naufrago vado a mostrare il suo identificatore e i suoi ps
		printf("Naufrago %d - PS rimanenti: %d \n", aus->id, aus->salute);
		aus = aus->next;
	}
	return;
}

bool cercaNaufragoCura(Partita *p, int id){
	Naufrago *aus = p->squadra; bool notfound = true;
	while(aus != NULL && notfound == true){
		if(aus->id == id){
			int cura = (rand() % 6) + 1;
			aus->salute = aus->salute + cura;
			if(aus->salute > MAX_SALUTE){
				aus->salute = MAX_SALUTE;
			}
			printf("L'infuso di erbe cura il naufrago %d di %d PS: PS attuali del naufrago: %d \n", aus->id, cura, aus->salute);
			notfound = false;
		}
		aus = aus->next;
	}
	return notfound;
}

void riposoNaufraghi(Partita *p){
	Naufrago *aus = p->squadra;
	while(aus != NULL){
		//ad ogni naufrago sommo tre al numero di ps
		aus->salute = aus->salute + 3;
		if(aus->salute > MAX_SALUTE){
			//se hanno più del numero massimo di ps, esso viene portato al tetto massimo
			aus->salute = MAX_SALUTE;
		}
		aus = aus->next;
	}
	return;
}

void raccogliRisorse(Partita *p){
	Naufrago *aus = p->squadra;
	while(aus != NULL){
		//ciclo la lista dei naufraghi. Se hanno più di due ps, possono partire in spedizione
		if(aus->salute >= 3){
			//estraggo il numero random da 1 a 6
			int random = (rand() % 6) + 1;
			//uso uno switch-case al posto di un if, sia per cambiare un po', poi anche perchè in questo caso è più elegante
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
			//faccio attendere un secondo, così da dare un effetto grafico che penso essere carino, quindi sequenzialità del rientro uno dopo l'altro alla base, mostrando
			//l'esito delle spedizioni in momenti diversi invece che tutte assieme
			attendiSecondo();
		}
		aus = aus->next;
	}
	
	if(p->sorgente == true){
		p->magazzino.acqua = p->magazzino.acqua + 2;
	}
	
	return;
}

void attendiSecondo(){
	time_t inizio = time(NULL);  //time_t tipo specifico per lavorare col tempo
	while(difftime(time(NULL), inizio) < 1){  //controllo che la differenza di tempo tra il tempo attuale e quello di partenza, restando bloccati fino a quando non passa un secondo
		//aspetto un secondo...
	}
	return;
}
