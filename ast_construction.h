
#ifndef __AST_CONSTRUCTION__
#define __AST_CONSTRUCTION__

#include "type_ast.h"

Ast creer_operation(TypeOperateur opr , Ast opde_gauche , Ast opde_droit) ;
Ast creer_valeur(float val) ;
Ast creer_sepinst(Ast Ag, Ast Ad);
Ast creer_idf(char *nom_idf);
Ast creer_affection(Ast Ag, Ast Ad);
Ast creer_lire(Ast Ag);
Ast creer_ecrire(Ast Ag);
Ast creer_tantque(Ast condition, Ast seq_inst);
Ast creer_non(Ast operande);
Ast creer_chaine(char *texte);
Ast creer_afficher_inst(Ast argument);

#endif
