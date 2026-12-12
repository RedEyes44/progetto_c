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
#include <string.h>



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
 * @brief Lancia una moneta
 * @return Un numero tra 0 e 1
 * 
 */

int lanciaMoneta(){ return rand()%2; }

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

    return appartieneTribonacci(valore, t2, t3, prossimo);


}

/**
 * @brief Gestisce l'evento della palude
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * 
 */

void eventoPalude(Partita *p, Naufrago *explorer, Casella *c){

    int evento = lanciaDado();

    if(evento==1 || evento==2){

        explorer->salute = explorer->salute - 2;

        printf("ATTACCO DELLE SANGUISUGHE!Il naufrago perde 2 punti vita...\n");
    }else{

        p->magazzino.cibo = p->magazzino.cibo + 1;

        printf("CASSA TROVATA! Ottenuti +1 di cibo\n");
    }

    c->evento_completato = true;


}

/**
 * @brief Gestisce l'evento della spiaggia
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * 
 */


void eventoSpiaggia(Partita *p, Naufrago *explorer, Casella *c){

    int evento = lanciaDado();

    switch(evento){

        case 1:{
            printf("Terreno sabbioso e con conchiglie, per ora nessun pericolo...\n");
            break;
        }

        case 2:{
            printf("GRANCHI TROVATI! +2 cibo\n");
            p->magazzino.cibo = p->magazzino.cibo + 2;
            break;
        }

        case 3:{
            printf("LEGNA SPIAGGIATA TROVATA! +2 legna\n");
            p->magazzino.legna = p->magazzino.legna + 2;
            break;
        }

        case 4:{

            printf("BARILE GALLEGGIANTE TROVATO! +1 corda e +1 cibo\n");
            p->magazzino.corda = p->magazzino.corda + 1;
            p->magazzino.cibo =  p->magazzino.cibo + 1;

            break;
        } 

        case 5:{

            printf("PERICOLO! SCOGLI TAGLIENTI!\n");

            int danno = lanciaDado();

            explorer->salute = explorer->salute - danno;

            printf("Il naufrago perde %d punti vita...\n", danno);

            break;
        } 

        case 6:{

            printf("NUOVO NAUFRAGO TROVATO!\n");

            aggiungiNaufrago(p, SALUTE_NAUFRAGO_NUOVO); //!!REGOLARE SALUTE NAUFRAGO

            break;
        } 
    }

    c->evento_completato = true;

}

/**
 * @brief Gestisce l'evento della foresta
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * 
 */


void eventoForesta(Partita *p, Naufrago *explorer, Casella *c){

    int evento = lanciaDado();

    switch(evento){

        case 1:{
            
            printf("ALBERO DA FRUTTO TROVATO! +2 cibo\n");
            p->magazzino.cibo = p->magazzino.cibo + 2;

            break;
        }

        case 2:{

            printf("ALBERO CADUTO TROVATO! +3 legna\n");
            p->magazzino.legna = p->magazzino.legna + 3;
            
            break;
        }

        case 3:{
            
            printf("ATTENZIONE, SCIMMIE LADRUNCOLE! \n");

            if(lanciaMoneta()==0){
                printf("OTTIMO! Le scimmie si sono spaventate e sono scappate\n");
            }
            else{

                printf("Le scimmie hanno rubato delle risorse! -2 cibo\n");
                togliRisorsa(&p->magazzino.cibo, 2);
            }


            break;
            
        }

        case 4:{

            printf("ATTENZIONE, CINGHIALE!\n");

            if(combatti(explorer,"Il Cinghiale",3,2)){
                printf("CINGHIALE UCCISO! +4 cibo\n");
                p->magazzino.cibo = p->magazzino.cibo + 4;
            }
            

            break;
        } 

        case 5:{

            printf("ATTENZIONE! SERPENTE!\n");

            if(combatti(explorer, "Il Serpente",3,3)) printf("SERPENTE SCONFITTO!\n");

            
            break;
        } 

        case 6:{

            printf("ATTENZIONE! ROVI SPINOSI. Il naufrago perde 2 punti salute ma ottiene 1 di legna..\n");
            p->magazzino.legna = p->magazzino.legna + 1;
            explorer->salute = explorer->salute - 2;
            
            break;
        } 
    }

    c->evento_completato = true;

}

/**
 * @brief Gestisce l'evento speciale del Relitto
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * 
 */

void eventoRelitto(Partita *p, Naufrago *explorer, Casella *c){

    printf("**INGRESSO NEL RELITTO**\nATTENZIONE, LO SCAFO E' INSTABILE! Il naufrago perde 2 punti vita...\n");

    explorer->salute = explorer->salute - 2;

    if(explorer->salute>0){

        printf("VITTORIA! HAI TROVATO UN OGGETTO SPECIALE: **olio**\nInoltre, +3 legna\n");
        p->magazzino.olio = true;
        p->magazzino.legna = p->magazzino.legna + 3;
        c->evento_completato = true;
        controllaOggettiChiave(p);

    }

}

/**
 * @brief Gestisce l'evento speciale della Grotta
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * 
 */

