#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

#include "patient.h"
#include "admission.h"
#include "queue.h"
#include "docteur.h"
#include "PriseEnCharge.h"
#include "consultation.h"
#include "stat.h"
#include "ressources.h"

#define FICHIER_PATIENTS   "data/patients.txt"
#define FICHIER_DOCTEURS   "data/docteurs.txt"
#define FICHIER_ADMISSIONS "data/admissions.dat"
#define FICHIER_PEC        "data/prises_en_charge.dat"

#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define CYAN   "\033[1;36m"
#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define RED    "\033[1;31m"

static void assurer_dossier_data(void) {
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0777);
#endif
}

static void effacer_ecran(void) {
    printf("\033[2J\033[H");
}

static void vider_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int lire_int(const char *prompt, int min, int max) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1 && val >= min && val <= max) {
            vider_buffer();
            return val;
        }
        printf(RED "Entree invalide (%d a %d).\n" RESET, min, max);
        vider_buffer();
    }
}

static void lire_texte(const char *prompt, char *buf, size_t taille) {
    printf("%s", prompt);
    if (fgets(buf, (int)taille, stdin) != NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

static void afficher_menu_principal(void) {
    effacer_ecran();
    printf(CYAN "+======================================================================+\n");
    printf("|              " BOLD "URGENCES HOSPITALIERES - SERVICE D'ACCUEIL" RESET CYAN "            |\n");
    printf("+======================================================================+\n");
    printf("|  " GREEN "[1]" RESET CYAN " Patients & Fiches        |  " GREEN "[5]" RESET CYAN " Dossiers & Statistiques     |\n");
    printf("|  " GREEN "[2]" RESET CYAN " Nouvelle Admission         |  " GREEN "[6]" RESET CYAN " Consulter Admissions        |\n");
    printf("|  " GREEN "[3]" RESET CYAN " File d'Attente (Priorite)  |  " GREEN "[7]" RESET CYAN " Docteurs & Ressources       |\n");
    printf("|  " GREEN "[4]" RESET CYAN " Prise en Charge & Examen   |  " YELLOW "[0]" RESET CYAN " Sauvegarder & Quitter       |\n");
    printf("+======================================================================+\n" RESET);
}

static void menu_patients(pile *patients) {
    int choix;
    do {
        printf("\n" BOLD "+----------------------------------------------------------------------+" RESET "\n");
        printf("| " BOLD "GESTION DES PATIENTS" RESET "                                                 |\n");
        printf("+----------------------------------------------------------------------+\n");
        printf("  1. Ajouter un patient\n");
        printf("  2. Afficher tous les patients\n");
        printf("  3. Rechercher un patient par ID\n");
        printf("  0. Retour au menu principal\n");
        choix = lire_int("Choix : ", 0, 3);

        if (choix == 1) {
            int id = lire_int("ID patient : ", 1, 1000000);
            if (rechercher_patient(*patients, id) != NULL) {
                printf(RED "Cet ID existe deja.\n" RESET);
                continue;
            }
            char nom[20], prenom[20], sex[10], gs[5], tel[15], allergies[100];
            int age, poids;

            lire_texte("Nom : ", nom, sizeof nom);
            lire_texte("Prenom : ", prenom, sizeof prenom);
            age = lire_int("Age : ", 0, 130);
            lire_texte("Sexe : ", sex, sizeof sex);
            lire_texte("Groupe sanguin : ", gs, sizeof gs);
            lire_texte("Telephone : ", tel, sizeof tel);
            poids = lire_int("Poids (kg) : ", 1, 400);
            lire_texte("Allergies : ", allergies, sizeof allergies);

            if (check_char(nom) && check_char(prenom) && check_int(age) && check_int(poids)) {
                patient p = create_patient(id, nom, prenom, age, "Enregistre", sex, gs, tel, poids, allergies);
                *patients = empiler(*patients, p);
                save_patient(p, FICHIER_PATIENTS);
                printf(GREEN "Patient enregistre avec succes.\n" RESET);
            }
        } else if (choix == 2) {
            afficher_tous_patients(*patients);
        } else if (choix == 3) {
            int id = lire_int("ID patient : ", 1, 1000000);
            patient *p = rechercher_patient(*patients, id);
            if (p != NULL) afficher_patient(*p);
            else printf(RED "Patient introuvable.\n" RESET);
        }
    } while (choix != 0);
}

static void menu_docteurs_et_ressources(pile_docteur *docteurs, const Liste_PriseEnCharge *pec, const ListeAdmissions *adm) {
    int choix;
    do {
        printf("\n" BOLD "+----------------------------------------------------------------------+" RESET "\n");
        printf("| " BOLD "DOCTEURS & RESSOURCES" RESET "                                                |\n");
        printf("+----------------------------------------------------------------------+\n");
        printf("  1. Ajouter un docteur\n");
        printf("  2. Afficher les docteurs\n");
        printf("  3. Salles et alerte de saturation\n");
        printf("  0. Retour au menu principal\n");
        choix = lire_int("Choix : ", 0, 3);

        if (choix == 1) {
            int id = lire_int("ID docteur : ", 1, 1000000);
            int age = lire_int("Age : ", 20, 90);
            char nom[20], prenom[20], spe[20], sex[10], tel[15];
            lire_texte("Nom : ", nom, sizeof nom);
            lire_texte("Prenom : ", prenom, sizeof prenom);
            lire_texte("Specialite : ", spe, sizeof spe);
            lire_texte("Sexe : ", sex, sizeof sex);
            lire_texte("Telephone : ", tel, sizeof tel);

            *docteurs = empiler_docteur(*docteurs, creer_docteur(id, nom, prenom, age, spe, sex, tel));
            save_docteur(*docteurs, FICHIER_DOCTEURS);
            printf(GREEN "Docteur ajoute avec succes.\n" RESET);
        } else if (choix == 2) {
            if (*docteurs == NULL) {
                printf("Aucun docteur enregistre.\n");
            } else {
                for (noeud_docteur *c = *docteurs; c != NULL; c = c->suiv) {
                    afficher_docteur(c->d);
                    printf("----------------------------------------\n");
                }
            }
        } else if (choix == 3) {
            MenuRessources(pec, adm);
        }
    } while (choix != 0);
}

int main(void) {
    assurer_dossier_data();

    pile patients = load_patients(FICHIER_PATIENTS);
    pile_docteur docteurs = load_docteur(FICHIER_DOCTEURS);
    ListeAdmissions admissions;
    file_Admission file;
    Liste_PriseEnCharge pec;

    init_ListeAdmissions(&admissions);
    init_file_Admission(&file);
    init_Liste_PriseEnCharge(&pec);

    ChargerAdmissions(&admissions, FICHIER_ADMISSIONS);
    charger_PriseEnCharge(&pec, FICHIER_PEC);
    reconstruire_file_Admission(&file, &admissions);
    synchroniser_docteurs(&pec, docteurs);

    int choix;
    do {
        afficher_menu_principal();
        afficher_alerte_saturation(&pec, &admissions);
        choix = lire_int("Votre choix : ", 0, 7);

        switch (choix) {
            case 1:
                menu_patients(&patients);
                break;
            case 2: {
                int idPat = lire_int("ID du patient : ", 1, 1000000);
                int prio = lire_int("Priorite (1=Critique a 5=Non urgent) : ", 1, NbPriorites);
                Admission *a = creer_Admission(&admissions, patients, idPat, time(NULL), prio);
                if (a != NULL) {
                    enfiler_Admission(&file, *a);
                    trier_file_par_priorite(&file);
                    save_all_patients(patients, FICHIER_PATIENTS);
                    printf(GREEN "Admission #%d creee.\n" RESET, a->id);
                }
                break;
            }
            case 3:
                trier_file_par_priorite(&file);
                printf("\n" BOLD "+----------------------------------------------------------------------+" RESET "\n");
                printf("| " BOLD "FILE D'ATTENTE PAR PRIORITE" RESET "                                          |\n");
                printf("+----------------------------------------------------------------------+\n");
                afficher_file_Admission(&file);
                printf("\nAppuyez sur Entree pour revenir au menu...");
                getchar();
                break;
            case 4:
                MenuPriseEnCharge(&pec, &admissions, &file, patients, docteurs);
                save_all_patients(patients, FICHIER_PATIENTS);
                break;
            case 5:
                afficher_dossiers_stats(patients, docteurs, &admissions, &pec);
                break;
            case 6:
                MenuAdmissions(&admissions, patients);
                break;
            case 7:
                menu_docteurs_et_ressources(&docteurs, &pec, &admissions);
                break;
            case 0:
                save_all_patients(patients, FICHIER_PATIENTS);
                save_docteur(docteurs, FICHIER_DOCTEURS);
                SauvegarderAdmissions(&admissions, FICHIER_ADMISSIONS);
                sauvegarder_PriseEnCharge(&pec, FICHIER_PEC);
                printf(GREEN "Sauvegarde effectuee. Fin du programme.\n" RESET);
                break;
        }
    } while (choix != 0);

    liberer_Liste_PriseEnCharge(&pec);
    liberer_file_Admission(&file);
    liberer_Admissions(&admissions);
    free_docteurs(docteurs);
    free_patients(patients);
    return 0;
}
