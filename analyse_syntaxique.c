/* ------------------------------------------------------------------------
-- module analyse_syntaxique
--
-- analyse lexicale d'une expression arithmetique
--
-- J-P. Peyrin, G. Serasset (version initiale) : janvier 1999
-- P.Habraken - 18/01/2010
--
-- 10 juin 2006 - PH :
-- remplacement record a champs variants par record "plat"
-- remplacement traitement iteratif par automate
--
-- Aout 2016 - LM : version C
------------------------------------------------------------------------ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "analyse_syntaxique.h"
#include "analyse_lexicale.h"
#include "type_ast.h"
#include "ast_construction.h"
#include "ast_parcours.h"


/* ----- Prototypes des fonctions ----- */

void rec_eag(Ast *ast);
void seq_terme(Ast *ast);
void suite_seq_terme(Ast temp_ast, Ast *ast);
void terme(Ast *ast);
void seq_facteur(Ast *ast);
void suite_seq_facteur(Ast temp_ast, Ast *ast);
void facteur(Ast *ast);
int op1(TypeOperateur *operateur);
int op2(TypeOperateur *operateur);
TypeOperateur Operateur(Nature_Lexeme nature);


/* ----- Fonctions pour analyser les instructions du langage ----- */

Ast creer_if(Ast condition, Ast alors, Ast sinon);

void seq_inst(Ast *ast); 
void suite_seq_inst(Ast premier_inst, Ast *sequence_ast); 
void rec_inst(Ast *A);
void rec_seq_inst(Ast *A);
int est_debut_instruction();
void rec_lire(Ast *A);
void rec_ecrire(Ast *A);
void rec_si(Ast *A);
void rec_tantque(Ast *A);
void rec_opcomp(TypeOperateur *Op);
void rec_afficher(Ast *A);
void rec_condition(Ast *A); 
void rec_terme_logique(Ast *A); 
void rec_facteur_logique(Ast *A); 
Ast creer_non(Ast operande);



/*-----Implementation des fonctions-----*/





void rec_eag(Ast *ast) {
    seq_terme(ast);
}





void seq_terme(Ast *ast) {
    Ast temp_ast;
    terme(&temp_ast);
    suite_seq_terme(temp_ast, ast);
}





void suite_seq_terme(Ast temp_ast, Ast *ast) {
    Ast next_ast, result_ast;
    TypeOperateur operateur;
    
    if (op1(&operateur)) {
        terme(&next_ast);
        result_ast = creer_operation(operateur, temp_ast, next_ast);
        suite_seq_terme(result_ast, ast);
    } else {
        *ast = temp_ast;
    }
}





void terme(Ast *ast) {
    seq_facteur(ast);
}





void seq_facteur(Ast *ast) {
    Ast temp_ast;
    facteur(&temp_ast);
    suite_seq_facteur(temp_ast, ast);
}





void suite_seq_facteur(Ast temp_ast, Ast *ast) {
    Ast next_ast, result_ast;
    TypeOperateur operateur;
    
    if (op2(&operateur)) {
        facteur(&next_ast);
        result_ast = creer_operation(operateur, temp_ast, next_ast);
        suite_seq_facteur(result_ast, ast);
    } else {
        *ast = temp_ast;
    }
}





void facteur(Ast *ast) {
    switch (lexeme_courant().nature) {

        case ENTIER:
            *ast = creer_valeur(lexeme_courant().valeur);
            avancer();
            break;

        case PARO:
            avancer();
            rec_eag(ast);
            if (lexeme_courant().nature == PARF) {
                avancer();
            } else {
                printf("SYNTAX ERROR: Parenthèse fermée manquante (ligne %u, colonne %u)\n", lexeme_courant().ligne, lexeme_courant().colonne);
                exit(1);
            }
            break;
   
        case IDF:
            *ast = creer_idf(lexeme_courant().chaine);
            avancer();
            break;

        default:
            printf("SYNTAX ERROR: Nombre ou parenthèse ouverte manquant/manquante (ligne %u, colonne %u)\n", lexeme_courant().ligne, lexeme_courant().colonne);
            exit(1);
    }
}





