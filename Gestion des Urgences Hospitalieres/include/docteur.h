#ifndef DOCTEUR_H
#define DOCTEUR_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct noeud_file_patient {
    int id_patient;
    struct noeud_file_patient *suiv;
}noeud_file_patient;
typedef struct {
    noeud_file_patient *tete;
    noeud_file_patient *queue;
}file_patients_docteur;
typedef struct docteur
{
    int id;
    char nom[20];
    char prenom[20];
    int age;
    char specialite[20];
    char sex[10];
    char telephone[15];
    file_patients_docteur file_patient;
}docteur;
typedef struct noeud_docteur{
    docteur d;
    struct noeud_docteur *suiv;
}noeud_docteur;
typedef noeud_docteur* pile_docteur;
pile_docteur empiler_docteur(pile_docteur p, docteur d);
void free_docteurs(pile_docteur p);
docteur creer_docteur(int id,const char nom[],const char prenom[],int age,const char specialite[],const char sex[],const char telephone[]);
void modifier_char_docteur(docteur *d,const char critere[],const char nouvelle_valeur[]);
void modifier_int_docteur(docteur *d,const char critere[],int nouvelle_valeur);
void afficher_docteur(docteur d);
void save_docteur(pile_docteur p,const char *filename);
pile_docteur load_docteur(const char *filename);
#endif
