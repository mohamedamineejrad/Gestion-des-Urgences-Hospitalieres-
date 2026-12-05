#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "admission.h"

void init_ListeAdmissions(ListeAdmissions *l) {
    l->tete = NULL;
    l->queue = NULL;
    l->NbAdmissions = 0;
    l->IDSuiv = 1;
}

void liberer_Admissions(ListeAdmissions *l) {
    Admission *courant = l->tete;
    while (courant !=NULL) {
        Admission *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    l->tete =NULL;
    l->queue =NULL;
    l->NbAdmissions =0;
}

static void formaterDate(time_t t,char *buf,size_t taille) {
    struct tm *tm_info =localtime(&t);
    if (tm_info != NULL) {
        strftime(buf,taille,"%d/%m/%Y %H:%M",tm_info);
    } else {
        snprintf(buf,taille,"Date invalide");
    }
}

static void viderLigne(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int lireEntier(const char *message,int min,int max) {
    int val, r;
    while (1) {
        printf("%s",message);
        r = scanf("%d",&val);
        if (r == EOF)
            return min;
        if (r == 1 && val >= min && val <= max) {
            viderLigne();
            return val;
        }
        printf("Entree invalide (attendu entre %d et %d).\n", min, max);
        viderLigne();
    }
}

static void AjouterEnQueue(ListeAdmissions *l,Admission *a) {
    a->suivant =NULL;
    if (l->queue !=NULL)
        l->queue->suivant = a;
    else
        l->tete = a;
    l->queue = a;
    l->NbAdmissions++;
}

Admission *creer_Admission(ListeAdmissions *l,pile sommet_patient,int id_patient,time_t date_admission,int priorite) {
    if (priorite < 1 || priorite > NbPriorites)
        return NULL;

    patient *p =rechercher_patient(sommet_patient, id_patient);
    if (p == NULL) {
        printf("Patient introuvable.\n");
        return NULL;
    }

    Admission *a =(Admission *)malloc(sizeof(Admission));
    if (a == NULL)
        return NULL;

    a->id =l->IDSuiv++;
    a->id_patient =id_patient;
    snprintf(a->nom_patient,sizeof(a->nom_patient),"%s",p->nom);
    snprintf(a->prenom_patient, sizeof(a->prenom_patient),"%s",p->prenom);
    a->age_patient = p->age;
    a->date_admission =date_admission;
    a->priorite = priorite;
    a->statut = En_Attente;

    p->nombre_ticket++;
    modifier_char_patient(p,"status","En attente");

    AjouterEnQueue(l,a);
    return a;
}

Admission *rechercher_Admission(const ListeAdmissions *l,int id) {
    Admission *a = l->tete;
    while (a != NULL && a->id != id) {
        a =a->suivant;
    }
    return a;
}

int changerStatut(ListeAdmissions *l,int id,StatutAdmission nouveau) {
    Admission *a =rechercher_Admission(l, id);
    int autorise = 0;

    if (a == NULL)
        return 0;
    if (a->statut == En_Attente && (nouveau == En_Cours || nouveau == Annulee))
        autorise = 1;
    else if (a->statut == En_Cours && nouveau == Terminee)
        autorise = 1;
    if (!autorise)
        return -1;
    a->statut = nouveau;
    return 1;
}

int supprimer_Admission(ListeAdmissions *l,int id) {
    return changerStatut(l,id,Annulee);
}

const char *StatutVersTexte(StatutAdmission s) {
    switch (s) {
        case En_Attente: return "En attente";
        case En_Cours: return "En cours";
        case Terminee: return "Terminee";
        case Annulee: return "Annulee";
    }
    return "Inconnu";
}

const char *libellePriorite(int priorite) {
    static const char *noms[NbPriorites] = {
        "Critique","Tres urgent","Urgent","Moins urgent","Non urgent"
    };
    if (priorite < 1 || priorite > NbPriorites)
        return "?";
    return noms[priorite - 1];
}

void EcrireAdmission(FILE *f,const Admission *a) {
    char date[20];
    formaterDate(a->date_admission, date, sizeof date);
    fprintf(f,"Adm #%d | Patient #%d (%s %s, %d ans) | %s | P%d (%s) | %s\n",
            a->id,a->id_patient,a->nom_patient,a->prenom_patient,a->age_patient,
            date,a->priorite,libellePriorite(a->priorite),StatutVersTexte(a->statut));
}

void AfficherAdmission(const Admission *a) {
    EcrireAdmission(stdout, a);
}

int ListerAdmissionsDuJour(const ListeAdmissions *l) {
    time_t maintenant = time(NULL);
    struct tm auj = *localtime(&maintenant);
    int n = 0;

    for (Admission *a = l->tete;a != NULL;a = a->suivant) {
        struct tm *t = localtime(&a->date_admission);
        if (t != NULL && t->tm_year == auj.tm_year && t->tm_yday == auj.tm_yday) {
            AfficherAdmission(a);
            n++;
        }
    }
    if (n == 0)
        printf("Aucune admission aujourd'hui.\n");
    return n;
}

int ListerAdmissionsParStatut(const ListeAdmissions *l, StatutAdmission s) {
    int n = 0;

    for (Admission *a = l->tete; a != NULL; a = a->suivant) {
        if (a->statut == s) {
            AfficherAdmission(a);
            n++;
        }
    }
    if (n == 0)
        printf("Aucune admission avec le statut \"%s\".\n", StatutVersTexte(s));
    return n;
}

int SauvegarderAdmissions(const ListeAdmissions *l, const char *chemin) {
    FILE *f = fopen(chemin, "wb");
    Admission *a;

    if (f == NULL)
        return 0;
    fwrite(&l->IDSuiv, sizeof(int), 1, f);
    for (a = l->tete;a != NULL;a = a->suivant) {
        Admission copie = *a;
        copie.suivant = NULL;
        fwrite(&copie, sizeof(Admission),1,f);
    }
    fclose(f);
    return 1;
}

int ChargerAdmissions(ListeAdmissions *l,const char *chemin) {
    FILE *f = fopen(chemin,"rb");
    Admission tmp;
    int suiv;

    if (f == NULL)
        return 0;
    liberer_Admissions(l);
    if (fread(&suiv, sizeof(int),1,f) != 1) {
        fclose(f);
        return 0;
    }
    while (fread(&tmp,sizeof(Admission),1,f) == 1) {
        Admission *a = (Admission *)malloc(sizeof(Admission));
        if (a == NULL)
            break;
        *a = tmp;
        AjouterEnQueue(l, a);
    }
    l->IDSuiv =suiv;
    fclose(f);
    return 1;
}

void MenuAdmissions(ListeAdmissions *l,pile sommet_patient) {
    int choix, id;
    Admission *a;

    (void)sommet_patient;
    do {
        printf("\n**ADMISSIONS (%d au total)**\n", l->NbAdmissions);
        printf("1.Admissions du jour\n");
        printf("2.Admissions en attente\n");
        printf("3.Admissions en cours\n");
        printf("4.Rechercher une admission\n");
        printf("0.Retour\n");
        choix = lireEntier("Votre choix : ",0,4);
        switch (choix) {
            case 1: ListerAdmissionsDuJour(l); break;
            case 2: ListerAdmissionsParStatut(l,En_Attente); break;
            case 3: ListerAdmissionsParStatut(l,En_Cours); break;
            case 4:
                id = lireEntier("Numero de l'admission : ",1,1000000);
                a = rechercher_Admission(l, id);
                if (a != NULL) AfficherAdmission(a);
                else           printf("Admission introuvable.\n");
                break;
        }
    } while (choix != 0);
}
