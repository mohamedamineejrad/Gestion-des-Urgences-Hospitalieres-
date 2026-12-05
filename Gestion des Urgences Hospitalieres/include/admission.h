#ifndef ADMISSION_H
#define ADMISSION_H
#include "patient.h"
#include <time.h>
#define NbPriorites 5

typedef enum {
    En_Attente = 1,
    En_Cours = 2,
    Terminee = 3,
    Annulee = 4
} StatutAdmission;

typedef struct Admission {
    int id;
    int id_patient;
    char nom_patient[20];
    char prenom_patient[20];
    int age_patient;
    time_t date_admission;
    int priorite;
    StatutAdmission statut;
    struct Admission *suivant;
} Admission;

typedef struct {
    Admission *tete;
    Admission *queue;
    int NbAdmissions;
    int IDSuiv;
} ListeAdmissions;

void init_ListeAdmissions(ListeAdmissions *l);
void liberer_Admissions(ListeAdmissions *l);
Admission *creer_Admission(ListeAdmissions *l,pile sommet_patient,int id_patient,time_t date_admission,int priorite);
Admission *rechercher_Admission(const ListeAdmissions *l,int id);
int changerStatut(ListeAdmissions *l,int id,StatutAdmission nouveau);
int supprimer_Admission(ListeAdmissions *l,int id);
const char *StatutVersTexte(StatutAdmission s);
const char *libellePriorite(int priorite);
void EcrireAdmission(FILE *f,const Admission *a);
void AfficherAdmission(const Admission *a);
int ListerAdmissionsDuJour(const ListeAdmissions *l);
int ListerAdmissionsParStatut(const ListeAdmissions *l,StatutAdmission s);
int SauvegarderAdmissions(const ListeAdmissions *l,const char *chemin);
int ChargerAdmissions(ListeAdmissions *l,const char *chemin);
void MenuAdmissions(ListeAdmissions *l,pile sommet_patient);
#endif
