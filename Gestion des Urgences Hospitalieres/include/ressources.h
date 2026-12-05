#ifndef RESSOURCES_H
#define RESSOURCES_H

#include "admission.h"
#include "PriseEnCharge.h"

#define SEUIL_SATURATION_PCT 80.0
#define SEUIL_CRITIQUE_PCT   90.0

typedef struct {
    int nb_salles_total;
    int nb_salles_occupees;
    int nb_admissions_attente;
    int nb_priorites_critiques;
    double taux_occupation_pct;
} EtatSaturation;

EtatSaturation evaluer_saturation(const Liste_PriseEnCharge *pec, const ListeAdmissions *adm);
void afficher_alerte_saturation(const Liste_PriseEnCharge *pec, const ListeAdmissions *adm);
void MenuRessources(const Liste_PriseEnCharge *pec, const ListeAdmissions *adm);

#endif
