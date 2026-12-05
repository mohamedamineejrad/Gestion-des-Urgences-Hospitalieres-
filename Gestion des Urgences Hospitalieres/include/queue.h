#ifndef FILE_PRIORITE_H
#define FILE_PRIORITE_H
#include "admission.h"
typedef struct noeud_file_Admission{
    Admission adm;
    struct noeud_file_Admission *suiv;
}noeud_file_Admission;
typedef struct file_Admission{
    noeud_file_Admission *tete;
    noeud_file_Admission *queue;
}file_Admission;
void init_file_Admission(file_Admission *f);
int enfiler_Admission(file_Admission *f,Admission adm);
int defiler_Admission(file_Admission *f,Admission *adm);
int max_priorite_file(file_Admission *f);
void trier_file_par_priorite(file_Admission *f);
void afficher_file_Admission(file_Admission *f);
void liberer_file_Admission(file_Admission *f);
void reconstruire_file_Admission(file_Admission *f,const ListeAdmissions *l);
#endif
