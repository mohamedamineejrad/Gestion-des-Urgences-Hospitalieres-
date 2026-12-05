#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "PriseEnCharge.h"
#include "triage.h"

static void formater_date(time_t t, char *buf, size_t taille) {
    struct tm *info = (t != 0) ? localtime(&t) : NULL;
    if (info != NULL)
        strftime(buf, taille, "%d/%m/%Y %H:%M", info);
    else
        snprintf(buf, taille, "-");
}

static int contient_ignore_case(const char *texte, const char *motif) {
    size_t i, n = strlen(motif);
    for (; *texte != '\0'; texte++) {
        for (i = 0; i < n && texte[i] != '\0' && tolower((unsigned char)texte[i]) == tolower((unsigned char)motif[i]); i++);
        if (i == n)
            return 1;
    }
    return 0;
}

static void lire_texte(const char *message, char *buf, size_t taille) {
    printf("%s", message);
    if (fgets(buf, (int)taille, stdin) != NULL)
        buf[strcspn(buf, "\r\n")] = '\0';
    else
        buf[0] = '\0';
}

static int lire_entier(const char *message) {
    int val, r, c;
    printf("%s", message);
    r = scanf("%d", &val);
    if (r == EOF)
        return 0;
    if (r != 1)
        val = -1;
    while ((c = getchar()) != '\n' && c != EOF);
    return val;
}

static docteur *chercher_docteur(pile_docteur p, int id) {
    noeud_docteur *n;
    for (n = p; n != NULL; n = n->suiv)
        if (n->d.id == id)
            return &n->d;
    return NULL;
}

static void ajouter_patient_docteur(docteur *d,int idPatient) {
    noeud_file_patient *n;
    for (n = d->file_patient.tete; n != NULL; n = n->suiv)
        if (n->id_patient == idPatient)
            return;
    n = (noeud_file_patient *)malloc(sizeof(noeud_file_patient));
    if (n == NULL)
        return;
    n->id_patient = idPatient;
    n->suiv = NULL;
    if (d->file_patient.queue != NULL)
        d->file_patient.queue->suiv = n;
    else
        d->file_patient.tete = n;
    d->file_patient.queue = n;
}

static void retirer_patient_docteur(docteur *d, int idPatient) {
    noeud_file_patient *prec = NULL;
    noeud_file_patient *cour = d->file_patient.tete;
    while (cour != NULL && cour->id_patient != idPatient) {
        prec = cour;
        cour = cour->suiv;
    }
    if (cour == NULL)
        return;
    if (prec == NULL)
        d->file_patient.tete = cour->suiv;
    else
        prec->suiv = cour->suiv;
    if (cour == d->file_patient.queue)
        d->file_patient.queue = prec;
    free(cour);
}

static void changer_status_patient(pile patients, int idPatient, const char *status) {
    patient *p = rechercher_patient(patients, idPatient);
    if (p != NULL)
        modifier_char_patient(p, "status", status);
}

void init_Liste_PriseEnCharge(Liste_PriseEnCharge *l) {
    l->tete =NULL;
    l->queue =NULL;
    l->nbprises =0;
    l->idsuiv =1;
}

void liberer_Liste_PriseEnCharge(Liste_PriseEnCharge *l) {
    PriseEnCharge *c = l->tete;
    while (c != NULL) {
        PriseEnCharge *suivant=c->suivant;
        free(c);
        c=suivant;
    }
    l->tete=NULL;
    l->queue=NULL;
    l->nbprises = 0;
}

static void ajouterEnQueue(Liste_PriseEnCharge *l,PriseEnCharge *p) {
    p->suivant=NULL;
    if (l->queue!=NULL)
        l->queue->suivant=p;
    else
        l->tete=p;
    l->queue=p;
    l->nbprises++;
}

PriseEnCharge *creer_PriseEnCharge(Liste_PriseEnCharge *l,int idAdmission,int idPatient,int salle,const char *nomMedecin,time_t debut) {
    PriseEnCharge *p = (PriseEnCharge *)malloc(sizeof(PriseEnCharge));
    if (p == NULL) {
        return NULL;
    }
    p->id = l->idsuiv++;
    p->idAdmission=idAdmission;
    p->idPatient=idPatient;
    p->idDocteur=0;
    strncpy(p->nomMedecin,nomMedecin,sizeof(p->nomMedecin) - 1);
    p->nomMedecin[sizeof(p->nomMedecin) - 1] = '\0';
    p->salle=salle;
    p->debut=debut;
    p->fin=0;
    p->diagnostic[0] = '\0';
    p->orientation[0] = '\0';
    p->terminee = 0;
    ajouterEnQueue(l, p);
    return p;
}

PriseEnCharge *rechercher_PriseEnCharge(const Liste_PriseEnCharge *l,int id) {
    PriseEnCharge *p;
    for (p = l->tete; p != NULL;p=p->suivant)
        if (p->id == id)
            return p;
    return NULL;
}

