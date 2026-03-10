#include <stdio.h>
#include <stdlib.h>
#include "ast_parcours.h"
#include "analyse_syntaxique.h"
#include "table_symbole.h"


int main(int argc, char *argv[]) {

    
    Ast programme_ast;        
    table_symbole_t table;
    int analyse_reussie;
    char reponse_affichage;

    if (argc != 2) { 
        fprintf(stderr, "Usage: %s <fichier_source>\n", argv[0]);
        return 1;
    }

    
    init_table(&table);

    printf("--- Analyse du fichier: %s ...\n", argv[1]);
    printf("\n");
    analyse_reussie = analyser(argv[1], &programme_ast);

    if (analyse_reussie) {
        printf("\n--- Analyse syntaxique réussie! ---\n");

        /*printf("Arbre Syntaxique Abstrait (AST) : \n");
        afficher_t(programme_ast);*/
        printf("\n---------------------------------\n");

       
        printf("\n--- Debut de l'interpretation ---\n");
        interpreter(programme_ast); 
        printf("--- Fin de l'interpretation ---\n");

       
        printf("\nAfficher la table des symboles ? (o/n): ");
        scanf(" %c", &reponse_affichage);

        if (reponse_affichage == 'o' || reponse_affichage == 'O') {
            printf("\n--- Table des Symboles : \n");
            afficher_table();
            printf("-------------------------------------------\n");
            }

    } else {
        fprintf(stderr, "\n--- Echec de l'analyse syntaxique ---\n");
        return 1;
    }
    
    if (analyse_reussie && programme_ast != NULL) { 
        printf("\n--- Libération de la mémoire de l'AST ---\n");
        liberer_ast(programme_ast);
        programme_ast = NULL; 
   }
    return 0;
}