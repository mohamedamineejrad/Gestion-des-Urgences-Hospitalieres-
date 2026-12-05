#include "patient.h"
pile empiler(pile sommet, patient p) {
    noeud *nouv = malloc(sizeof(noeud));
    if (nouv == NULL) {
        printf("Erreur allocation memoire.\n");
        return sommet;
    }
    nouv->p = p;
    nouv->suiv = sommet;
    return nouv;
}

patient create_patient(int id, char nom[], char prenom[], int age, char status[],char sex[], char groupe_sanguin[], char telephone[],int poids, char alergies[]) {
    patient p;
    p.id = id;
    strncpy(p.nom, nom, 19); p.nom[19] = '\0';
    strncpy(p.prenom, prenom, 19); p.prenom[19] = '\0';
    p.age = age;
    p.nombre_ticket = 0;
    strncpy(p.status, status, 19); p.status[19] = '\0';
    strncpy(p.sex, sex, 9); p.sex[9] = '\0';
    strncpy(p.groupe_sanguin, groupe_sanguin, 4); p.groupe_sanguin[4] = '\0';
    strncpy(p.telephone, telephone, 14); p.telephone[14] = '\0';
    p.poids = poids;
    strncpy(p.alergies, alergies, 99); p.alergies[99] = '\0';
    return p;
}

patient* rechercher_patient(pile sommet, int id) {
    noeud *courant = sommet;
    while (courant != NULL) {
        if (courant->p.id == id) {
            return &(courant->p);
        }
        courant = courant->suiv;
    }
    return NULL;
}

void save_patient(patient p, const char *filename) {
    FILE *f = fopen(filename, "a");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }
    fprintf(f, "%d;%s;%s;%d;%d;%s;%s;%s;%s;%d;%s\n",
            p.id, p.nom, p.prenom, p.age, p.nombre_ticket,
            p.status, p.sex, p.groupe_sanguin, p.telephone,
            p.poids, p.alergies);
    fclose(f);
}

void save_all_patients(pile sommet, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier pour sauvegarde globale.\n");
        return;
    }
    noeud *courant = sommet;
    while (courant != NULL) {
        fprintf(f, "%d;%s;%s;%d;%d;%s;%s;%s;%s;%d;%s\n",
                courant->p.id, courant->p.nom, courant->p.prenom,
                courant->p.age, courant->p.nombre_ticket, courant->p.status,
                courant->p.sex, courant->p.groupe_sanguin, courant->p.telephone,
                courant->p.poids, courant->p.alergies);
        courant = courant->suiv;
    }
    fclose(f);
}

pile load_patients(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return NULL;
    }
    pile sommet = NULL;
    patient p;
    while (fscanf(f, "%d;%19[^;];%19[^;];%d;%d;%19[^;];%9[^;];%4[^;];%14[^;];%d;%99[^\n]\n",
                  &p.id, p.nom, p.prenom, &p.age, &p.nombre_ticket,
                  p.status, p.sex, p.groupe_sanguin, p.telephone,
                  &p.poids, p.alergies) == 11) {
        sommet = empiler(sommet, p);
    }
    fclose(f);
    return sommet;
}

int check_char(const char chaine[]) {
    if (chaine[0] == '\0') return 0;
    for (int i = 0; chaine[i] != '\0'; i++) {
        if (!isalpha((unsigned char)chaine[i]) && chaine[i] != ' ' && chaine[i] != '-') {
            printf("La chaine contient des caracteres invalides.\n");
            return 0;
        }
    }
    return 1;
}

int check_int(int entier) {
    if (entier < 0) {
        printf("La valeur doit etre un entier positif.\n");
        return 0;
    }
    return 1;
}

void modifier_char_patient(patient *p, const char critere[], const char nouvelle_valeur[]) {
    if (strcmp(critere, "nom") == 0) { strncpy(p->nom, nouvelle_valeur, 19); p->nom[19] = '\0'; }
    else if (strcmp(critere, "prenom") == 0) { strncpy(p->prenom, nouvelle_valeur, 19); p->prenom[19] = '\0'; }
    else if (strcmp(critere, "status") == 0) { strncpy(p->status, nouvelle_valeur, 19); p->status[19] = '\0'; }
    else if (strcmp(critere, "sex") == 0) { strncpy(p->sex, nouvelle_valeur, 9); p->sex[9] = '\0'; }
    else if (strcmp(critere, "groupe_sanguin") == 0) { strncpy(p->groupe_sanguin, nouvelle_valeur, 4); p->groupe_sanguin[4] = '\0'; }
    else if (strcmp(critere, "alergies") == 0) { strncpy(p->alergies, nouvelle_valeur, 99); p->alergies[99] = '\0'; }
    else if (strcmp(critere, "telephone") == 0) { strncpy(p->telephone, nouvelle_valeur, 14); p->telephone[14] = '\0'; }
    else printf("Critere invalide.\n");
}

void modifier_int_patient(patient *p, const char critere[], int nouvelle_valeur) {
    if (strcmp(critere, "age") == 0) p->age = nouvelle_valeur;
    else if (strcmp(critere, "nombre_ticket") == 0) p->nombre_ticket = nouvelle_valeur;
    else if (strcmp(critere, "poids") == 0) p->poids = nouvelle_valeur;
    else printf("Critere invalide.\n");
}

void afficher_patient(patient p) {
    printf("ID: %d | %s %s (%d ans, %s, %d kg) | GS: %s | Tel: %s | Status: %s | Allergies: %s\n",
           p.id, p.nom, p.prenom, p.age, p.sex, p.poids,
           p.groupe_sanguin, p.telephone, p.status, p.alergies);
}

void afficher_tous_patients(pile sommet) {
    noeud *courant = sommet;
    if (courant == NULL) {
        printf("Aucun patient enregistre.\n");
        return;
    }
    while (courant != NULL) {
        afficher_patient(courant->p);
        courant = courant->suiv;
    }
}

void free_patients(pile sommet) {
    noeud *courant = sommet;
    while (courant != NULL) {
        noeud *temp = courant;
        courant = courant->suiv;
        free(temp);
    }
}