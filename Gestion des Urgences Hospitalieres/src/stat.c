#include <stdio.h>
#include <string.h>
#include "stat.h"

static int compter_patients(pile patients) {
    int n = 0;
    for (noeud *c = patients; c != NULL; c = c->suiv)
        n++;
    return n;
}

static int compter_docteurs(pile_docteur docteurs) {
    int n = 0;
    for (noeud_docteur *c = docteurs; c != NULL; c = c->suiv)
        n++;
    return n;
}

int afficher_dossier_patient(pile patients,const ListeAdmissions *adm,const Liste_PriseEnCharge *pec,int idPatient) {
    patient *p = rechercher_patient(patients, idPatient);
    int n;

    if (p == NULL) {
        printf("Patient #%d introuvable.\n",idPatient);
        return 0;
    }

    printf("\n **DOSSIER MEDICAL**\n");
    afficher_patient(*p);
    printf("Nombre de passages aux urgences : %d\n",p->nombre_ticket);

    printf("\n *Admissions*\n");
    n = 0;
    for (Admission *a = adm->tete;a != NULL; a=a->suivant) {
        if (a->id_patient == idPatient) {
            AfficherAdmission(a);
            n++;
        }
    }
    if (n == 0)
        printf("Aucune admission.\n");

    printf("\n *Prises en charge*\n");
    n = 0;
    for (PriseEnCharge *c = pec->tete;c != NULL;c = c->suivant) {
        if (c->idPatient == idPatient) {
            afficher_PriseEnCharge(c);
            n++;
        }
    }
    if (n == 0)
        printf("Aucune prise en charge.\n");

    return 1;
}

void afficher_statistiques(pile patients,pile_docteur docteurs,const ListeAdmissions *adm,const Liste_PriseEnCharge *pec) {
    printf("\n **STATISTIQUES** \n");

    printf("Patients enregistres : %d\n", compter_patients(patients));
    printf("Docteurs : %d\n",compter_docteurs(docteurs));
    printf("Admissions : %d\n",adm->NbAdmissions);
    printf("Prises en charge : %d\n",pec->nbprises);

    int parPriorite[NbPriorites + 1] = {0};
    for (Admission *a = adm->tete;a != NULL;a = a->suivant)
        parPriorite[a->priorite]++;

    printf("\nAdmissions par priorite :\n");
    for (int p = 1; p <= NbPriorites; p++)
        printf("P%d (%s) : %d\n", p,libellePriorite(p),parPriorite[p]);

    int parStatut[5] = {0};
    for (Admission *a=adm->tete;a != NULL;a = a->suivant)
        parStatut[a->statut]++;

    printf("\nAdmissions par statut :\n");
    for (int s = En_Attente;s <= Annulee; s++)
        printf("  %s : %d\n",StatutVersTexte((StatutAdmission)s),parStatut[s]);

    double sommeAttente = 0;
    int nbAttente = 0;
    for (PriseEnCharge *c = pec->tete;c != NULL;c = c->suivant) {
        Admission *a =rechercher_Admission(adm,c->idAdmission);
        if (a != NULL) {
            sommeAttente +=difftime(c->debut, a->date_admission)/ 60.0;
            nbAttente++;
        }
    }
    if (nbAttente > 0)
        printf("\nTemps d'attente moyen : %.1f minutes\n", sommeAttente / nbAttente);
    else
        printf("\nTemps d'attente moyen : pas de donnees\n");

    double sommeDuree = 0;
    int nbTerminees = 0;
    for (PriseEnCharge *c = pec->tete;c != NULL;c = c->suivant) {
        if (c->terminee) {
            sommeDuree +=difftime(c->fin, c->debut) / 60.0;
            nbTerminees++;
        }
    }
    if (nbTerminees > 0)
        printf("Duree moyenne de soin : %.1f minutes\n", sommeDuree / nbTerminees);
    else
        printf("Duree moyenne de soin : pas de donnees\n");

    const char *orientations[3] = {"Sortie","Hospitalisation","Transfert"};
    int parOrientation[3] = {0};
    for (PriseEnCharge *c = pec->tete;c != NULL;c = c->suivant) {
        if (!c->terminee)
            continue;
        for (int k = 0;k < 3;k++) {
            if (strcmp(c->orientation,orientations[k]) == 0)
                parOrientation[k]++;
        }
    }
    printf("\nOrientations (prises terminees) :\n");
    for (int k = 0; k < 3; k++) {
        double pct = nbTerminees > 0 ? 100.0 * parOrientation[k] / nbTerminees : 0;
        printf("  %s : %d (%.0f%%)\n",orientations[k],parOrientation[k],pct);
    }

    printf("\nPrises en charge par docteur :\n");
    if (docteurs == NULL)
        printf("  Aucun docteur.\n");
    for (noeud_docteur *d = docteurs;d != NULL;d = d->suiv) {
        int n = 0;
        for (PriseEnCharge *c = pec->tete;c != NULL;c = c->suivant) {
            if (c->idDocteur == d->d.id)
                n++;
        }
        printf("Dr %s %s (%s) : %d\n",d->d.prenom,d->d.nom,d->d.specialite,n);
    }
}

void afficher_dossiers_stats(pile patients,pile_docteur docteurs,ListeAdmissions *adm,Liste_PriseEnCharge *pec) {
    int choix, id;

    do {
        printf("\n **Dossiers et statistiques**\n");
        printf("1.Dossier d'un patient\n");
        printf("2.Liste de tous les patients\n");
        printf("3.Statistiques du service\n");
        printf("0.Retour\n");
        printf("Choix : ");
        if (scanf("%d", &choix) != 1)
            choix = -1;
        while (getchar() != '\n');

        switch (choix) {
            case 1:
                printf("Id du patient : ");
                if (scanf("%d", &id) == 1)
                    afficher_dossier_patient(patients,adm,pec, id);
                else
                    printf("Entree invalide.\n");
                while (getchar() != '\n');
                break;
            case 2:
                afficher_tous_patients(patients);
                break;
            case 3:
                afficher_statistiques(patients,docteurs,adm,pec);
                break;
            case 0:
                printf("Retour au menu precedent.\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}
