#ifndef STAT_H
#define STAT_H

#include "patient.h"
#include "docteur.h"
#include "admission.h"
#include "PriseEnCharge.h"

int afficher_dossier_patient(pile patients,const ListeAdmissions *adm,const Liste_PriseEnCharge *pec,int idPatient);
void afficher_statistiques(pile patients,pile_docteur docteurs,const ListeAdmissions *adm,const Liste_PriseEnCharge *pec);
void afficher_dossiers_stats(pile patients,pile_docteur docteurs,ListeAdmissions *adm,Liste_PriseEnCharge *pec);

#endif
