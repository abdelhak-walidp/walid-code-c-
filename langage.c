
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define MAX 100
#define LONGUEUR 128
#define FICHIER "taches.txt"
 
typedef struct {
    int faite;
    char texte[LONGUEUR];
} Tache;
 
static Tache taches[MAX];
static int nb = 0;
 
/* Lit une ligne au clavier et ignore le surplus. Retourne 0 en fin d'entrée. */
static int lire_ligne(char *buf, int taille) {
    if (!fgets(buf, taille, stdin)) return 0;
    char *fin = strchr(buf, '\n');
    if (fin) {
        *fin = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    return 1;
}
 
static void charger(void) {
    FILE *f = fopen(FICHIER, "r");
    if (!f) return; /* premier lancement */
    while (nb < MAX &&
           fscanf(f, "%d;%127[^\n]", &taches[nb].faite, taches[nb].texte) == 2)
        nb++;
    fclose(f);
}
 
static void sauvegarder(void) {
    FILE *f = fopen(FICHIER, "w");
    if (!f) {
        perror("Sauvegarde impossible");
        return;
    }
    for (int i = 0; i < nb; i++)
        fprintf(f, "%d;%s\n", taches[i].faite, taches[i].texte);
    fclose(f);
}
 
static void afficher(void) {
    if (nb == 0) {
        printf("Aucune tache.\n");
        return;
    }
    for (int i = 0; i < nb; i++)
        printf("%d. [%c] %s\n", i + 1, taches[i].faite ? 'x' : ' ', taches[i].texte);
}
 
static void ajouter(void) {
    if (nb >= MAX) {
        printf("Liste pleine.\n");
        return;
    }
    printf("Nouvelle tache : ");
    if (!lire_ligne(taches[nb].texte, LONGUEUR) || taches[nb].texte[0] == '\0')
        return;
    taches[nb].faite = 0;
    nb++;
    sauvegarder();
}
 
/* Demande un numéro de tâche. Retourne l'indice, ou -1 s'il est invalide. */
static int choisir(void) {
    char buf[16];
    afficher();
    if (nb == 0) return -1;
    printf("Numero : ");
    if (!lire_ligne(buf, sizeof buf)) return -1;
    int n = atoi(buf);
    if (n < 1 || n > nb) {
        printf("Numero invalide.\n");
        return -1;
    }
    return n - 1;
}
 
static void terminer(void) {
    int i = choisir();
    if (i < 0) return;
    taches[i].faite = 1;
    sauvegarder();
}
 
static void supprimer(void) {
    int i = choisir();
    if (i < 0) return;
    for (; i < nb - 1; i++)
        taches[i] = taches[i + 1];
    nb--;
    sauvegarder();
}
 
int main(void) {
    char choix[16];
    charger();
 
    for (;;) {
        printf("\n=== MES TACHES ===\n");
        printf("1. Afficher\n2. Ajouter\n3. Terminer\n4. Supprimer\n0. Quitter\n");
        printf("Choix : ");
        if (!lire_ligne(choix, sizeof choix)) break;
 
        switch (choix[0]) {
            case '1': afficher(); break;
            case '2': ajouter(); break;
            case '3': terminer(); break;
            case '4': supprimer(); break;
            case '0': return 0;
            default:  printf("Choix invalide.\n");
        }
    }
    return 0;
