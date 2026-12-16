/**
 * @file main.c
 * @brief Entry point del gioco e gestione del ciclo principale tra menu e partite.
 * @author Francesco Pop Alessandro
 */

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>
#include "types.h"
#include "map.h"
#include "camp.h"
#include "utils.h"

/**
 * @brief Funzione principale che dirige il flusso di gioco
 * @return 0 al termine dell'esecuzione
 */
int main(void) {

    Partita p;
    srand((unsigned int)time(NULL));
    pulisciSchermo();
    bool continua = true;
    while(continua){
        inizializzaPartita(&p);
        if(!menuPrincipale(&p)){
            continua = false;
        }else{
            inizializzaLista(&p);
            inizializzaMappa(&p);
            if(p.trucco_mostra_caselle){
                rivelaMappa(&p);
            }
            if(p.missione_finale){
                rivelaFaro(&p);
            }
            menuAccampamento(&p);
        }
    }

    pulisciSchermo();

    printf("SEI USCITO DAL GIOCO\n");

    return 0;
}