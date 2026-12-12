/**
 * @file utils.c
 * @brief Funzioni di utilit? del gioco
 * @author Francesco Pop Alessandro
*/

#include <stdio.h>

void pulisciBuffer(){
	int aus = getchar();
	while(aus != '\n' && aus != EOF){
		aus = getchar();  //ciclo man mano i caratteri salvati nel buffer, cos? da eliminare quello che non interessa e che pu? risultare dannoso per l'esecuzione del programma
	}
	return;	
}