int terminer_PriseEnCharge(Liste_PriseEnCharge *l,int id,time_t fin,const char *diagnostic,const char *orientation) {
    PriseEnCharge *p = rechercher_PriseEnCharge(l, id);
    if (p == NULL) {
        return 0;
    }
    if (p->terminee) {
        return -1;
    }
    p->fin=fin;
    strncpy(p->diagnostic, diagnostic, sizeof(p->diagnostic)-1);
    p->diagnostic[sizeof(p->diagnostic)-1] = '\0';
    strncpy(p->orientation, orientation, sizeof(p->orientation)-1);
    p->orientation[sizeof(p->orientation)-1] = '\0';
    p->terminee=1;
    return 1;
}

int salle_occupee(const Liste_PriseEnCharge *l,int salle) {
    PriseEnCharge *p;
    for (p = l->tete;p !=NULL;p = p->suivant)
        if (!p->terminee && p->salle == salle)
            return 1;
    return 0;
}

void afficher_PriseEnCharge(const PriseEnCharge *p) {
    char debut[20], fin[20];
    formater_date(p->debut, debut, sizeof debut);
    printf("Prise #%d | Adm #%d | Patient #%d | Dr %s | Salle %d | Debut %s",
           p->id, p->idAdmission,p->idPatient, p->nomMedecin,p->salle,debut);
    if (p->terminee) {
        formater_date(p->fin, fin, sizeof fin);
        printf(" | Fin %s | Diagnostic : %s | %s\n", fin, p->diagnostic, p->orientation);
    } else {
        printf(" | En cours...\n");
    }
}

int lister_PriseEnCharge(const Liste_PriseEnCharge *l,int mode) {
    PriseEnCharge *p;
    int n = 0;
    for (p = l->tete; p != NULL; p = p->suivant) {
        if (mode == PRISES_TOUTES || p->terminee == mode) {
            afficher_PriseEnCharge(p);
            n++;
        }
    }
    if (n == 0) {
        if (mode == PRISES_TOUTES)
            printf("Aucune prise en charge.\n");
        else
            printf(mode == PRISES_EN_COURS ? "Aucune prise en charge en cours.\n" : "Aucune prise en charge terminee.\n");
    }
    return n;
}

int lister_PriseEnCharge_ParMedecin(const Liste_PriseEnCharge *l,const char *nomMedecin) {
    PriseEnCharge *p;
    int n = 0;

    for (p = l->tete; p != NULL;p =p->suivant) {
        if (contient_ignore_case(p->nomMedecin, nomMedecin)) {
            afficher_PriseEnCharge(p);
            n++;
        }
    }
    if (n == 0)
        printf("Aucune prise en charge pour ce medecin.\n");
    return n;
}

int sauvegarder_PriseEnCharge(const Liste_PriseEnCharge *l,const char *nomFichier) {
    FILE *f = fopen(nomFichier,"wb");
    PriseEnCharge *p;

    if (f == NULL)
        return 0;
    fwrite(&l->idsuiv, sizeof(int),1,f);
    for (p =l->tete;p != NULL;p = p->suivant) {
        PriseEnCharge copie = *p;
        copie.suivant = NULL;
        fwrite(&copie,sizeof(PriseEnCharge),1,f);
    }
    fclose(f);
    return 1;
}

int charger_PriseEnCharge(Liste_PriseEnCharge *l,const char *nomFichier) {
    FILE *f = fopen(nomFichier,"rb");
    PriseEnCharge tmp;
    int suiv;

    if (f == NULL)
        return 0;
    liberer_Liste_PriseEnCharge(l);
    if (fread(&suiv, sizeof(int),1,f) != 1) {
        fclose(f);
        return 0;
    }
    while (fread(&tmp, sizeof(PriseEnCharge), 1,f) == 1) {
        PriseEnCharge *p =(PriseEnCharge *)malloc(sizeof(PriseEnCharge));
        if (p == NULL)
            break;
        *p = tmp;
        ajouterEnQueue(l, p);
    }
    l->idsuiv=suiv;
    fclose(f);
    return 1;
}

