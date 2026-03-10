/* ------------------------------------------------------------------------
-- paquetage analyse_lexicale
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

#include <string.h>
#include <stdlib.h> 
#include <stdio.h> 
#include <stdbool.h>

#include "lecture_caracteres.h"
#include "analyse_lexicale.h"

   /* --------------------------------------------------------------------- */

#define NB_MOTS_CLES 13
char mots_cles[NB_MOTS_CLES][20] = {"lire", "ecrire", "si", "alors", "sinon", "fsi", "tantque", "faire", "fintq", "et", "ou", "non", "afficher"}; // Ajouter les nouveaux
Nature_Lexeme natureMotCle[NB_MOTS_CLES] = {LIRE, ECRIRE, SI, ALORS, SINON, FSI, TANTQUE, FAIRE, FINTQ, ET, OU, NON, AFFICHER}; // Ajouter les natures correspondantes

#define MAX_CHAINE_LEXEME 256 




   Lexeme lexeme_en_cours ;

   void ajouter_caractere (char *s, char c);
   Nature_Caractere nature_caractere (char c);
   int est_carac(char c);
   int est_separateur(char c ) ;
   int est_chiffre(char c ) ;
   int est_symbole(char c ) ;
   void reconnaitre_lexeme();

   /* --------------------------------------------------------------------- */

   void demarrer(char *nom_fichier) {
      demarrer_car(nom_fichier);
      avancer();
   }

   /* --------------------------------------------------------------------- */

   void avancer() {
      reconnaitre_lexeme();
   } 

   /* --------------------------------------------------------------------- */

   Lexeme lexeme_courant() {
      return lexeme_en_cours;
   } 

   /* --------------------------------------------------------------------- */

   int fin_de_sequence() {
      return lexeme_en_cours.nature == FIN_SEQUENCE;
   }

   /* --------------------------------------------------------------------- */

   void arreter() {
      arreter_car() ;
   }

   /* --------------------------------------------------------------------- */



   double puissance(double base, int exposant) {
      double resultat = 1.0;
  
      if (exposant > 0) {
          for (int i = 0; i < exposant; ++i) {
              resultat *= base;
          }
      } else if (exposant < 0) {
          for (int i = 0; i > exposant; --i) {
              resultat /= base;
          }
      }
  
      return resultat;
  }



   void reconnaitre_lexeme() {
      typedef enum {E_INIT, E_ENTIER, E_FIN, E_DECIM, E_LETTRE, E_OPCOMP_SUITE, E_EGAL_OU_AFF, E_CHAINE} Etat_Automate ;
      Etat_Automate etat=E_INIT;
      bool a_ignore_quelque_chose;
     while (true) { 
      a_ignore_quelque_chose = false; 

      if (est_separateur(caractere_courant())) {
          a_ignore_quelque_chose = true; 
          while (est_separateur(caractere_courant())) {
              avancer_car();
          }
      }

      if (caractere_courant() == '~') {
          a_ignore_quelque_chose = true; 
          while (!fin_de_sequence_car() && caractere_courant() != '\n') {
              avancer_car();
          }
          if (!fin_de_sequence_car()) {
              avancer_car();
          }
      }

      if (!a_ignore_quelque_chose || fin_de_sequence_car()) {
          break;
      }
  }

     lexeme_en_cours.chaine[0] = '\0' ;
     lexeme_en_cours.longeur = 0;

    while (etat != E_FIN) {

	    switch (etat) {

		  case E_INIT: 

			switch(nature_caractere(caractere_courant())) {
 
				case C_FIN_SEQUENCE: 
             		lexeme_en_cours.nature = FIN_SEQUENCE;
                	etat = E_FIN;
					break ;


				case CHIFFRE: 
		     		   lexeme_en_cours.nature = ENTIER;
                	lexeme_en_cours.ligne = numero_ligne();
                	lexeme_en_cours.colonne = numero_colonne();
                  lexeme_en_cours.longeur++;
		     		   ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
               	lexeme_en_cours.valeur = caractere_courant() - '0';
               	etat = E_ENTIER;
		   			avancer_car() ;
					break ;
            
            case POINT: 
                  lexeme_en_cours.nature = ENTIER;
                  lexeme_en_cours.ligne = numero_ligne();
                  lexeme_en_cours.colonne = numero_colonne();
                  ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                  etat = E_DECIM;
                  avancer_car() ;
             break ;

				case SYMBOLE: 
		       		lexeme_en_cours.ligne = numero_ligne();
               	lexeme_en_cours.colonne = numero_colonne();
		       		ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
               		switch (caractere_courant()) {
               		  case '+':
               			lexeme_en_cours.nature = PLUS;
               			etat = E_FIN;
			   			break;
               		  case '-':
               			lexeme_en_cours.nature = MOINS;
               			etat = E_FIN;
			   			break;
               		  case '*':
               			lexeme_en_cours.nature = MUL;
               			etat = E_FIN;
			   			break;
                        case '/':
               			lexeme_en_cours.nature = DIV;
               			etat = E_FIN;
			   			break;
                        case '(':
               			lexeme_en_cours.nature = PARO;
               			etat = E_FIN;
			   			break;
                        case ')':
               			lexeme_en_cours.nature = PARF;
               			etat = E_FIN;
			   			break;
                        case '=':
               			etat = E_EGAL_OU_AFF;
			   			break;
                        case ';':
               			lexeme_en_cours.nature = SEPINST;
               			etat = E_FIN;
			   			break;
                        case '>':
                        case '<':
                        case '!':
                        lexeme_en_cours.nature = OPCOMP;
                        etat = E_OPCOMP_SUITE;
                     break;
		       		default:
						printf("Erreur_Lexicale") ;
				 		exit(0) ;
				 	} ;
		   		avancer_car() ;
					break ;

            case CARAC:
               lexeme_en_cours.nature = IDF;
               lexeme_en_cours.ligne = numero_ligne();
               lexeme_en_cours.colonne = numero_colonne();
               ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
               etat = E_LETTRE;
               avancer_car() ;
					break ;
            case APOSTROPHE:
               lexeme_en_cours.nature = CHAINE_LITTERALE; 
               lexeme_en_cours.ligne = numero_ligne();
               lexeme_en_cours.colonne = numero_colonne(); 
               lexeme_en_cours.chaine[0] = '\0'; 
               etat = E_CHAINE;                 
               avancer_car();                
               break; 
            default:
               fprintf(stderr, "\nErreur Lexicale Ligne %d Colonne %d: Caractère '%c' (code %d) inconnu ou inattendu.\n",
                      numero_ligne(), numero_colonne(), caractere_courant(), caractere_courant());
               exit(1); 
               break;
		           
		} ;
		break ;

      case E_ENTIER:
      switch (nature_caractere(caractere_courant())) {
          case CHIFFRE:
              if (etat != E_ENTIER) { 
                  lexeme_en_cours.valeur = 0;
              }
              ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
              lexeme_en_cours.longeur++;
              lexeme_en_cours.valeur = lexeme_en_cours.valeur * 10 + (caractere_courant() - '0');
              etat = E_ENTIER;
              avancer_car();
              break;
          
          case POINT:
              ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
              etat = E_DECIM;
              avancer_car();
              break;
  
          default:
              lexeme_en_cours.nature = ENTIER;
              etat = E_FIN;
              break;
      }
      break;

      case E_DECIM: 
         switch(nature_caractere(caractere_courant())) {
			    case CHIFFRE:
		  			ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
               lexeme_en_cours.valeur = lexeme_en_cours.valeur + ((caractere_courant() - '0') * (puissance(10, -(numero_colonne() - lexeme_en_cours.colonne - lexeme_en_cours.longeur))));
               etat = E_DECIM;
            	avancer_car ();
					break ;

				default:
               etat = E_FIN;
               break;
            };
      break;

      case E_LETTRE: 
         if (est_carac(caractere_courant()) || est_chiffre(caractere_courant()) || caractere_courant() == '_') {
            ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
            etat = E_LETTRE; 
            avancer_car();
         } else {
                    lexeme_en_cours.nature = IDF;
                    for (int i = 0; i < NB_MOTS_CLES; i++) {
                        if (strcasecmp(lexeme_en_cours.chaine, mots_cles[i]) == 0) {
                            lexeme_en_cours.nature = natureMotCle[i];
                            break;
                        }
                    }
            etat = E_FIN;
         }
      break;

      case E_CHAINE:
      switch (nature_caractere(caractere_courant())) {

          case APOSTROPHE:
              etat = E_FIN;
              avancer_car();
              break;

          case C_FIN_SEQUENCE:
              fprintf(stderr, "\nErreur Lexicale Ligne %d Colonne %d: Chaîne de caractères non terminée (manque ').\n", lexeme_en_cours.ligne, lexeme_en_cours.colonne); 
              exit(1);
              break;

          case ERREUR_CAR:
              if (caractere_courant() == '\n') {
                  fprintf(stderr, "\nErreur Lexicale Ligne %d: Saut de ligne non autorisé dans une chaîne (commencée ligne %d, col %d).\n", numero_ligne()-1, lexeme_en_cours.ligne, lexeme_en_cours.colonne);
                  exit(1);
              }
              ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
              etat = E_CHAINE;
              avancer_car();
              break;

          default:
              ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
              etat = E_CHAINE;
              avancer_car();
              break;
      }
      break;

      case E_OPCOMP_SUITE:
      if (caractere_courant() == '=') {
         ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
         lexeme_en_cours.nature = OPCOMP;
         avancer_car();
      }
      etat = E_FIN;
      break;

      case E_FIN:
		break ;

      case E_EGAL_OU_AFF:
         if (caractere_courant() == '=') { 
            ajouter_caractere(lexeme_en_cours.chaine, caractere_courant());
            lexeme_en_cours.nature = OPCOMP;
            avancer_car();
         } else {
                    lexeme_en_cours.nature = AFF;
                }
            etat = E_FIN;
                break;
	    
	  } ;
	} ; 
}



   /* --------------------------------------------------------------------- */

   

