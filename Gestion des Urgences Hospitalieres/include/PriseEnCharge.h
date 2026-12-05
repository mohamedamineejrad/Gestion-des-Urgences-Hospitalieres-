#ifndef PRISE_EN_CHARGE_H
#define PRISE_EN_CHARGE_H
#include <time.h>
#include "admission.h"
#include "queue.h"
#include "docteur.h"

#define NB_SALLES 20

#define PRISES_EN_COURS  0
#define PRISES_TERMINEES 1
#define PRISES_TOUTES    2

typedef struct PriseEnCharge {
    int id;
    int idAdmission;
    int idPatient;
    int idDocteur;
    char nomMedecin[40];
    int salle;
    time_t debut;
    time_t fin;
    char diagnostic[120];
    char orientation[40];
    int terminee;
    struct PriseEnCharge *suivant;
} PriseEnCharge;

typedef struct {
    PriseEnCharge *tete;
    PriseEnCharge *queue;
    int nbprises;
    int idsuiv;
} Liste_PriseEnCharge;

void init_Liste_PriseEnCharge(Liste_PriseEnCharge *l);
void liberer_Liste_PriseEnCharge(Liste_PriseEnCharge *l);
PriseEnCharge *creer_PriseEnCharge(Liste_PriseEnCharge *l, int idAdmission, int idPatient, int salle, const char *nomMedecin, time_t debut);
int terminer_PriseEnCharge(Liste_PriseEnCharge *l, int id, time_t fin, const char *diagnostic, const char *orientation);
PriseEnCharge *rechercher_PriseEnCharge(const Liste_PriseEnCharge *l, int id);
int salle_occupee(const Liste_PriseEnCharge *l, int salle);
void afficher_PriseEnCharge(const PriseEnCharge *p);
int lister_PriseEnCharge(const Liste_PriseEnCharge *l, int mode);
int lister_PriseEnCharge_ParMedecin(const Liste_PriseEnCharge *l, const char *nomMedecin);
int sauvegarder_PriseEnCharge(const Liste_PriseEnCharge *l, const char *nomFichier);
int charger_PriseEnCharge(Liste_PriseEnCharge *l, const char *nomFichier);
void afficher_Liste_PriseEnCharge(const Liste_PriseEnCharge *l);

PriseEnCharge *appeler_prochain_patient(Liste_PriseEnCharge *lp,ListeAdmissions *la,file_Admission *file,pile patients,pile_docteur docteurs,int idDocteur,int salle);
int terminer_soins(Liste_PriseEnCharge *lp,ListeAdmissions *la,pile patients,pile_docteur docteurs,int idPrise,const char *diagnostic,const char *orientation);

void synchroniser_docteurs(const Liste_PriseEnCharge *l, pile_docteur docteurs);
void MenuPriseEnCharge(Liste_PriseEnCharge *lp,ListeAdmissions *la,file_Admission *file,pile patients,pile_docteur docteurs);

#endif