PriseEnCharge *appeler_prochain_patient(Liste_PriseEnCharge *lp, ListeAdmissions *la,file_Admission *file,pile patients,pile_docteur docteurs,int idDocteur,int salle) {
    docteur *doc;
    Admission adm;
    Admission *reel = NULL;
    PriseEnCharge *prise;
    char nomComplet[40];

    if (salle < 1 || salle > NB_SALLES) {
        printf("Salle invalide (de 1 a %d).\n", NB_SALLES);
        return NULL;
    }
    if (salle_occupee(lp, salle)) {
        printf("La salle %d est deja occupee.\n", salle);
        return NULL;
    }
    doc = chercher_docteur(docteurs, idDocteur);
    if (doc == NULL) {
        printf("Docteur #%d introuvable.\n", idDocteur);
        return NULL;
    }

    trier_file_par_priorite(file);
    while (reel == NULL) {
        if (file->tete == NULL) {
            printf("Aucun patient en attente.\n");
            return NULL;
        }
        defiler_Admission(file, &adm);
        reel = rechercher_Admission(la, adm.id);
        if (reel == NULL || reel->statut != En_Attente) {
            printf("Admission #%d ignoree (annulee ou deja prise en charge).\n", adm.id);
            reel = NULL;
        }
    }

    snprintf(nomComplet, sizeof nomComplet, "%s %s", doc->prenom, doc->nom);
    prise = creer_PriseEnCharge(lp, adm.id, adm.id_patient, salle, nomComplet, time(NULL));
    if (prise == NULL) {
        enfiler_Admission(file, adm);
        printf("Erreur memoire : prise en charge impossible.\n");
        return NULL;
    }
    prise->idDocteur = doc->id;

    changerStatut(la, adm.id, En_Cours);
    changer_status_patient(patients,adm.id_patient,"En cours");
    ajouter_patient_docteur(doc,adm.id_patient);

    printf("Prise en charge #%d : %s %s (patient #%d, priorite %d) avec Dr %s en salle %d.\n",prise->id,adm.prenom_patient,adm.nom_patient,adm.id_patient,adm.priorite,nomComplet, salle);
    return prise;
}

int terminer_soins(Liste_PriseEnCharge *lp,ListeAdmissions *la,pile patients,pile_docteur docteurs,int idPrise,const char *diagnostic,const char *orientation) {
    PriseEnCharge *p = rechercher_PriseEnCharge(lp, idPrise);
    docteur *doc;
    int res;

    if (p == NULL)
        return 0;
    res = terminer_PriseEnCharge(lp, idPrise, time(NULL), diagnostic, orientation);
    if (res != 1)
        return res;

    changerStatut(la, p->idAdmission,Terminee);
    changer_status_patient(patients,p->idPatient,"Termine");
    doc = chercher_docteur(docteurs,p->idDocteur);
    if (doc != NULL)
        retirer_patient_docteur(doc, p->idPatient);
    return 1;
}

void synchroniser_docteurs(const Liste_PriseEnCharge *l,pile_docteur docteurs) {
    PriseEnCharge *p;
    docteur *doc;
    for (p = l->tete; p != NULL; p = p->suivant) {
        if (!p->terminee) {
            doc = chercher_docteur(docteurs,p->idDocteur);
            if (doc != NULL)
                ajouter_patient_docteur(doc,p->idPatient);
        }
    }
}

void afficher_Liste_PriseEnCharge(const Liste_PriseEnCharge *l) {
    int choix;
    char medecin[50];

    do {
        printf("\n **Prises en charge (%d au total)**\n", l->nbprises);
        printf("1. Toutes les prises en charge\n");
        printf("2. Les prises en charge en cours\n");
        printf("3. Les prises en charge terminees\n");
        printf("4. Les prises en charge par medecin\n");
        printf("0. Retour\n");
        choix = lire_entier("Choix : ");
        switch (choix) {
            case 1:
                lister_PriseEnCharge(l, PRISES_TOUTES);
                break;
            case 2:
                lister_PriseEnCharge(l, PRISES_EN_COURS);
                break;
            case 3:
                lister_PriseEnCharge(l, PRISES_TERMINEES);
                break;
            case 4:
                lire_texte("Nom du medecin : ", medecin, sizeof medecin);
                lister_PriseEnCharge_ParMedecin(l,medecin);
                break;
            case 0:
                printf("Retour au menu precedent.\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

void MenuPriseEnCharge(Liste_PriseEnCharge *lp, ListeAdmissions *la, file_Admission *file, pile patients, pile_docteur docteurs) {
    int choix, idDocteur, salle, idPrise;
    PriseEnCharge *p;
    char diagnostic[120], orientation[40];

    do {
        printf("\n **PRISE EN CHARGE**\n");
        printf("1. Appeler le prochain patient\n");
        printf("2. Terminer les soins d'un patient\n");
        printf("3. Consulter les prises en charge\n");
        printf("0. Retour\n");
        choix = lire_entier("Choix : ");
        switch (choix) {
            case 1:
                idDocteur = lire_entier("Id du docteur : ");
                salle = lire_entier("Numero de salle : ");
                appeler_prochain_patient(lp, la, file, patients, docteurs, idDocteur, salle);
                break;
            case 2:
                idPrise = lire_entier("Numero de la prise en charge : ");
                p = rechercher_PriseEnCharge(lp, idPrise);
                if (p == NULL)
                    printf("Prise en charge introuvable.\n");
                else if (p->terminee)
                    printf("Prise en charge deja terminee.\n");
                else if (examiner_patient(rechercher_patient(patients, p->idPatient), diagnostic, sizeof diagnostic, orientation, sizeof orientation)) {
                    terminer_soins(lp, la, patients, docteurs, idPrise, diagnostic, orientation);
                    printf("Prise en charge #%d terminee.\n", idPrise);
                } else
                    printf("Examen impossible : patient introuvable.\n");
                break;
            case 3:
                afficher_Liste_PriseEnCharge(lp);
                break;
            case 0:
                printf("Retour au menu precedent.\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}