void ajouter_caractere (char *s, char c) {
   int l = strlen(s);
   if (l < MAX_CHAINE_LEXEME - 1) {
       s[l] = c;
       s[l+1] = '\0';
   } else {
       fprintf(stderr, "\nErreur Lexicale: Lexeme trop long (dépasse %d caractères) commençant ligne %d, col %d.\n",
               MAX_CHAINE_LEXEME - 1, lexeme_en_cours.ligne, lexeme_en_cours.colonne);
       exit(EXIT_FAILURE);
   }
}



   /* --------------------------------------------------------------------- */



   Nature_Caractere nature_caractere (char c) {
	   if (fin_de_sequence_car(c)) return C_FIN_SEQUENCE;
	   if (est_chiffre(c)) return CHIFFRE;
      if (c == '\'') return APOSTROPHE;
	   if (est_symbole(c)) return SYMBOLE;
      if (est_carac(c)) return CARAC;
      if (c == '.') return POINT;
	   return ERREUR_CAR ;
   };

      /* --------------------------------------------------------------------- */


   int est_carac(char c) { 
      return (c >= 'a' &&  c <= 'z' ) ||  (c >= 'A' && c <= 'Z') ;
   }
   /* --------------------------------------------------------------------- */


   int est_separateur(char c) { 
      return c == ' ' || c == '\t' || c == '\n' ;
   }

   /* --------------------------------------------------------------------- */


   int est_chiffre(char c) {
      return c >= '0' && c <= '9' ;
   }

   /* --------------------------------------------------------------------- */

  
   int est_symbole(char c)  {
      switch (c) {
      case '+':  
	 	case '-':  
	 	case '*':
	 	case '/':
      case '(':
      case ')':
      case ';':
      case '=':
      case '>':
      case '<':
      case '!':
            return 1;

        default:
            return 0;
      } 
   }

   /* --------------------------------------------------------------------- */


   char *Nature_vers_Chaine (Nature_Lexeme nature) {
	switch (nature) {
		case ENTIER: return "ENTIER" ;
		case PLUS: return "PLUS" ;
      		case MOINS: return "MOINS" ;            
      		case MUL: return "MUL" ;
            case DIV: return "DIV"; 
            case PARO: return "PARO";
            case PARF: return "PARF";
            case AFF: return "AFF";
            case IDF: return "IDF";
            case SEPINST: return "SEPINST";
            case LIRE : return "LIRE";
            case ECRIRE : return "ECRIRE";             
      		case FIN_SEQUENCE: return "FIN_SEQUENCE"; 
            case SI: return "SI";
            case ALORS: return "ALORS";
            case SINON: return "SINON";
            case FSI: return "FSI";
            case OPCOMP: return "OPCOMP";
            case TANTQUE: return "TANTQUE";
            case FAIRE: return "FAIRE";     
            case FINTQ: return "FINTQ";
            case ET: return "ET";     
            case OU: return "OU";
            case NON: return "NON"; 
            case AFFICHER: return "AFFICHER";
            case CHAINE_LITTERALE: return "CHAINE_LITTERALE";  
      		default: return "ERREUR" ;            
	} ;
   } 


   
   /* --------------------------------------------------------------------- */



void afficherL(Lexeme l) {
   switch (l.nature) {
      case FIN_SEQUENCE:
         break;
      default:
         printf("(L%d, C%d) : ", l.ligne, l.colonne);
         printf("[%s", Nature_vers_Chaine(l.nature));
         printf(", '%s'", l.chaine);
         if (l.nature == ENTIER) { 
             printf(", valeur=%f", l.valeur);
         }
         printf("]");
   } ;
}

   /* --------------------------------------------------------------------- */

