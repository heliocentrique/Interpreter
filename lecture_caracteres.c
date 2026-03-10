
/* ------------------------------------------------------------------------
-- module letcure_caracteres
--
-- sequence de caracteres
--
-- P. Habraken : 12 novembre 2002
-- L. Mounier : Aout 2016 (version en C)
 ------------------------------------------------------------------------ */


 #include <stdio.h>
 #include <string.h>
 #include <stdlib.h>
 
 #include "lecture_caracteres.h"
 
    /* --------------------------------------------------------------------- */
 
 
     int CarCour;  	
     unsigned int LigneCour, ColonneCour;  
     FILE *File;		
 
    /* --------------------------------------------------------------------- */
 
    void demarrer_car(char *nom_fichier) { 
       if (strlen(nom_fichier) == 0) {
         File = stdin ;
       } else {
         File = fopen(nom_fichier, "r") ;
         if (File == NULL) {
            fprintf(stderr, "Erreur: Impossible d'ouvrir le fichier '%s'\n", nom_fichier);
            perror("fopen a échoué"); 
            exit(EXIT_FAILURE); 
         }
       } ;
       LigneCour = 1 ; ColonneCour = 0 ;
       avancer_car () ;
    } 
 
    /* --------------------------------------------------------------------- */
 
    void avancer_car() {
      CarCour = fgetc(File);
      if (CarCour == EOF) {
          return;
      }

      if (CarCour == '\n') {
          LigneCour++;      
          ColonneCour = 0;    
      } else {
          ColonneCour++;    
      }
  }
 
    /* --------------------------------------------------------------------- */
 
    char caractere_courant() {
       return CarCour;
    }
 
    /* --------------------------------------------------------------------- */
 
    int fin_de_sequence_car()  {
       return CarCour == EOF ;
    } 
 
    /* --------------------------------------------------------------------- */
 
    unsigned int numero_ligne() {
       return LigneCour;
    }
 
    /* --------------------------------------------------------------------- */
 
    unsigned int numero_colonne() {
       return ColonneCour ;
    }
 
    /* --------------------------------------------------------------------- */
 
   void arreter_car() {
      fclose(File) ;
   } 
 
    /* --------------------------------------------------------------------- */
 
 // begin
    // put("Analyseur lexical : Machine_Caracteres. ");
    // put_line("Copyright UJF - UFR IMAG.");
 // end lecture_caracteres;
