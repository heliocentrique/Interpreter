#include <stdlib.h>
#include <stdio.h> 
#include <string.h> 
#include "type_ast.h"
#include "ast_construction.h"



Ast creer_operation(TypeOperateur opr , Ast opde_gauche , Ast opde_droit) {

      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      if (expr == NULL) {
         perror("Erreur allocation mémoire creer_operation");
         exit(EXIT_FAILURE);
      }
      expr->nature = OPERATION;
      expr->operateur = opr;
      if (opde_droit == NULL || (opde_gauche == NULL && opr != N_NON)) {
         fprintf(stderr, "ERREUR_EXPRESSION: Operande NULL invalide pour operateur %d (gauche=%p, droite=%p)\n", opr, (void*)opde_gauche, (void*)opde_droit);
         exit(1) ;
      } else {
         expr->gauche = opde_gauche;
         expr->droite = opde_droit;
      } ;

      return expr ;
}



Ast creer_valeur(float val) { 

      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = VALEUR;
      expr->valeur = val;
      return expr ;
}



Ast creer_sepinst(Ast Ag , Ast Ad) {

      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_SEPINST;
      if (Ag == NULL || Ad == NULL) {
         printf("Erreur Arbre NULL\n") ;
	   exit(1) ;
      } else {
         expr->gauche = Ag;
         expr->droite = Ad;
      } ;
      return expr ;
}



Ast creer_idf(char *idf) {

        Ast expr ;
        expr = (Ast) malloc (sizeof(NoeudAst));
        expr->nature = N_IDF;
        expr->chaine = malloc(strlen(idf) + 1);  
    if (expr->chaine == NULL) {
        printf("Erreur : allocation mémoire échouée \n");
        exit(1);
    }
        strcpy(expr->chaine, idf);
        expr->gauche = NULL;
        expr->droite = NULL;
        return expr;
}



Ast creer_affection(Ast Ag , Ast Ad) {

      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_AFF;
      if (Ag == NULL || Ad == NULL) {
         printf("ERREUR_EXPR\n") ;
	   exit(1) ;
      } else {
         expr->gauche = Ag;
         expr->droite = Ad;
      } ;
      return expr ;
}



Ast creer_lire(Ast Ag) {

      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_LIRE;
      expr->gauche = Ag;
      expr->droite = NULL;
      return expr;
}



Ast creer_ecrire(Ast Ag) {

      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_ECRIRE;
      expr->gauche = Ag;
      expr->droite = NULL;
      return expr;
}



Ast creer_tantque(Ast condition, Ast seq_inst) {
      Ast expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_TANTQUE;
      expr->gauche = condition;
      expr->droite = seq_inst;
      return expr;
}



Ast creer_if(Ast condition, Ast alors, Ast sinon) {
      Ast n = (Ast)malloc(sizeof(struct noeud));
      if (n == NULL) {
          fprintf(stderr, "Erreur critique: Allocation mémoire échouée pour creer_if\n");
          exit(EXIT_FAILURE);
      }
      n->nature = N_SI;
      n->condition = condition;
      n->centre = alors;        
      n->droite = sinon;        
      n->gauche = NULL;         
      n->operateur = 0;              
      n->valeur = 0;           
      n->chaine = NULL;         
  
      return n; 
}



Ast creer_egal(Ast g, Ast d) {

      Ast A = (Ast)malloc(sizeof(struct noeud));
      if (A == NULL) {
          fprintf(stderr, "Erreur d'allocation mémoire\n");
          exit(EXIT_FAILURE);
      }
      A->nature = N_EG;
      A->gauche = g;
      A->droite = d;
      return A;
}



Ast creer_sup(Ast g, Ast d) {

      Ast A = (Ast)malloc(sizeof(struct noeud));
      if (A == NULL) {
          fprintf(stderr, "Erreur d'allocation mémoire\n");
          exit(EXIT_FAILURE);
      }
      A->nature = N_SUP;
      A->gauche = g;
      A->droite = d;
      return A;
}



Ast creer_inf(Ast g, Ast d) {

      Ast A = (Ast)malloc(sizeof(struct noeud));
      if (A == NULL) {
          fprintf(stderr, "Erreur d'allocation mémoire\n");
          exit(EXIT_FAILURE);
      }
      A->nature = N_INF;
      A->gauche = g;
      A->droite = d;
      return A;
}



Ast creer_supeg(Ast g, Ast d) {

      Ast A = (Ast)malloc(sizeof(struct noeud));
      if (A == NULL) {
          fprintf(stderr, "Erreur d'allocation mémoire\n");
          exit(EXIT_FAILURE);
      }
      A->nature = N_SUP_EG;
      A->gauche = g;
      A->droite = d;
      return A;
}



Ast creer_infeg(Ast g, Ast d) {

      Ast A = (Ast)malloc(sizeof(struct noeud));
      if (A == NULL) {
          fprintf(stderr, "Erreur d'allocation mémoire\n");
          exit(EXIT_FAILURE);
      }
      A->nature = N_INF_EG;
      A->gauche = g;
      A->droite = d;
      return A;
}



Ast creer_diff(Ast g, Ast d) {

      Ast A = (Ast)malloc(sizeof(struct noeud));
      if (A == NULL) {
          fprintf(stderr, "Erreur d'allocation mémoire\n");
          exit(EXIT_FAILURE);
      }
      A->nature = N_DIFF;
      A->gauche = g;
      A->droite = d;
      return A;
}



Ast creer_non(Ast operande) {
      if (operande == NULL) {
           fprintf(stderr,"Erreur construction AST: opérande NULL pour NON\n");
           exit(1);
      }
      return creer_operation(N_NON, NULL, operande);
}



Ast creer_chaine(char *texte) {
      Ast expr;
      size_t longueur_texte; 
  
      
      if (texte == NULL) {
           fprintf(stderr, "ERREUR CRITIQUE: texte est NULL dans creer_chaine\n");
           exit(EXIT_FAILURE);
      }

      expr = (Ast) malloc(sizeof(NoeudAst));
      if (expr == NULL) {
          perror("Erreur allocation mémoire creer_chaine (NoeudAst)");
          exit(EXIT_FAILURE);
      }
      expr->nature = N_CHAINE;
  
      longueur_texte = strlen(texte); 
      
      expr->valeurChaine = (char *) malloc(longueur_texte + 1);

      if (expr->valeurChaine == NULL) {
          perror("Erreur allocation mémoire creer_chaine (valeurChaine)");
          free(expr);
          exit(EXIT_FAILURE);
      }
  
      strcpy(expr->valeurChaine, texte); 
      expr->operateur = 0;
      expr->condition = NULL;
      expr->gauche = NULL;
      expr->droite = NULL;
      expr->valeur = 0.0;
      expr->chaine = NULL; 
      return expr;
  }

  

Ast creer_afficher_inst(Ast argument) {
      Ast expr;
      expr = (Ast) malloc(sizeof(NoeudAst));
      if (expr == NULL) {
          perror("Erreur allocation mémoire creer_afficher_inst");
          exit(EXIT_FAILURE);
      }
      expr->nature = N_AFFICHER;
      expr->gauche = argument;
      expr->droite = NULL;
      expr->centre = NULL;
      expr->condition = NULL;
      expr->operateur = 0;
      expr->valeur = 0.0;
      expr->chaine = NULL;
      expr->valeurChaine = NULL;
      return expr;
  }