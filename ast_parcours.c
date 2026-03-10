#include <stdlib.h>
#include <stdio.h>
#include "type_ast.h"
#include "ast_parcours.h"    
#include "table_symbole.h"



void aff_operateur(TypeOperateur op);
float evaluation(Ast expr);
void afficher_t(Ast expr);



void interpreter_aff(Ast noeud_aff);
void interpreter(Ast A);
void interpreter_lire(Ast noeud_lire);
void interpreter_ecrire(Ast noeud_ecrire);
void interpreter_si(Ast A);



/* ------------------------------------------------------------------------------------------------------------- */



void aff_operateur(TypeOperateur op){
  switch (op)
  {
  case N_PLUS:
      printf(" + ");
      break;
  case N_MOINS:
      printf(" - ");
      break;
  case N_MUL:
      printf(" * ");
      break;
  case N_DIV:
      printf(" / ");
      break;
  case N_INF:
      printf(" < ");
      break;
  case N_SUP:
      printf(" > ");
      break;
  case N_SUP_EG:
      printf(" >= ");
      break;
  case N_INF_EG:
      printf(" <= ");
      break;
  case N_EG:
      printf(" == ");
      break;
  case N_DIFF:
      printf(" != ");
      break;
  case N_ET:
      printf(" && ");
      break;
  case N_OU:
      printf(" || ");
      break;
  case N_NON:
      printf(" NON ");
      break;
  default:
      printf(" ? ");
      break;
  }
}





float evaluation(Ast expr) {
  if (expr == NULL) { 
    fprintf(stderr, "Erreur evaluation: noeud NULL.\n");
    exit(1);
  }

  float Vg, Vd;

	switch(expr->nature)
	{

	  case VALEUR:
		return expr->valeur;

    case N_IDF: { 
      if (rechercher_symbole(expr->chaine, &Vg)) {
          return Vg;
      } else {
          fprintf(stderr, "Erreur exécution: Variable '%s' non definie \n", expr->chaine);
          afficher_table();
          exit(1);
      }
      break; 
    }

	  case OPERATION:
    Vg = evaluation(expr->gauche);
    Vd = evaluation(expr->droite);
		switch (expr->operateur)
		{

			case N_PLUS:
			  return evaluation(expr->gauche)+evaluation(expr->droite);
	
			case N_MOINS:
			  return evaluation(expr->gauche)-evaluation(expr->droite);

			case N_MUL:
			  return evaluation(expr->gauche)*evaluation(expr->droite);

			case N_DIV:
			  if (evaluation(expr->droite) == 0) {
				  printf("ERREUR : On ne peut pas diviser par 0 \n");
			  	exit(1); 
			  }else{
				return evaluation(expr->gauche)/evaluation(expr->droite);}
			default:
			  exit(1);  
		}
 
	   default:
		exit(2); 
	}

}





void afficher_t(Ast expr){
    if (expr == NULL)
    {
        printf("NULL");
        return;
    }

    switch (expr->nature)
    {
    case VALEUR:
        printf("%d", (int)expr->valeur); 
        break;

    case N_IDF:
    {
        float v;
        if (rechercher_symbole(expr->chaine, &v))
        {
            printf("%s ( %d )", expr->chaine, (int)v);
        }
        else
        {
            printf("%s ( indefinie )", expr->chaine);
        }
        break;
    }

    case OPERATION:
        printf(" ( ");
        afficher_t(expr->gauche);
        aff_operateur(expr->operateur);
        afficher_t(expr->droite);
        printf(" ) ");
        break;

    case N_AFF:
        printf(" [ Aff : ");
        afficher_t(expr->gauche);
        printf(" = ");
        afficher_t(expr->droite);
        printf(" ] ");
        break;

    case N_LIRE:
        printf(" [ Lire : ");
        afficher_t(expr->gauche);
        printf(" ] ");
        break;

    case N_ECRIRE:
        printf(" [ Ecrire : ");
        afficher_t(expr->gauche);
        printf(" ] ");
        break;

    case N_SEPINST:
        printf("Sequence : \n");
        afficher_t(expr->gauche);
        printf(" ; \n");
        afficher_t(expr->droite);
        break;

    case N_SI:
        printf("si (");
        afficher_t(expr->condition); 
        printf(") alors ");
        afficher_t(expr->centre);   
        printf(" sinon ");
        afficher_t(expr->droite);  
        break; 

    case N_TANTQUE:
        printf(" TANTQUE (");
        afficher_t(expr->gauche); 
        printf(") FAIRE ");
        afficher_t(expr->droite); 
        printf(" FAIT ");
        break;

    case N_CHAINE: 
        printf("'%s'", expr->valeurChaine ? expr->valeurChaine : ""); 
        break;

    case N_AFFICHER: 
        printf("[Afficher: ");
        afficher_t(expr->gauche); 
        printf("]");
        break;

    default:
        printf(" [ Noeud inconnu ] ");
        break;
    }
}




