#include "docteur.h"

static void vider_file_patient(file_patients_docteur *f){
    noeud_file_patient *courant=f->tete;
    while(courant!=NULL){
        noeud_file_patient *temp=courant;
        courant=courant->suiv;
        free(temp);
    }
    f->tete=NULL;
    f->queue=NULL;
}

pile_docteur empiler_docteur(pile_docteur p, docteur d){
    noeud_docteur *nouveau_noeud =malloc(sizeof(noeud_docteur));
    if(nouveau_noeud==NULL){
        printf("Erreur d'allocation de memoire.\n");
        return p;
    }
    nouveau_noeud->d=d;
    nouveau_noeud->suiv=p;
    return nouveau_noeud;
}

void free_docteurs(pile_docteur p){
    noeud_docteur *courant=p;
    while (courant!=NULL){
        noeud_docteur *temp=courant;
        courant=courant->suiv;
        vider_file_patient(&(temp->d.file_patient));
        free(temp);
    }
}

docteur creer_docteur(int id,const char nom[],const char prenom[],int age,const char specialite[],const char sex[],const char telephone[]){
    docteur d;
    d.id=id;
    snprintf(d.nom,sizeof(d.nom),"%s",nom);
    snprintf(d.prenom,sizeof(d.prenom),"%s",prenom);
    d.age=age;
    snprintf(d.specialite,sizeof(d.specialite),"%s",specialite);
    snprintf(d.sex,sizeof(d.sex),"%s",sex);
    snprintf(d.telephone,sizeof(d.telephone),"%s",telephone);
    d.file_patient.tete=NULL;
    d.file_patient.queue=NULL;
    return d;
}

void modifier_char_docteur(docteur *d,const char critere[],const char nouvelle_valeur[]){
    if(strcmp(critere,"nom")==0){
        snprintf(d->nom,sizeof(d->nom),"%s",nouvelle_valeur);
    }else if(strcmp(critere,"prenom")==0){
        snprintf(d->prenom,sizeof(d->prenom),"%s",nouvelle_valeur);
    }else if(strcmp(critere,"specialite")==0){
        snprintf(d->specialite,sizeof(d->specialite),"%s",nouvelle_valeur);
    }else if(strcmp(critere,"sex")==0){
        snprintf(d->sex,sizeof(d->sex),"%s",nouvelle_valeur);
    }else if(strcmp(critere,"telephone")==0){
        snprintf(d->telephone,sizeof(d->telephone),"%s",nouvelle_valeur);
    }else{
        printf("Critere invalide.\n");
    }
}

void modifier_int_docteur(docteur *d,const char critere[],int nouvelle_valeur){
    if(strcmp(critere,"id")==0){
        d->id=nouvelle_valeur;
    }else if(strcmp(critere,"age")==0){
        d->age=nouvelle_valeur;
    }else{
        printf("Critere invalide.\n");
    }
}

void afficher_docteur(docteur d){
    printf("ID: %d\n", d.id);
    printf("Nom: %s\n", d.nom);
    printf("Prenom: %s\n", d.prenom);
    printf("Age: %d\n", d.age);
    printf("Specialite: %s\n", d.specialite);
    printf("Sexe: %s\n", d.sex);
    printf("Telephone: %s\n", d.telephone);
}

void save_docteur(pile_docteur p,const char *filename){
    FILE *file=fopen(filename,"w");
    if(file==NULL){
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }
    noeud_docteur *courant=p;
    while(courant!=NULL){
        fprintf(file,"%d;%s;%s;%d;%s;%s;%s\n",
                courant->d.id,
                courant->d.nom,
                courant->d.prenom,
                courant->d.age,
                courant->d.specialite,
                courant->d.sex,
                courant->d.telephone);
        courant=courant->suiv;
    }
    fclose(file);
}

static void lire_champ(char **cur,char *dest,size_t taille){
    char *fin=strchr(*cur,';');
    size_t n=(fin!=NULL)?(size_t)(fin-*cur):strlen(*cur);
    if (n>=taille) n=taille-1;
    memcpy(dest,*cur,n);
    dest[n]='\0';
    *cur=(fin!=NULL)?fin+1:*cur+strlen(*cur);
}

pile_docteur load_docteur(const char *filename){
    FILE *file=fopen(filename,"r");
    char ligne[256];
    pile_docteur p=NULL;
    pile_docteur inverse=NULL;
    if (file==NULL){
        return NULL;
    }
    while(fgets(ligne,sizeof ligne,file)!=NULL){
        char nb[16],nom[20],prenom[20],specialite[20],sex[10],telephone[15];
        char *cur=ligne;
        int id,age,nb_separateurs=0;
        ligne[strcspn(ligne,"\r\n")]='\0';
        for (char *c=ligne;*c!='\0';c++)
            if (*c==';') nb_separateurs++;
        if (nb_separateurs!=6) continue;
        lire_champ(&cur,nb,sizeof nb); id=atoi(nb);
        lire_champ(&cur,nom,sizeof nom);
        lire_champ(&cur,prenom,sizeof prenom);
        lire_champ(&cur,nb,sizeof nb); age=atoi(nb);
        lire_champ(&cur,specialite,sizeof specialite);
        lire_champ(&cur,sex,sizeof sex);
        lire_champ(&cur,telephone,sizeof telephone);
        p=empiler_docteur(p,creer_docteur(id,nom,prenom,age,specialite,sex,telephone));
    }
    fclose(file);
    while (p!=NULL){
        noeud_docteur *n=p;
        p=n->suiv;
        n->suiv=inverse;
        inverse=n;
    }
    return inverse;
}