int op1(TypeOperateur *operateur) {

    switch (lexeme_courant().nature) {

        case PLUS:
        case MOINS:
            *operateur = Operateur(lexeme_courant().nature);
            avancer();
            return 1;

        default:
            return 0;
    }
}





int op2(TypeOperateur *operateur) {

    switch (lexeme_courant().nature) {

        case MUL:
        case DIV:
            *operateur = Operateur(lexeme_courant().nature);
            avancer();
            return 1;

        default:
            return 0;
    }
}




/* -------------------------------------- TP5-6 --------------------------------------*/




void rec_inst(Ast *A) {
    *A = NULL; 

    switch (lexeme_courant().nature) {
        case IDF: {
            char idf[MAX_ID_LENGTH];
            strcpy(idf, lexeme_courant().chaine);
            Ast idf_ast = creer_idf(idf);
            avancer();

            if (lexeme_courant().nature == AFF) {
                avancer();
                Ast expr = NULL;
                rec_eag(&expr);
                *A = creer_affection(idf_ast, expr);

                if (lexeme_courant().nature == SEPINST) {
                }
            }
            break;
        }
        case LIRE:
            avancer();
            rec_lire(A);
            break;

        case ECRIRE:
            avancer();
            rec_ecrire(A);
            break;

        case SI:
            avancer();
            rec_si(A);
            break;
            
        case TANTQUE:
            avancer();
            rec_tantque(A);
            break;

        case AFFICHER:
            avancer();
            rec_afficher(A);
            break;

        default:
            fprintf(stderr, "Erreur: Instruction non reconnue (Lexème: %s)\n", lexeme_courant().chaine);
            exit(EXIT_FAILURE);
    }
}





void rec_seq_inst(Ast *A) { 
    Ast A1 = NULL;
    if (est_debut_instruction()) {
        rec_inst(&A1);
        *A = A1;

        if (lexeme_courant().nature == SEPINST) {
            avancer();
            Ast A2 = NULL;
            rec_seq_inst(&A2);
            if (A2 != NULL) {
                *A = creer_sepinst(A1, A2);
            }
        }
    } else {
        *A = NULL; 
    }
}





int est_debut_instruction() {
    Nature_Lexeme n = lexeme_courant().nature;
    return n == IDF || n == LIRE || n == ECRIRE || n== SI || n == TANTQUE || n == AFFICHER;
}





void rec_lire(Ast *A) {
    Ast idf;
/*
    if (lexeme_courant().nature != LIRE) {
        fprintf(stderr, "Erreur: mot-clé 'lire' attendu\n");
        exit(EXIT_FAILURE);
    } */
    

    if (lexeme_courant().nature != PARO) {
        fprintf(stderr, "Erreur: '(' attendu après 'lire'\n");
        exit(EXIT_FAILURE);
    }
    avancer();

    if (lexeme_courant().nature != IDF) {
        fprintf(stderr, "Erreur: identifiant attendu après 'lire('\n");
        exit(EXIT_FAILURE);
    }
    idf = creer_idf(lexeme_courant().chaine);
    avancer();

    if (lexeme_courant().nature != PARF) {
        fprintf(stderr, "Erreur: ')' attendu après identifiant\n");
        exit(EXIT_FAILURE);
    }
    avancer();

    if (lexeme_courant().nature != SEPINST) {
        fprintf(stderr, "Erreur: ';' attendu après 'lire'\n");
        exit(EXIT_FAILURE);
    }

    *A = creer_lire(idf);
}