void interpreter_aff(Ast A) {
  /*printf("arrivé a interpreter_aff\n");*/
  float val = evaluation(A->droite);
  inserer_symbole(A->gauche->chaine, val);
}






void interpreter(Ast A) {
  /*printf("arrivé a interpreter\n");*/
  if (A == NULL) return;

  switch (A->nature) {
      case N_SEPINST:
          interpreter(A->gauche);
          interpreter(A->droite);
          break;
      case N_AFF:
          interpreter_aff(A);
          break;
      case N_LIRE:
          interpreter_lire(A);
          break;
      case N_ECRIRE:
          interpreter_ecrire(A);
          break;
      case N_SI:
          interpreter_si(A);
          break;
      case N_TANTQUE:
          interpreter_tantque(A);
          break;
      case N_AFFICHER:
          interpreter_afficher(A);
          break;
      default:
          fprintf(stderr, "Erreur: instruction non reconnue\n");
          exit(EXIT_FAILURE);
  }
}





void interpreter_lire(Ast A) {
  /*printf("arrivé a interpreter_lire\n");*/
  if (A == NULL || A->nature != N_LIRE) {
      fprintf(stderr, "Erreur: nœud de lecture invalide\n");
      exit(EXIT_FAILURE);
  }
  float valeur; 
  printf("Entrez la valeur de %s: ", A->gauche->chaine);
  if (scanf("%f", &valeur) != 1) { 
      fprintf(stderr, "Erreur de lecture (attendu: nombre flottant)\n");
      while(getchar()!='\n');
      exit(EXIT_FAILURE);
  }
  inserer_symbole(A->gauche->chaine, valeur);
}





void interpreter_ecrire(Ast A) {
  /*printf("arrivé a interpreter_ecrire\n");*/
  if (A == NULL || A->nature != N_ECRIRE) {
      fprintf(stderr, "Erreur: nœud d'écriture invalide\n");
      exit(EXIT_FAILURE);
  }

  float valeur = evaluation(A->gauche);
  printf(">>> %g\n", valeur);
}







void interpreter_si(Ast A) {
    if (A == NULL || A->nature != N_SI || A->condition == NULL) {
        fprintf(stderr, "Erreur interne: Structure SI invalide pour l'interprétation\n");
        exit(EXIT_FAILURE);
    }
    int condition_result = evaluation_booleenne(A->condition);
    if (condition_result) { 
        if (A->centre != NULL) {
            interpreter(A->centre);
        } 
    } else { 
        if (A->droite != NULL) {
            interpreter(A->droite);
        } 
    }
}




void interpreter_tantque(Ast A) {
    if (A == NULL || A->nature != N_TANTQUE || A->gauche == NULL) { 
         fprintf(stderr, "Erreur interne: Structure TANTQUE invalide pour l'interprétation\n");
         exit(EXIT_FAILURE);
    }

    while (evaluation_booleenne(A->gauche)) {
        if (A->droite != NULL) {
           interpreter(A->droite);
        } else {
           break; 
        }
    }
}


