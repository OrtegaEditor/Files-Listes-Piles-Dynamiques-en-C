#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    char nom[20];
    char code[20];
    int salaire;
} EMPLOYE;

typedef struct cellule {
    EMPLOYE e;
    struct cellule *suivant;
} *LISTE;

// Vérifie si la liste est vide
int liste_vide(LISTE l) {
    return (l == NULL) ? TRUE : FALSE;
}

// Nombre d’éléments dans la liste
int nombre_l(LISTE l) {
    int i = 0;
    LISTE temp = l;
    while (temp != NULL) {
        i++;
        temp = temp->suivant;
    }
    return i;
}

// Ajout en tête
LISTE ajout_en_tete(LISTE l, EMPLOYE e) {
    LISTE nouv = (LISTE)malloc(sizeof(struct cellule));
    nouv->e = e;
    nouv->suivant = l;
    return nouv;
}

// Ajout en queue
LISTE ajout_en_queue(LISTE l, EMPLOYE e) {
    LISTE nouv = (LISTE)malloc(sizeof(struct cellule));
    nouv->e = e;
    nouv->suivant = NULL;

    if (liste_vide(l)) return nouv;

    LISTE temp = l;
    while (temp->suivant != NULL) temp = temp->suivant;
    temp->suivant = nouv;
    return l;
}

// Supprimer la tête
LISTE sup_tete(LISTE l) {
    if (liste_vide(l)) return NULL;
    LISTE temp = l->suivant;
    free(l);
    return temp;
}

// Supprimer la queue
LISTE sup_queue(LISTE l) {
    if (liste_vide(l)) return NULL;
    if (l->suivant == NULL) { free(l); return NULL; }

    LISTE temp = l;
    while (temp->suivant->suivant != NULL) temp = temp->suivant;
    free(temp->suivant);
    temp->suivant = NULL;
    return l;
}

// Affiche un employé
void affiche_employe(EMPLOYE e) {
    printf("%s %s %d\n", e.code, e.nom, e.salaire);
}

// Affiche la liste complète
void affiche_liste(LISTE l) {
    if (liste_vide(l)) {
        printf("La liste est vide.\n");
        return;
    }
    printf("Code  Nom  Salaire\n");
    LISTE temp = l;
    while (temp != NULL) {
        affiche_employe(temp->e);
        temp = temp->suivant;
    }
}

// Lire un employé
EMPLOYE lire_employe() {
    EMPLOYE e;
    printf("Code : "); scanf("%19s", e.code);
    printf("Nom  : "); scanf("%19s", e.nom);
    printf("Salaire : "); scanf("%d", &e.salaire);
    return e;
}

// Libérer toute la liste
void libere(LISTE l) {
    LISTE temp;
    while (l != NULL) {
        temp = l;
        l = l->suivant;
        free(temp);
    }
}

// Calcul de la masse salariale
int masse_salariale(LISTE l) {
    int somme = 0;
    LISTE temp = l;
    while (temp != NULL) {
        somme += temp->e.salaire;
        temp = temp->suivant;
    }
    return somme;
}

// Recherche d'un employé par code
EMPLOYE* search(LISTE l, char* code) {
    LISTE temp = l;
    while (temp != NULL) {
        if (strcmp(temp->e.code, code) == 0)
            return &temp->e;
        temp = temp->suivant;
    }
    return NULL;
}

int main() {
    LISTE l = NULL;
    int i;

    for (i = 0; i < 3; i++) {
        l = ajout_en_queue(l, lire_employe());
        affiche_liste(l);
    }

    printf("\nNombre d'employés : %d\n", nombre_l(l));
    printf("Masse salariale : %d\n", masse_salariale(l));

    // Exemple de recherche
    EMPLOYE* e = search(l, "C3");
    if (e != NULL) {
        printf("Employé trouvé : ");
        affiche_employe(*e);
    }

    // Supprimer la tête et la queue pour test
    l = sup_tete(l);
    l = sup_queue(l);
    printf("\nListe après suppressions :\n");
    affiche_liste(l);

    libere(l);
    return 0;
}