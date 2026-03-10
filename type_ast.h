
#ifndef __TYPE_AST__
#define __TYPE_AST__ 

typedef enum {OPERATION, VALEUR, N_AFF, N_IDF, N_LIRE, N_ECRIRE, N_SEQ, N_SEPINST, N_COND, N_TANTQUE, N_SI, N_ALORS, N_SINON, N_FSI, N_OPCOMP} TypeAst ;
typedef enum {N_PLUS, N_MUL, N_MOINS, N_DIV, N_INF, N_SUP, N_SUP_EG, N_INF_EG, N_EG, N_DIFF, N_ET, N_OU, N_NON, N_CHAINE, N_AFFICHER,} TypeOperateur ;

typedef struct noeud { 
	TypeAst nature ;
	TypeOperateur operateur ;
	struct noeud *condition; 
    struct noeud *centre; 
	struct noeud *gauche, *droite ;
    float valeur ;
	char *chaine ;
	char *valeurChaine;
} NoeudAst ;

typedef NoeudAst *Ast ;

#endif  