void rec_ecrire(Ast *A) {
    Ast expr;

  /*  if (lexeme_courant().nature != ECRIRE) {
        fprintf(stderr, "Erreur: mot-clé 'ecrire' attendu (reçu: %s)\n",
                lexeme_courant().chaine);
        exit(EXIT_FAILURE);
    }*/
    
    if (lexeme_courant().nature != PARO) {
        fprintf(stderr, "Erreur: '(' attendu après 'ecrire' (reçu: %s)\n",
                lexeme_courant().chaine);
        exit(EXIT_FAILURE);
    }
    avancer();

    rec_eag(&expr);

    if (lexeme_courant().nature != PARF) {
        fprintf(stderr, "Erreur: ')' attendu après expression (reçu: %s)\n",
                lexeme_courant().chaine);
        exit(EXIT_FAILURE);
    }
    avancer();

    if (lexeme_courant().nature != SEPINST) {
        fprintf(stderr, "Erreur: ';' attendu après 'ecrire' (reçu: %s)\n",
                lexeme_courant().chaine);
        exit(EXIT_FAILURE);
    }

    *A = creer_ecrire(expr);
}



/* -------------------------------------- TP7 --------------------------------------*/



void rec_si(Ast *A) {
   /* if (lexeme_courant().nature != SI) {
        fprintf(stderr, "Erreur Ligne %u Colonne %u: Mot-clé 'SI' attendu.\n",
                lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }*/
    Ast condition_ast = NULL;
    rec_condition(&condition_ast);
    if (lexeme_courant().nature != ALORS) {
        fprintf(stderr, "Erreur Ligne %u Colonne %u: Mot-clé 'ALORS' attendu après la condition.\n", lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }
    avancer();
    Ast alors_ast = NULL;
    rec_seq_inst(&alors_ast);
    Ast sinon_ast = NULL;
    if (lexeme_courant().nature == SINON) {
        avancer();
        rec_seq_inst(&sinon_ast);
    }
    if (lexeme_courant().nature != FSI) {
         fprintf(stderr, "Erreur Ligne %u Colonne %u: Mot-clé 'FSI' attendu pour terminer l'instruction SI.\n",
                lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }
    avancer();
    *A = creer_if(condition_ast, alors_ast, sinon_ast);
}





void rec_facteur_logique(Ast *A) {
    if (lexeme_courant().nature == NON) {
        avancer();
        Ast A_operand = NULL;
        rec_facteur_logique(&A_operand); 
        *A = creer_operation(N_NON, NULL, A_operand); 
    } else if (lexeme_courant().nature == PARO) {
        avancer();
        rec_condition(A);
        if (lexeme_courant().nature == PARF) {
            avancer(); 
        } else {
            fprintf(stderr, "Erreur Ligne %d Col %d: Parenthèse fermante ')' manquante dans la condition.\n", lexeme_courant().ligne, lexeme_courant().colonne);
            exit(1);
        }
    } else {
        Ast Ag = NULL, Ad = NULL;
        TypeOperateur Op;
        rec_eag(&Ag);
        if (lexeme_courant().nature != OPCOMP) {
             fprintf(stderr, "Erreur Ligne %d Col %d: Opérateur de comparaison attendu.\n",
                    lexeme_courant().ligne, lexeme_courant().colonne);
            exit(EXIT_FAILURE);
        }
        rec_opcomp(&Op);
        rec_eag(&Ad);
        *A = creer_operation(Op, Ag, Ad);
    }
}





void rec_terme_logique(Ast *A) {
    Ast A1, A2, Res;
    rec_facteur_logique(&A1); 
    while (lexeme_courant().nature == ET) {
        avancer(); 
        rec_facteur_logique(&A2);
        Res = creer_operation(N_ET, A1, A2);
        A1 = Res;
    }
    *A = A1;
}





void rec_condition(Ast *A) {
    Ast A1, A2, Res;
    rec_terme_logique(&A1);
    while (lexeme_courant().nature == OU) {
        avancer();
        rec_terme_logique(&A2);
        Res = creer_operation(N_OU, A1, A2);
        A1 = Res;
    }
    *A = A1;
}





void rec_opcomp(TypeOperateur *Op) {
    if (lexeme_courant().nature != OPCOMP)
    {
        fprintf(stderr, "Erreur: Opérateur de comparaison attendu\n");
        exit(EXIT_FAILURE);
    }

    if (strcmp(lexeme_courant().chaine, ">") == 0) {
        *Op = N_SUP;

    } else if (strcmp(lexeme_courant().chaine, "<") == 0) {
        *Op = N_INF;

    } else if (strcmp(lexeme_courant().chaine, "==") == 0) {
        *Op = N_EG;

    } else if (strcmp(lexeme_courant().chaine, ">=") == 0) {
        *Op = N_SUP_EG;

    } else if (strcmp(lexeme_courant().chaine, "<=") == 0) {
        *Op = N_INF_EG;

    } else if (strcmp(lexeme_courant().chaine, "!=") == 0) {
        *Op = N_DIFF;

    } else {
        fprintf(stderr, "Erreur: Opérateur de comparaison non reconnu '%s'\n", lexeme_courant().chaine);
        exit(EXIT_FAILURE);
    }
    avancer();
}



/* -------------------------------------- TP8 --------------------------------------*/



void rec_tantque(Ast *A) {

    Ast condition_ast = NULL;
    rec_condition(&condition_ast);

    if (lexeme_courant().nature != FAIRE) {
        fprintf(stderr, "Erreur syntaxique (Ligne %u, Colonne %u): Mot-clé 'FAIRE' attendu après la condition du TANTQUE.\n", lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }
    avancer();

    Ast seq_inst_ast = NULL;
    rec_seq_inst(&seq_inst_ast);

    if (lexeme_courant().nature != FINTQ) {
        fprintf(stderr, "Erreur syntaxique (Ligne %u, Colonne %u): Mot-clé 'FINTQ' attendu pour terminer la boucle TANTQUE.\n", lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }
    avancer();
    *A = creer_tantque(condition_ast, seq_inst_ast);
}





/* -------------------------------------- Afficher --------------------------------------*/





void rec_afficher(Ast *A) {
   /* if (lexeme_courant().nature == AFFICHER) {
         avancer();
    } else {
        fprintf(stderr, "Erreur interne: rec_afficher appelé sans lexème AFFICHER.\n");
        exit(EXIT_FAILURE);
    }*/

    if (lexeme_courant().nature != PARO) {
        fprintf(stderr, "Erreur Ligne %d Col %d: Parenthèse ouvrante '(' attendue après 'afficher'.\n", lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }
    avancer();
    printf("DEBUG: Dans rec_afficher, après avancer pour PARO. Lexeme courant: %s, Chaine: '%s'\n",
        Nature_vers_Chaine(lexeme_courant().nature), lexeme_courant().chaine);
    if (lexeme_courant().nature != CHAINE_LITTERALE) {
        fprintf(stderr, "Erreur Ligne %d Col %d: Chaîne de caractères (entre ') attendue après 'afficher('.\n",
                lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }

    Ast arg_chaine = creer_chaine(lexeme_courant().chaine);
    *A = creer_afficher_inst(arg_chaine);
    avancer();
    if (lexeme_courant().nature != PARF) {
        fprintf(stderr, "Erreur Ligne %d Col %d: Parenthèse fermante ')' attendue après la chaîne.\n", lexeme_courant().ligne, lexeme_courant().colonne);
        exit(EXIT_FAILURE);
    }
    avancer();
}



/* ------------------------------------------------------------------ */





TypeOperateur Operateur(Nature_Lexeme nature) {

    switch (nature) {

        case PLUS: 
            return N_PLUS;

        case MOINS: 
            return N_MOINS;

        case MUL: 
            return N_MUL;

        case DIV: 
            return N_DIV;

        default:
            printf("ERREUR: Opérateur inconnu\n");
            exit(1);
    }
}





/*----------------------------Analyser-----------------------------*/

int analyser(char *fichier, Ast *A){
    demarrer(fichier);
    init_table();
    *A = NULL;
    rec_seq_inst(A);
    if ((lexeme_courant().nature == FIN_SEQUENCE)) {
		printf("--- Syntaxe Correcte\n"); 
		afficher_t (*A); 
   		return 1 ;	

   	}else{
		printf("Syntaxe Incorrecte\n"); 
		return 0 ;} 
}