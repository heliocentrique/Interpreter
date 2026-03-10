#ifndef TABLE_SYMBOLE_H
#define TABLE_SYMBOLE_H

#define MAX_SYMBOLS 100
#define MAX_ID_LENGTH 50

typedef struct {
    char id[MAX_ID_LENGTH];
    float valeur;
} symbole_t;

typedef struct {
    symbole_t tab[MAX_SYMBOLS];
    int nbSymboles;
} table_symbole_t;

// Initialise la table à vide
void init_table();

// Insert ou met à jour un symbole dans la table
void inserer_symbole(const char *id, float valeur);

// Recherche la valeur d'un symbole. Retourne 1 si trouvé, avec la valeur dans *valeur, sinon 0.
int rechercher_symbole( const char *id, float *valeur);

// Affiche le contenu de la table
void afficher_table();

#endif // TABLE_SYMBOLE_H