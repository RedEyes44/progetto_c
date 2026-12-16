/**
 * @file utils.c
 * @brief Funzioni di utility del gioco
 * @author Francesco Pop Alessandro
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "utils.h"


void pulisciBuffer(void){
	int aus = getchar(); 
	while(aus != '\n' && aus != EOF){
		aus = getchar();  //ciclo man mano i caratteri salvati nel buffer, cosi' da eliminare quello che non interessa e che puo' risultare dannoso per l'esecuzione del programma
	}
	return;	
}

char leggiChar(void){
	char comando = '\0';
	int lettura;
	lettura = scanf(" %c", &comando);

	if(lettura == 1){
		pulisciBuffer();
	}
	return comando;
}

bool leggiSiNo(void){
	char risposta[10];
	int lettura;
	while (true){
		lettura = scanf(" %9s", risposta);
		if(lettura != 1){
			return false;
		}else{
			pulisciBuffer();
			for(int i = 0 ; risposta[i] != '\0' ; i++){
				if( risposta[i] >= 'A' && risposta[i] <= 'Z'){
					risposta[i] = risposta[i] + 32;
				}
			}

			if((strcmp(risposta,"si") == 0) || (strcmp(risposta,"s") == 0)){
				return true;
			}

			if((strcmp(risposta,"no") == 0) || (strcmp(risposta,"n") == 0)){
				return false;
			}

			printf("Comando non valido, inserire [Si/No] o [s/n]:\n");
		}
	}
}


void leggiCodiceFaro(int tentativo[]){
	bool valido;

	do{
		valido=true;
		

		printf("Inserire quattro cifre da 1 a 9 separate da uno spazio:\n");

		for(int i=0; i<DIM_CODICE_FARO; i++){
			int lettura = scanf("%d", &tentativo[i]);
			
			if(lettura==EOF){
				for(int j = 0; j < DIM_CODICE_FARO; j++) tentativo[j] = 0;
				return;
			}

			if(lettura!=1 || tentativo[i]<1 || tentativo[i]>9){
				valido = false;
				break;
			}
		}

		pulisciBuffer();

		if(!valido){
			printf("Comando errato!\n");
		}

	}while(!valido);


}

int leggiNaturale(void){

	char stringa[20];
	bool ok;
	int numero;

	do{
		ok=true;
		numero=0;

		int lettura=scanf(" %19s", stringa);
		if(lettura!=1) return -1;
		pulisciBuffer();

		int i=0;

		int cifre = 0;

		while(stringa[i]!='\0' && ok){
			if(stringa[i]>='0' && stringa[i]<='9'){
				cifre++;
				if(cifre>9) ok=false;
				else numero = numero*10+(stringa[i]-'0');
			}else{
				ok=false;
			}
			i++;
		}

		if(!ok)
			printf("Comando errato! Reinserire: \n");

	}while(!ok);

	return numero;



}

void pulisciSchermo(void){
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");	
	#endif
}

void stampaMagazzino(Partita *p){

	printf("**CIBO--> %d **\n", p->magazzino.cibo);
	printf("**ACQUA--> %d **\n", p->magazzino.acqua);
	printf("**LEGNA--> %d **\n", p->magazzino.legna);
	printf("**CORDA--> %d **\n", p->magazzino.corda);
	if(p->magazzino.rete) printf("**RETE DA PESCA COSTRUITA**\n");
	if(p->magazzino.cisterna) printf("**CISTERNA COSTRUITA**\n");

}
