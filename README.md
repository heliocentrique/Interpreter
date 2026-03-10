# Projet INF404 en trinome - L2 Informatique UGA : Interpreteur de Code
# INF404 Project in collaboration with two teammates - L2 Computer Science at UGA: Custom Code Interpreter


Ce projet est un interpréteur complet développé de A à Z en langage C. Il permet de lire, d'analyser (Lexer/Parser) et d'exécuter des programmes écrits dans un langage algorithmique francophone en construisant un Arbre Syntaxique Abstrait en mémoire.
#
A custom interpreter written in C that parses and executes algorithmic pseudo-code.
#
L'interpréteur supporte les concepts fondamentaux de la programmation algorithmique :
* **Variables et Types :** Assignation dynamique de nombres entiers et décimaux.
* **Arithmétique :** Addition `+`, soustraction `-`, multiplication `*`, division `/` avec gestion des priorités et parenthèses.
* **Opérateurs Logiques et Comparaisons :** `==`, `!=`, `<`, `>`, `<=`, `>=`, `ET`, `OU`, `NON`.
* **Structures Conditionnelles :** Blocs `SI ... ALORS ... SINON ... FSI`.
* **Boucles :** Blocs `TANTQUE ... FAIRE ... FINTQ`.
* **Entrées/Sorties :** Fonctions `LIRE()`, `ECRIRE()` et `AFFICHER('Texte')`.
* **Commentaires :** Support des commentaires sur une ligne avec le symbole `~`.