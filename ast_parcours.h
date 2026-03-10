#ifndef __AST_PARCOURS__
#define __AST_PARCOURS__

#include "type_ast.h"
#include "table_symbole.h"


void aff_operateur(TypeOperateur op);

void afficher_t(Ast expr) ;
// affiche l'arbre abstrait de l'expression arithmetique expr
// le nom de la fonction a ete change de afficher a afficher_t

float evaluation(Ast expr) ;
// calcule la valeur de l'expression arithmetique expr
// FONCTION A COMPLETER !

void interpreter_aff(Ast noeud_aff);
void interpreter(Ast A);
void interpreter_lire(Ast noeud_lire);
void interpreter_ecrire(Ast noeud_ecrire);
void interpreter_si(Ast A);
void interpreter_tantque(Ast A);
int evaluation_booleenne(Ast condition);
void liberer_ast(Ast A);
void interpreter_afficher(Ast A);
#endif

