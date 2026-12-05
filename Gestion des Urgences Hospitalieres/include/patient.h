#ifndef PATIENT_H
#define PATIENT_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct patient {
    int id;
    char nom[20];
    char prenom[20];
    int age;
    int nombre_ticket;
    char status[20];
    char sex[10];
    char groupe_sanguin[5];
    char telephone[15];
    int poids;
    char alergies[100];
} patient;

typedef struct noeud {
    patient p;
    struct noeud *suiv;
} noeud;

typedef noeud* pile;

pile empiler(pile sommet, patient p);
patient create_patient(int id, char nom[], char prenom[], int age, char status[],
                       char sex[], char groupe_sanguin[], char telephone[],
                       int poids, char alergies[]);
patient* rechercher_patient(pile sommet, int id);
void save_patient(patient p, const char *filename);
void save_all_patients(pile sommet, const char *filename);
pile load_patients(const char *filename);
int check_char(const char chaine[]);
int check_int(int entier);
void modifier_char_patient(patient *p, const char critere[], const char nouvelle_valeur[]);
void modifier_int_patient(patient *p, const char critere[], int nouvelle_valeur);
void afficher_patient(patient p);
void afficher_tous_patients(pile sommet);
void free_patients(pile sommet);

#endif