void interpreter_afficher(Ast A) {
    if (A == NULL || A->nature != N_AFFICHER || A->gauche == NULL) {
        fprintf(stderr, "Erreur interne: Nœud N_AFFICHER invalide pour l'interprétation.\n");
        exit(EXIT_FAILURE);
    }

    Ast argument = A->gauche;

    if (argument->nature != N_CHAINE || argument->valeurChaine == NULL) {
         fprintf(stderr, "Erreur interne: Argument de N_AFFICHER n'est pas N_CHAINE valide.\n");
         exit(EXIT_FAILURE);
    }
    printf("%s\n", argument->valeurChaine);
}



int evaluation_booleenne(Ast condition) {
    if (condition == NULL) {
        fprintf(stderr, "Erreur evaluation booleenne: condition NULL\n");
        exit(1);
    }

    if (condition->nature == OPERATION) {
        switch (condition->operateur) {
            case N_ET: {
                int gauche = evaluation_booleenne(condition->gauche);
                if (!gauche) return 0;
                return evaluation_booleenne(condition->droite);
            }
            case N_OU: {
                int gauche = evaluation_booleenne(condition->gauche);
                if (gauche) return 1;
                return evaluation_booleenne(condition->droite);
            }
            case N_NON:
                if (condition->droite == NULL) {
                     fprintf(stderr, "Erreur evaluation booleenne: opérande manquant pour NON\n");
                     exit(1);
                }
                int resultat_operande = evaluation_booleenne(condition->droite);
                return !resultat_operande;

            case N_SUP:
                if (!condition->gauche || !condition->droite) { /* Erreur */ exit(1); }
                return (evaluation(condition->gauche) > evaluation(condition->droite));
            case N_INF:
                if (!condition->gauche || !condition->droite) { /* Erreur */ exit(1); }
                return (evaluation(condition->gauche) < evaluation(condition->droite));
            case N_EG:
                if (!condition->gauche || !condition->droite) { /* Erreur */ exit(1); }
                return (evaluation(condition->gauche) == evaluation(condition->droite));
            case N_SUP_EG:
                if (!condition->gauche || !condition->droite) { /* Erreur */ exit(1); }
                return (evaluation(condition->gauche) >= evaluation(condition->droite));
            case N_INF_EG:
                 if (!condition->gauche || !condition->droite) { /* Erreur */ exit(1); }
                return (evaluation(condition->gauche) <= evaluation(condition->droite));
            case N_DIFF:
                 if (!condition->gauche || !condition->droite) { /* Erreur */ exit(1); }
                return (evaluation(condition->gauche) != evaluation(condition->droite));

            default:
                fprintf(stderr, "Erreur evaluation booleenne: operateur inconnu dans condition (%d)\n", condition->operateur);
                exit(1);
        }
    } else {
         fprintf(stderr, "Erreur evaluation booleenne: nature de noeud inattendue dans condition (%d)\n", condition->nature);
         exit(1);
    }
}




void liberer_ast(Ast A) {
    if (A == NULL) {
        return; 
    }

    switch (A->nature) {
        case OPERATION:
            liberer_ast(A->gauche); 
            liberer_ast(A->droite); 
            break;

        case N_AFF:
        case N_SEPINST:
        case N_TANTQUE: 
            liberer_ast(A->gauche);
            liberer_ast(A->droite);
            break;

        case N_SI:
            liberer_ast(A->condition);
            liberer_ast(A->centre);
            liberer_ast(A->droite);
            break;

        case N_LIRE:
        case N_ECRIRE:
            liberer_ast(A->gauche);
            break;

        case N_IDF:
            if (A->chaine != NULL) {
                free(A->chaine);
                A->chaine = NULL; 
            }
            break;

        case VALEUR:
            break;

        case N_AFFICHER: 
            liberer_ast(A->gauche); 
            break;

        case N_CHAINE: 
            if (A->valeurChaine != NULL) {
                free(A->valeurChaine); 
                A->valeurChaine = NULL;
            }
            break;

        default:
            break;
    }
    free(A);
}