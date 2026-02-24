#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    char libelle[20];
    int code;
} ASSIETTE;

typedef struct cellule {
    ASSIETTE a;
    struct cellule *suivant;
} *PILE;

// Vérifie si la pile est vide
int pile_vide(PILE p) {
    return (p == NULL) ? TRUE : FALSE;
}

// Retourne le sommet de la pile
ASSIETTE* sommet(PILE p) {
    if (pile_vide(p)) return NULL;
    return &p->a;
}

// Empiler
PILE empiler(PILE p, ASSIETTE a) {
    PILE nouv = (PILE)malloc(sizeof(struct cellule));
    nouv->a = a;
    nouv->suivant = p;
    return nouv;
}

// Dépiler
PILE depiler(PILE p) {
    if (pile_vide(p)) return NULL;
    PILE temp = p->suivant;
    free(p);
    return temp;
}

// Lire une assiette
ASSIETTE lire_assiette() {
    ASSIETTE as;
    printf("Entrez le libelle : "); scanf("%19s", as.libelle);
    printf("Entrez le code    : "); scanf("%d", &as.code);
    return as;
}

// Afficher une assiette
void affiche_assiette(ASSIETTE a) {
    printf("Libelle: %s\tCode: %d\n", a.libelle, a.code);
}

// Afficher toute la pile
void affiche_pile(PILE p) {
    if (pile_vide(p)) {
        printf("La pile est vide.\n");
        return;
    }
    PILE temp = p;
    while (temp != NULL) {
        affiche_assiette(temp->a);
        temp = temp->suivant;
    }
}

int main() {
    PILE pil = NULL;
    int i;
    for (i = 0; i < 3; i++) {
        ASSIETTE a = lire_assiette();
        pil = empiler(pil, a);
        printf("\nPile après empilement :\n");
        affiche_pile(pil);
    }

    printf("\nSommet de la pile :\n");
    ASSIETTE *top = sommet(pil);
    if (top != NULL) affiche_assiette(*top);

    pil = depiler(pil);
    printf("\nPile après dépilement :\n");
    affiche_pile(pil);

    // Libération mémoire
    while (!pile_vide(pil)) pil = depiler(pil);

    return 0;
}