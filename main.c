// Copyright 2025 <Oprea Maria-314CD>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./structs.h"

int main(int argc, char* argv[]) {
    FILE* f = fopen(argv[2], "rt+");
    FILE* g = fopen(argv[3], "wt+");
    if (argc < 4) {
        fprintf(g, "argumentele nu au fost introduse corect");
        return -1;
    }
    int frecv = 0, nr_sateliti = 0;
    int nr_codif = 0, nr_sat_cautati = 0;
    int nr_sat_defecti = 0, dist = 0;
    int nr_subarb = 0;
    char nume[MAX_NAME_LENGHT],
    nume1[MAX_NAME_LENGHT], codificare[MAX_CODF_LENGHT];
    coada_prior* lista_sateliti;
    NodArbore satelit_add, radacina;
    NodArbore* lista_rad_multi;
    // hai sa construiesc arborele
    // printf("Introduceti numarul de sateliti: ");
    fscanf(f, "%d", &nr_sateliti);
    lista_sateliti = makeQueue(2*nr_sateliti);
    for (int i = 0; i <= nr_sateliti-1; i++) {
        // printf("Un satelit-frec:");
        fscanf(f, "%d", &frecv);
        // printf("Un satelit-nume: ");
        fscanf(f, "%s", nume);
        satelit_add = malloc(sizeof(struct nod_arbore));
        satelit_add->un_satelit.frecv = frecv;
        snprintf(satelit_add->un_satelit.nume,
        MAX_NAME_LENGHT, "%s", nume);
        satelit_add->left = satelit_add->right =
        satelit_add->parinte = NULL;
        satelit_add->nr_copii_multi = 0;
        insert(lista_sateliti, satelit_add);
    }
    // apel functie creare arbore binar
    radacina = init_tree_bin(lista_sateliti);
    if (strcmp(argv[1], "-c1") == 0) {
        // afisare pt 1
        printLevelOrder(radacina, g);
    } else if (strcmp(argv[1], "-c2") == 0) {
        // pentru 2
        // printf("Introoduceti nr de codificari: ");
        fscanf(f, "%d", &nr_codif);
        for (int i = 0; i <= nr_codif - 1; i++) {
           // printf("O codif: ");
            fscanf(f, "%s", codificare);
            gasire_satelit(radacina, codificare, g);
            fprintf(g, "\n");
        }
    } else if (strcmp(argv[1], "-c3") == 0) {
        // pentru 3
        // printf("Introduceti nr de sateliti de restabil drum: ");
        fscanf(f, "%d", &nr_sat_cautati);
        for (int i = 0; i <= nr_sat_cautati-1; i++) {
            // printf("Un nume: ");
            fscanf(f, "%s", nume);
            NodArbore nod_path = cautare_nod_arbore(radacina, nume);
            // am nodul ipotetic si acum pot sa ma duc spre radacina
            // nu se strica radacina
            // cand o fie ii bagam efectiv in fisier si nu mai avem prob
            facere_cod(nod_path, radacina, g);
        }
    } else if (strcmp(argv[1], "-c4") == 0) {
        // pentru 4
        // printf("Introoduceti nr de sateliti de cautat pt defecte: ");
        fscanf(f, "%d", &nr_sat_defecti);
        NodArbore satelit_stramos;
        // imi trebuie un nume cand incepe
        // printf("Un satelit defect: ");
        fscanf(f, "%s", nume);
        for (int i = 1; i <= nr_sat_defecti-1; i++) {
            // printf("Un satelit defect: ");
            fscanf(f, "%s", nume1);
            satelit_stramos = gasire_parinte_comun(nume, nume1, radacina);
            // reactualizez primul nume
            snprintf(nume, MAX_NAME_LENGHT,
            "%s", satelit_stramos->un_satelit.nume);
        }
        fprintf(g, "%s\n", satelit_stramos->un_satelit.nume);
    } else if (strcmp(argv[1], "-c5") == 0) {
        // pentru ultimul
        fscanf(f, "%d", &nr_subarb);
        lista_rad_multi = malloc(sizeof(NodArbore) * nr_subarb);
        for (int i = 0; i <= nr_subarb-1; i++) {
            lista_rad_multi[i] = malloc(sizeof(struct nod_arbore));
        }
        for (int i = 0; i <= nr_subarb-1; i++) {
            // printf("De cine legam subarb: ");
            fscanf(f, "%s", nume);
            NodArbore satelit_rad_bin = cautare_nod_arbore(radacina, nume);
            // acum am nodul de la care pleaca subarborele multicale
            // printf("Radacina arbore multicai:");
            fscanf(f, "%d", &frecv);
            fscanf(f, "%s", nume);
            // oricum sunt null ca e frunza da ca sa fim siguri
            satelit_rad_bin->left = satelit_rad_bin->right = NULL;
            satelit_rad_bin->nr_copii_multi = 1;
            satelit_rad_bin->copii_multicai = malloc(sizeof(NodArbore));
            satelit_rad_bin->copii_multicai[0] =
            malloc(sizeof(struct nod_arbore));
            satelit_rad_bin->copii_multicai[0]->un_satelit.frecv = frecv;
            snprintf(satelit_rad_bin->copii_multicai[0]->un_satelit.nume,
            MAX_NAME_LENGHT, "%s", nume);
            // acuma am radacina arborelui multicai
            satelit_rad_bin->copii_multicai[0]->parinte = satelit_rad_bin;
            // creez arborele multicai
            creare_arbore_multi(satelit_rad_bin->copii_multicai[0], f);
            // adaug radacina la vect de radacini
            lista_rad_multi[i] = satelit_rad_bin->copii_multicai[0];
        }
        // printf("lista de rad_subarb: ");
        // for(int i = 0; i <= nr_subarb-1; i++) {
        //     printf("%s ",lista_rad_multi[i]->un_satelit.nume);
        // }
        // printf("ce am in fiecare subarb: \n");
        // for(int i = 0; i <= nr_subarb-1; i++) {
        //     afiseaza_arbore_multicai(lista_rad_multi[i], 0);
        // }
        // am radacini subarb multi
        // printf("Introduceti intre cine calculam distanta: ");
        fscanf(f, "%s %s", nume, nume1);
        // si acum apelul; ce tare pot sa o dau asa si nu zice nimic (misto)
        dist = drum_noduri(nume, nume1, radacina, lista_rad_multi, nr_subarb);
        // printf("Distanta dintre nodurile alese este %d\n", dist);
        fprintf(g, "%d\n", dist);
    }

    // eliberare memorie folosita
    free_morman(lista_sateliti);
    free_arbore(radacina);
    return 0;
}
