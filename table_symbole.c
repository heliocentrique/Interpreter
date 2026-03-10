#include <stdio.h>
#include <string.h>
#include "table_symbole.h"

symbole_t tab[MAX_SYMBOLS];
int nbSymboles;


void init_table() {
   nbSymboles = 0;
}

void inserer_symbole( const char *id, float valeur) {
    int i;
    //si le symbole existe déjà, on met à jour la valeur
    for(i = 0; i < nbSymboles; i++) {
        if(strcmp(tab[i].id, id) == 0) {
            tab[i].valeur = valeur;
            return;
        }
    }
    //sinon, on l'ajoute
    if(nbSymboles < MAX_SYMBOLS) {
        strncpy(tab[nbSymboles].id, id, MAX_ID_LENGTH - 1);
        tab[nbSymboles].id[MAX_ID_LENGTH - 1] = '\0';
        tab[nbSymboles].valeur = valeur;
        nbSymboles++;
    } else {
        fprintf(stderr, "Table de symboles pleine !\n");
    }
}

int rechercher_symbole(const char *id, float *valeur) {
    int i;
    for(i = 0; i < nbSymboles; i++) {
        if(strcmp(tab[i].id, id) == 0) {
            *valeur =tab[i].valeur;
            return 1;
        }
    }
    return 0;
}



void afficher_table() {
    int i;
    printf("Table des symboles :\n");
    for(i = 0; i < nbSymboles; i++) {
        printf("  %s = %f\n", tab[i].id,tab[i].valeur);
    }
}
