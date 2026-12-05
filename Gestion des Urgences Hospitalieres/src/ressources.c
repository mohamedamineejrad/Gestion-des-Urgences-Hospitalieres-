#include <stdio.h>
#include "ressources.h"

EtatSaturation evaluer_saturation(const Liste_PriseEnCharge *pec, const ListeAdmissions *adm) {
    EtatSaturation etat;
    etat.nb_salles_total = NB_SALLES;
    etat.nb_salles_occupees = 0;
    etat.nb_admissions_attente = 0;
    etat.nb_priorites_critiques = 0;

    for (int s = 1; s <= NB_SALLES; s++) {
        if (salle_occupee(pec, s)) {
            etat.nb_salles_occupees++;
        }
    }

    if (adm != NULL) {
        for (const Admission *a = adm->tete; a != NULL; a = a->suivant) {
            if (a->statut == En_Attente) {
                etat.nb_admissions_attente++;
                if (a->priorite <= 2) {
                    etat.nb_priorites_critiques++;
                }
            }
        }
    }

    etat.taux_occupation_pct = (etat.nb_salles_total > 0)
        ? (100.0 * etat.nb_salles_occupees / etat.nb_salles_total)
        : 0.0;

    return etat;
}

void afficher_alerte_saturation(const Liste_PriseEnCharge *pec, const ListeAdmissions *adm) {
    EtatSaturation e = evaluer_saturation(pec, adm);
    int blocs = (int)((e.taux_occupation_pct / 100.0) * 20.0);
    if (blocs < 0) blocs = 0;
    if (blocs > 20) blocs = 20;

    printf("\n+----------------------------------------------------------------------+\n");
    printf("| ETAT DES RESSOURCES & AFFLUENCE                                      |\n");
    printf("+----------------------------------------------------------------------+\n");
    printf("| Salles occupees : %2d / %2d  [", e.nb_salles_occupees, e.nb_salles_total);
    for (int i = 0; i < 20; i++) {
        putchar(i < blocs ? '#' : '.');
    }
    printf("] %5.1f%%  |\n", e.taux_occupation_pct);
    printf("| File d'attente  : %2d patient(s) (dont %2d priorite(s) critique P1/P2) |\n",
           e.nb_admissions_attente, e.nb_priorites_critiques);
    printf("+----------------------------------------------------------------------+\n");

    if (e.taux_occupation_pct >= SEUIL_CRITIQUE_PCT || e.nb_priorites_critiques >= 3) {
        printf("\033[1;31m[ALERTE CRITIQUE] Forte affluence : activation du renfort conseille.\033[0m\n");
    } else if (e.taux_occupation_pct >= SEUIL_SATURATION_PCT) {
        printf("\033[1;33m[VIGILANCE] Occupation elevee (>= %.0f%%).\033[0m\n", SEUIL_SATURATION_PCT);
    } else {
        printf("\033[1;32m[NORMAL] Service operationnel.\033[0m\n");
    }
}

void MenuRessources(const Liste_PriseEnCharge *pec, const ListeAdmissions *adm) {
    int choix;
    do {
        printf("\n**RESSOURCES & AFFLUENCE**\n");
        printf("1. Consulter l'etat des salles et l'alerte saturation\n");
        printf("2. Afficher les salles actuellement occupees\n");
        printf("0. Retour\n");
        printf("Choix : ");
        if (scanf("%d", &choix) != 1) {
            choix = -1;
        }
        while (getchar() != '\n');

        if (choix == 1) {
            afficher_alerte_saturation(pec, adm);
        } else if (choix == 2) {
            printf("\nSalles occupees :\n");
            int aucune = 1;
            for (int s = 1; s <= NB_SALLES; s++) {
                if (salle_occupee(pec, s)) {
                    printf("  - Salle #%d : OCCUPEE\n", s);
                    aucune = 0;
                }
            }
            if (aucune) {
                printf("  Aucune salle occupee actuellement.\n");
            }
        }
    } while (choix != 0);
}
