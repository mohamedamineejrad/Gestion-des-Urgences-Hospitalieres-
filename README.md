# Gestion des Urgences Hospitalieres:
Application console modulaire en langage C permettant de gerer le parcours complet des patients au sein d'un service d'urgences hospitalieres.
                                    TEAM:M4LL0C_M4FI4:
                                    MOHAMED YOUSSEF SAFI.
                                    MOHAMED AMINE JRAD.
                                    MOHAMED HEDI MASMOUDI.

## Architecture du Projet
Gestion-Urgences-ENSI/
├── include/
│   ├── patient.h
│   ├── admission.h
│   ├── queue.h
│   ├── docteur.h
│   ├── consultation.h
│   ├── triage.h
│   ├── PriseEnCharge.h
│   ├── stat.h
│   └── ressources.h
├── src/
│   ├── main.c
│   ├── patient.c
│   ├── admission.c
│   ├── queue.c
│   ├── docteur.c
│   ├── consultation.c
│   ├── PriseEnCharge.c
│   ├── stat.c
│   └── ressources.c
├── data/
├── Makefile
└── README.md

## Modules Implementes par M4LL0C_M4FI4:

1. **Patients (`patient.h` & `patient.c`)** : Enregistrement, recherche par ID, mise a jour des fiches et sauvegarde texte (`data/patients.txt`).
2. **Admissions (`admission.h` & `admission.c`)** : Creation des tickets d'admission avec 5 niveaux de priorite (`Critique` a `Non urgent`), suivi des statuts et sauvegarde binaire (`data/admissions.dat`).
3. **File d'attente par priorite (`queue.h` & `queue.c`)** : File dynamique triee par niveau d'urgence (`trier_file_par_priorite`) et reconstruction automatique au demarrage.
4. **Docteurs (`docteur.h` & `docteur.c`)** : Gestion de l'equipe medicale et file de patients suivis par medecin (`data/docteurs.txt`).
5. **Prise en charge & Aide au diagnostic (`PriseEnCharge.h/c` & `consultation.h/c`)** : Affectation d'un docteur et d'une salle, arbre binaire de decision clinique lors de la cloture des soins et prise en compte automatique de l'age fragile (< 2 ans ou >= 75 ans).
6. **Dossiers & Statistiques (`stat.h` & `stat.c`)** : Dossier medical complet par patient, repartition par priorite/statut/orientation, temps d'attente moyen et duree moyenne de soin.
7. **Ressources & Affluence (`ressources.h` & `ressources.c`)** : Suivi en temps reel de l'occupation des 20 salles et declenchement d'alertes en cas de forte affluence.

## Compilation et Execution
directement avec `gcc` :
```bash
gcc -Wall -Wextra -g -Iinclude src/*.c -o urgences
./urgences
```

### Sous Windows (MinGW)
```bash
gcc -Wall -Wextra -g -Iinclude src/*.c -o urgences.exe
.\urgences.exe
```
