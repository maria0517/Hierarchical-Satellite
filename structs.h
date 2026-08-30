#ifndef _HOME_MARIA05_LAB_SDA_TEME_SDA_TEMA2_CHECKER_STRUCTS_H_
#define _HOME_MARIA05_LAB_SDA_TEME_SDA_TEMA2_CHECKER_STRUCTS_H_

// Copyright [2025] <Oprea Maria-314CD>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGHT 250
#define MAX_CODF_LENGHT 50

typedef struct date_satelit {
    int frecv;
    char nume[MAX_NAME_LENGHT];
} date_satelit;

typedef struct nod_arbore {
    date_satelit un_satelit;
    struct nod_arbore* parinte;
    struct nod_arbore* left;
    struct nod_arbore* right;
    struct nod_arbore** copii_multicai;
    int nr_copii_multi;
} *NodArbore;

typedef struct heap {
    int maxHeapsize;
    int size;
    NodArbore* elem_arbore;
} coada_prior;

coada_prior* makeQueue(int nr_max_sateliti);
int comparare(NodArbore nod1, NodArbore nod2);
coada_prior* cernere_sus(coada_prior* h, int idx);
coada_prior* cernere_jos(coada_prior* h, int idx);
void insert(coada_prior *h, NodArbore satelit_add);
NodArbore init_tree_bin(coada_prior* lista_sateliti);
void printLevel(NodArbore radacina, int level, FILE* g);
int inaltime_arbore(NodArbore radacina);
void printLevelOrder(NodArbore radacina, FILE* g);
void gasire_satelit(NodArbore radacina, char* codf, FILE* g);
NodArbore cautare_nod_arbore(NodArbore radacina, char* nume);
NodArbore cautare_arbori_mmulti(NodArbore rad_multi, char* nume);
void creare_arbore_multi(NodArbore radacina_multi, FILE* f);
void facere_cod(NodArbore nod_plecare, NodArbore radacina, FILE* g);
NodArbore gasire_parinte_comun(char* nume, char* nume1, NodArbore radacina);
int drum_noduri(char* nume, char* nume1, NodArbore radacina,
    NodArbore* lista_rad_multi, int nr_subarb);
void free_morman(coada_prior* h);
void free_arbore(NodArbore nod);

#endif  // _HOME_MARIA05_LAB_SDA_TEME_SDA_TEMA2_CHECKER_STRUCTS_H_
