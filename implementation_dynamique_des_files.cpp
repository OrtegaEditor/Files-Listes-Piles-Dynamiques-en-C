#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

typedef struct tache {
    int code;
    char libelle[30];
} TACHE;

typedef struct cellule {
    TACHE t;
    struct cellule *suivant;
} *FIL; // pointeur sur la première cellule

// Vérifie si la file est vide
int file_vide(FIL f) {
    return (f == NULL) ? TRUE : FALSE;
}

// Nombre d’éléments dans la file
int nombre_element(FIL f) {
    int nombre = 0;
    while (f != NULL) {
        nombre++;
        f = f->suivant;
    }
    return nombre;
}

// Retourne un pointeur vers la première tâche
TACHE* premier(FIL f) {
    if (file_vide(f)) return NULL;
    return &f->t;
}

// Enfile une tâche
FIL enfiler(FIL f, TACHE t) {
    FIL nouv = (FIL)malloc(sizeof(struct cellule));
    nouv->t = t;
    nouv->suivant = NULL;

    if (file_vide(f)) return nouv;

    FIL temp = f;
    while (temp->suivant != NULL) temp = temp->suivant;
    temp->suivant = nouv;
    return f;
}

// Défile une tâche
FIL defiler(FIL f) {
    if (file_vide(f)) return f;

    FIL temp = f->suivant;
    free(f);
    return temp;
}

// Lire une tâche depuis l’utilisateur
TACHE lire_tache() {
    TACHE t;
    printf("\nEntrez les informations sur la tache :\n");
    printf("Libelle : ");
    scanf("%29s", t.libelle); // limiter à 29 caractères
    printf("Code : ");
    scanf("%d", &t.code);
    return t;
}

// Affiche une tâche
void affiche_tache(TACHE t) {
    printf("Libelle: %s\tCode: %d\n", t.libelle, t.code);
}

// Affiche toutes les tâches de la file
void affiche_file(FIL f) {
    if (file_vide(f)) {
        printf("La file est vide.\n");
        return;
    }
    FIL temp = f;
    while (temp != NULL) {
        affiche_tache(temp->t);
        temp = temp->suivant;
    }
}

int main() {
    FIL f = NULL;
    int i;

    // Ajouter 3 tâches
    for (i = 0; i < 3; i++) {
        f = enfiler(f, lire_tache());
        printf("\nEtat actuel de la file :\n");
        affiche_file(f);
    }

    // Affiche la première tâche
    printf("\nLa première tâche est :\n");
    TACHE* t = premier(f);
    if (t != NULL) affiche_tache(*t);

    // Défiler la première tâche
    f = defiler(f);

    // Affiche le nombre de tâches restantes et la file
    printf("\nNombre de tâches restantes : %d\n", nombre_element(f));
    affiche_file(f);

    return 0;
}