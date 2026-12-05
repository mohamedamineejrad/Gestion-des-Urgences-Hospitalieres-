#include "queue.h"

void init_file_Admission(file_Admission *f) {
    f->tete = NULL;
    f->queue = NULL;
}

int enfiler_Admission(file_Admission *f, Admission adm) {
    noeud_file_Admission *nouveau = (noeud_file_Admission *)malloc(sizeof(noeud_file_Admission));
    if (nouveau ==NULL){
        printf("Erreur d'allocation memoire.\n");
        return 0;
    }
    nouveau->adm=adm;
    nouveau->adm.suivant=NULL;
    nouveau->suiv=NULL;
    if (f->queue==NULL){
        f->tete=nouveau;
        f->queue=nouveau;
    }
    else{
        f->queue->suiv=nouveau;
        f->queue=nouveau;
    }
    return 1;
}

int defiler_Admission(file_Admission *f, Admission *adm){
    if (f->tete==NULL){
        printf("La file est vide.\n");
        return 0;
    }
    noeud_file_Admission *temp=f->tete;
    if (f->tete==f->queue){
        f->tete=NULL;
        f->queue=NULL;
    }
    else{
        f->tete=f->tete->suiv;
    }
    *adm=temp->adm;
    free(temp);
    return 1;
}

int max_priorite_file(file_Admission *f){
    if (f->tete==NULL){
        printf("La file est vide.\n");
        return -1;
    }
    int max_p=f->tete->adm.priorite;
    noeud_file_Admission *courant=f->tete->suiv;
    while (courant!=NULL){
        if (courant->adm.priorite>max_p){
            max_p=courant->adm.priorite;
        }
        courant=courant->suiv;
    }
    return max_p;
}

void trier_file_par_priorite(file_Admission *f){
    noeud_file_Admission *trie=NULL;
    noeud_file_Admission *courant=f->tete;
    if (f->tete==NULL || f->tete->suiv==NULL){
        return;
    }
    while (courant!=NULL){
        noeud_file_Admission *suivant=courant->suiv;
        if (trie==NULL || courant->adm.priorite<trie->adm.priorite){
            courant->suiv=trie;
            trie=courant;
        }
        else{
            noeud_file_Admission *p=trie;
            while (p->suiv!=NULL && p->suiv->adm.priorite<=courant->adm.priorite){
                p=p->suiv;
            }
            courant->suiv=p->suiv;
            p->suiv=courant;
        }
        courant=suivant;
    }
    f->tete=trie;
    courant=trie;
    while (courant->suiv!=NULL){
        courant=courant->suiv;
    }
    f->queue=courant;
}

void afficher_file_Admission(file_Admission *f){
    noeud_file_Admission *courant=f->tete;
    if (courant==NULL){
        printf("La file d'attente est vide.\n");
        return;
    }
    while (courant!=NULL){
        printf("ID: %d, Nom: %s, Prenom: %s, Age: %d, Priorite: %d (%s)\n",
               courant->adm.id,courant->adm.nom_patient,courant->adm.prenom_patient,
               courant->adm.age_patient,courant->adm.priorite,libellePriorite(courant->adm.priorite));
        courant=courant->suiv;
    }
}

void liberer_file_Admission(file_Admission *f){
    noeud_file_Admission *courant=f->tete;
    while (courant!=NULL){
        noeud_file_Admission *temp=courant;
        courant=courant->suiv;
        free(temp);
    }
    f->tete=NULL;
    f->queue=NULL;
}

void reconstruire_file_Admission(file_Admission *f, const ListeAdmissions *l){
    Admission *a;
    liberer_file_Admission(f);
    for (a=l->tete; a!=NULL; a=a->suivant){
        if (a->statut==En_Attente){
            enfiler_Admission(f,*a);
        }
    }
    trier_file_par_priorite(f);
}
