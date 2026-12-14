/**
 * @file utils.c
 * @brief Funzioni di utilit? del gioco
 * @author Francesco Pop Alessandro
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "types.h"
#include <stdlib.h>

void pulisciBuffer(void){
	int aus = getchar(); 
	while(aus != '\n' && aus != EOF){
		aus = getchar();  //ciclo man mano i caratteri salvati nel buffer, cos? da eliminare quello che non interessa e che pu? risultare dannoso per l'esecuzione del programma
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

bool leggiSiNo(){
	char risposta[10];
	int lettura;
	while (true){
		lettura = scanf(" %9s", &risposta);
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

			printf("Comando non valido , inserire [Si/No] o [s/n]");
		}
	}
}


void leggiCodiceFaro(int tentativo[]){
	bool valido;

	do{
		valido=true;
		printf("Inserire quattro cifre da 1-9 separate da uno spazio");

		for(int i=0 ; i<DIM_CODICE_FARO ; i++){
			int lettura = scanf ("%d", &tentativo[i] );
			if(lettura == EOF){
				return;
			}
			if(lettura != 1 || tentativo[i]<1 || tentativo[i]>9){
				valido=false;
				break;
			}
		}

		pulisciBuffer();

		if(!valido){
			printf("Comando errato! -Inserire quattro cifre da 1-9 separate da uno spazio");
		}

	}while(!valido);


}

void pulisciSchermo(void){
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");	
	#endif
}
