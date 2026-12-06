/**
 * @file utils.c
 * @brief Funzioni di utilità del gioco
 * @author Gaffo Luca
*/

#include <stdio.h>

void pulisciBuffer(){
	int aus = getchar();
	while(aus != '\n' && aus != EOF){
		aus = getchar();  //ciclo man mano i caratteri salvati nel buffer, così da eliminare quello che non interessa e che può risultare dannoso per l'esecuzione del programma
	}
	return;	
}
