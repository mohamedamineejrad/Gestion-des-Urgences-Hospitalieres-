#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "consultation.h"

typedef struct noeud_arbre {
    char texte[100];
    int  est_feuille;
    char orientation[20];
    struct noeud_arbre *oui;
    struct noeud_arbre *non;
} noeud_arbre;

static noeud_arbre *creer_question(const char *question,noeud_arbre *oui,noeud_arbre *non) {
    noeud_arbre *n =(noeud_arbre *)malloc(sizeof(noeud_arbre));
    if (n == NULL) return NULL;
    snprintf(n->texte,sizeof(n->texte),"%s", question);
    n->est_feuille = 0;
    n->orientation[0]='\0';
    n->oui=oui;
    n->non=non;
    return n;
}

static noeud_arbre *creer_feuille(const char *diagnostic, const char *orientation) {
    noeud_arbre *n =(noeud_arbre *)malloc(sizeof(noeud_arbre));
    if (n == NULL) return NULL;
    snprintf(n->texte, sizeof(n->texte),"%s",diagnostic);
    n->est_feuille = 1;
    snprintf(n->orientation,sizeof(n->orientation),"%s",orientation);
    n->oui = NULL;
    n->non = NULL;
    return n;
}

static noeud_arbre *construire_arbre_examen(void) {
    return creer_question("Douleur thoracique ?",
        creer_question("Irradiation bras/machoire ou essoufflement ?",
            creer_feuille("Suspicion de syndrome coronarien", "Hospitalisation"),
            creer_feuille("Douleur thoracique non cardiaque probable", "Sortie")),
        creer_question("Fievre superieure a 38.5 ?",
            creer_question("Raideur de nuque ou confusion ?",
                creer_feuille("Suspicion de meningite", "Hospitalisation"),
                creer_feuille("Infection probable", "Sortie")),
            creer_question("Traumatisme ?",
                creer_question("Deformation visible ou membre immobile ?",
                    creer_feuille("Fracture probable", "Transfert"),
                    creer_feuille("Entorse ou contusion", "Sortie")),
                creer_feuille("Aucun signe de gravite", "Sortie"))));
}

static void liberer_arbre(noeud_arbre *n) {
    if (n == NULL) return;
    liberer_arbre(n->oui);
    liberer_arbre(n->non);
    free(n);
}

static int lire_oui_non(const char *question) {
    int rep;
    while (1) {
        printf("%s (1 = oui, 0 = non) : ", question);
        if (scanf("%d", &rep) == 1 && (rep == 0 || rep == 1)) {
            while (getchar() != '\n');
            return rep;
        }
        printf("Reponse invalide.\n");
        while (getchar() != '\n');
    }
}

int examiner_patient(const patient *p,char *diagnostic,size_t taille_diag,char *orientation,size_t taille_orient) {
    noeud_arbre *racine = construire_arbre_examen();
    noeud_arbre *courant = racine;

    if (p == NULL || racine == NULL) {
        liberer_arbre(racine);
        return 0;
    }

    printf("\n **Examen de %s %s (%d ans)**\n", p->prenom, p->nom, p->age);
    if (strcmp(p->alergies, "aucune") != 0 && p->alergies[0] != '\0')
        printf("Attention, allergies : %s\n", p->alergies);

    while (!courant->est_feuille) {
        if (lire_oui_non(courant->texte))
            courant = courant->oui;
        else
            courant = courant->non;
    }

    snprintf(diagnostic, taille_diag, "%s", courant->texte);
    snprintf(orientation, taille_orient, "%s", courant->orientation);

    if ((p->age < 2 || p->age >= 75) && strcmp(orientation, "Sortie") == 0) {
        snprintf(orientation, taille_orient, "%s", "Hospitalisation");
        printf("Patient fragile (age) : orientation changee en Hospitalisation.\n");
    }

    printf("Diagnostic : %s | Orientation : %s\n", diagnostic, orientation);

    liberer_arbre(racine);
    return 1;
}
