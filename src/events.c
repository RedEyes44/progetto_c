/**
 * @file events.c
 * @brief Funzioni per la gestione degli eventi delle esplorazioni o di tipo speciale
 * @author Zia Cristiano
 */

#include "events.h"
#include "utils.h"
#include "camp.h"
#include <stdio.h>
#include <stdlib.h>



void generaCodiceFaro(Partita *p){

    for(int i=0;i<DIM_CODICE_FARO;i++){
        p->codice_faro[i] = (rand()%9)+1;
    }
}

/**
 * @brief Lancia un dado a 6 facce
 * @return Un numero tra 1 e 6
 */

int lanciaDado(){ return (rand()%6)+1; }

/**
 * 
 * @brief Toglie una certa quantita' da una risorsa del magazzino
 * @param riserva Puntatore alla risorsa del magazzino
 * @param perdita Quantita' da togliere
 * 
 */

void togliRisorsa(int *riserva, int perdita){

    *riserva = *riserva - perdita;

    if(*riserva<0) *riserva = 0;

}

/**
 * 
 * @brief Gestisce il combattimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param animale Animale nemico
 * @param colpoFatale Soglia da superare col dado per vincere lo scontro
 * @param danno Danni causati dall'animale al naufrago
 * @return True se l'animale è stato sconfitto, False se l'explorer è morto
 * 
 */

bool combatti(Naufrago *explorer, const char *animale, int colpoFatale, int danno){

    while(explorer->salute>0){

        int dado = lanciaDado();
        printf("Risultato del lancio del dado: %d\n", dado);

        if(dado>colpoFatale){
            printf("VITTORIA! %s e' stato sconfitto!\n", animale);
            return true;
        }else{
            explorer->salute = explorer->salute - danno;

            if(explorer->salute>0) printf("DANNI SUBITI! Il naufrago rimane con %d punti vita\n", explorer->salute);
            else explorer->salute=0;
        }
    }

    printf("SCONFITTA! %s ha ucciso il naufrago...\n", animale);

    return false;

}

/**
 * @brief Controlla se la squadra possiede olio, lente e chiave e che la missione finale non sia stata ancora sbloccata
 * @param p Partita di riferimento
 */

void controllaOggettiChiave(Partita *p){

    if(p->magazzino.olio && p->magazzino.lente && p->magazzino.chiave && !p->missione_finale){
        p->missione_finale=true;
        printf("OGGETTI CHIAVE OTTENUTI! MISSIONE FINALE SBLOCCATA!\n");
    }

}

/**
 * @brief Controlla che il numero appartenga alla serie di Tribonacci
 * @param valore Numero da controllare
 * @param t1 Valore della finestra mobile dei termini consecutivi
 * @param t2 Valore della finestra mobile dei termini consecutivi
 * @param t3 Valore della finestra mobile dei termini consecutivi
 * @return True se il numero appartiene alla serie, altrimenti False
 * 
 */

bool appartieneTribonacci(int valore, int t1, int t2, int t3){

    if(valore==t3) return true;

    if(t3 > valore) return false;

    int prossimo = t1 + t2 + t3;

    return appartieneFibonacci(valore, t2, t3, prossimo);


}