void eventoGrotta(Partita *p, Naufrago *explorer, Casella *c){

    printf("**INGRESSO NELLA GROTTA**\n");
    int numero = (rand()%500)+1;

    printf("**Il numero %d fa parte della sequenza di Tribonacci?** Inserisci [Si/No] o [s/n]\n", numero);

    char risposta[10];

    scanf("%s", risposta); //!!VALIDAZIONE INPUT DA FARE IN UTILS.C

    bool ok;

    if(risposta[0] == 'S' || risposta[0] == 's') ok=true;
    else ok=false;

    bool verita = appartieneTribonacci(numero, 0, 0, 1);

    if(verita==ok){
        printf("VITTORIA! HAI TROVATO UN OGGETTO SPECIALE: **lente**\n");
        p->magazzino.lente = true;
        c->evento_completato = true;
        controllaOggettiChiave(p);
    }else{
        printf("\nATTENZIONE! La grotta crolla parzialmente, il naufrago perde 3 punti salute\n");
        explorer->salute = explorer->salute - 3;
    }


}

/**
 * @brief Gestisce l'evento speciale della Tana del Giaguaro
 * @param p Partita di riferimento
 * @param explorer Puntatore al naufrago in spedizione
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * 
 */

void eventoTana(Partita *p, Naufrago *explorer, Casella *c){

    printf("**INGRESSO NELLA TANA DEL GIAGUARO**\n");
    if(combatti(explorer, "Il Giaguaro", 4, 4)){
        printf("VITTORIA! HAI TROVATO UN OGGETTO SPECIALE: **chiave**\nInoltre, +4 cibo\n");
        p->magazzino.chiave = true;
        p->magazzino.cibo = p->magazzino.cibo + 4;
        c->evento_completato = true;
        controllaOggettiChiave(p);
    }

}

/**
 * @brief Gestisce la missione finale del Faro
 * @param p Partita di riferimento
 * @param c Casella in cui si trova il naufrago e in cui si svolge l'evento
 * @return 0 se mancano i requisiti, 1 se la missione è stata completata, 2 se si sono esauriti i tentativi
 */

int eventoFaro(Partita *p, Casella *c){

    bool faro=true;

    if(!p->magazzino.olio){
        printf("Ti manca ancora l'olio per iniziare la missione del faro...\n");
        faro=false;
    }

    if(!p->magazzino.lente){
        printf("Ti manca ancora la lente per iniziare la missione del faro...\n");
        faro=false;
    }

    if(!p->magazzino.chiave){
        printf("Ti manca ancora la chiave per iniziare la missione del faro...\n");
        faro=false;
    }

    if(p->magazzino.legna<10){
        printf("Ti mancano 10 pezzi di legna per iniziare la missione del faro...\n");
        faro=false;
    }

    if(faro){

        if(p->codice_faro[0] == 0) generaCodiceFaro(p);

        for(int i=1;i<=MAX_TENTATIVI_FARO;i++){
            printf("**TENTATIVO %d su %d**\n", i, MAX_TENTATIVI_FARO);
            int tentativo[DIM_CODICE_FARO] = {1,2,3,4}; //!!lettura in utils da fare

            bool usatoSegreto[DIM_CODICE_FARO] = {false}, usatoTentativo[DIM_CODICE_FARO] = {false};
            int postoGiusto = 0, postoSbagliato = 0;

            for(int j=0;j<DIM_CODICE_FARO;j++){
                if(tentativo[j]==p->codice_faro[j]){
                    postoGiusto++;
                    usatoSegreto[j] = true;
                    usatoTentativo[j] = true;
                }

                if(postoGiusto==DIM_CODICE_FARO){
                    c->evento_completato = true;
                    p->vittoria=true;
                    printf("VITTORIA!\n"); //!!messaggio di vittoria con il giorno corrente e l'elenco dei naufraghi sopravvissuti
                    return 1;
                }
            }

                for(int k=0;k<DIM_CODICE_FARO;k++){
                    if(!usatoTentativo[k]){
                        for(int h=0;h<DIM_CODICE_FARO;h++){
                            if(!usatoSegreto[h] && tentativo[k]==p->codice_faro[h]){
                                postoSbagliato++;
                                usatoSegreto[h] = true;
                                break;
                            }
                        }
                    }
                }

            printf("**ESITO TENTATIVO** Cifre giuste al posto giusto --> %d   Cifre giuste al posto sbagliato --> %d\n", postoGiusto, postoSbagliato);

        }

        p->magazzino.legna = p->magazzino.legna - 10;
        printf("**MISSIONE FALLITA** Sono terminati i tentativi e il meccanismo non si è sbloccato. Persi 10 pezzi di legna...\n");
        return 2;

    }else{
        return 0;
    }

}

int gestisciEvento(Partita *p, Naufrago *explorer, Casella *c){
    if(p==NULL || explorer==NULL || c==NULL)
        return 0;

    int esito=0;

    switch(c->terreno){
        case PALUDE:{
            eventoPalude(p, explorer,c);
            break;
        }

        case SPIAGGIA:{
            eventoSpiaggia(p, explorer, c);
            break;
        }

        case FORESTA:{
            eventoForesta(p, explorer, c);
            break;
        }

        case RELITTO:{
            eventoRelitto(p, explorer, c);
            break;
        }

        case GROTTA:{
            eventoGrotta(p, explorer, c);    
            break;
        }

        case TANA:{
            eventoTana(p, explorer, c);
            break;
        }

        case FARO:{
            esito = eventoFaro(p,c);
            break;
        }

        default:{

            break;
        }

    }

    if(explorer->salute < 0) explorer->salute=0;

    return esito;
}








