// Copyright 2025 <Oprea Maria-314CD>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./structs.h"

coada_prior* makeQueue(int nr_max_sateliti) {
    coada_prior* gramada = malloc(sizeof(struct heap));
    gramada->maxHeapsize = nr_max_sateliti;
    gramada->size = 0;
    gramada->elem_arbore = malloc(nr_max_sateliti * sizeof(NodArbore));
    return gramada;
}

int comparare(NodArbore nod1, NodArbore nod2) {
    int diff_frecv = nod1->un_satelit.frecv - nod2->un_satelit.frecv;
    int diff_nume = strcmp(nod1->un_satelit.nume, nod2->un_satelit.nume);
    if (diff_frecv != 0) {
        return diff_frecv;
    } else {
        return diff_nume;
    }
}

coada_prior* cernere_sus(coada_prior* h, int idx) {
    while (idx >= 0 && comparare(h->elem_arbore[(idx - 1) / 2],
     h->elem_arbore[idx]) > 0) {
        // daca parintele e mai mare decat copilul se face switch
        NodArbore temp = h->elem_arbore[idx];
        h->elem_arbore[idx] = h->elem_arbore[(idx - 1) / 2];
        h->elem_arbore[(idx - 1) / 2] = temp;
        idx = (idx - 1) / 2;;
    }
    return h;
}


coada_prior* cernere_jos(coada_prior* h, int idx) {
    int maxIndex = idx;
    int left = idx * 2 + 1;
    if (left < h->size && comparare(h->elem_arbore[left],
    h->elem_arbore[maxIndex]) < 0)
        maxIndex = left;
    int right = idx * 2 + 2;
    if (right < h->size && comparare(h->elem_arbore[right],
    h->elem_arbore[maxIndex]) < 0)
        maxIndex = right;
    if (idx != maxIndex) {
        // se face swap
        NodArbore temp = h->elem_arbore[idx];
        h->elem_arbore[idx] = h->elem_arbore[maxIndex];
        h->elem_arbore[maxIndex] = temp;
        h = cernere_jos(h, maxIndex);
    }
    return h;
}


void insert(coada_prior *h, NodArbore satelit_add) {
    if (h->size == h->maxHeapsize) {
        h->maxHeapsize = h->maxHeapsize * 2;
        h->elem_arbore = realloc(h->elem_arbore,
        h->maxHeapsize * sizeof(NodArbore));
    }
    h->elem_arbore[h->size] = satelit_add;
    h = cernere_sus(h, h->size);
    // fac spatiu pentru unul nou
    h->size++;
}

NodArbore init_tree_bin(coada_prior* lista_sateliti) {
    // dupa ce ies de aici, am ramas doar cu radacina
    while (lista_sateliti->size > 1) {
        // trebuie sa iau primele 2 elemente cele mai mici
        NodArbore min_stanga = lista_sateliti->elem_arbore[0];
        // trebuie pus alt nod pe pozitia celui extras
        lista_sateliti->size--;
        lista_sateliti->elem_arbore[0] =
        lista_sateliti->elem_arbore[lista_sateliti->size];
        // refac heapul fara satelitul ala
        cernere_jos(lista_sateliti, 0);
        // se repeta distractia
        NodArbore min_dreapta = lista_sateliti->elem_arbore[0];
        lista_sateliti->size--;
        lista_sateliti->elem_arbore[0] =
        lista_sateliti->elem_arbore[lista_sateliti->size];
        cernere_jos(lista_sateliti, 0);
        // trebuie creat parintele
        NodArbore satelit_mama = malloc(sizeof(struct nod_arbore));
        // calc frec parintelui
        satelit_mama->un_satelit.frecv = min_dreapta->un_satelit.frecv +
        min_stanga->un_satelit.frecv;
        // creare nou nume
        // strcpy(satelit_mama->un_satelit.nume, min_stanga->un_satelit.nume);
        snprintf(satelit_mama->un_satelit.nume, MAX_NAME_LENGHT,
        "%s", min_stanga->un_satelit.nume);
        strncat(satelit_mama->un_satelit.nume,
        min_dreapta->un_satelit.nume, MAX_NAME_LENGHT - 1);
        satelit_mama->nr_copii_multi = 0;
        // fac legaturi
        satelit_mama->parinte = NULL;
        satelit_mama->left = min_stanga;
        satelit_mama->right = min_dreapta;
        min_stanga->parinte = min_dreapta->parinte = satelit_mama;
        // acum am satelitul, il adaug efectiv
        insert(lista_sateliti, satelit_mama);
    }
    return lista_sateliti->elem_arbore[0];
}

void printLevel(NodArbore radacina, int level, FILE* g) {
    if (radacina == NULL)
        return;
    if (level == 0) {
        fprintf(g, "%d-%s ", radacina->un_satelit.frecv,
        radacina->un_satelit.nume);
        return;
    }
    printLevel(radacina->left, level - 1, g);
    printLevel(radacina->right, level - 1, g);
}

int inaltime_arbore(NodArbore radacina) {
    if (radacina == NULL || (radacina->left == NULL
    && radacina->right == NULL))
        return 0;
    int left, right;
    left = inaltime_arbore(radacina->left);
    right = inaltime_arbore(radacina->right);
    if (left < right)
        return right + 1;
    return left + 1;
}

void printLevelOrder(NodArbore radacina, FILE* g) {
    int i, h = inaltime_arbore(radacina);
    for (i = 0; i <= h; i++) {
        printLevel(radacina, i, g);
        fprintf(g, "\n");
    }
}

void gasire_satelit(NodArbore radacina, char* codf, FILE* g) {
    NodArbore copie_rad = radacina;
    int lungime_cod = strlen(codf);
    for (int i = 0; i <= lungime_cod-1; i++) {
        if (copie_rad->left == NULL && copie_rad->right == NULL) {
            // am gasit nodul care era transmis prin frecventa
            fprintf(g, "%s ", copie_rad->un_satelit.nume);
            // resetam radacina pentru a o lua de la capat
            copie_rad = radacina;
        }
        if (codf[i] == '0') {
            copie_rad = copie_rad->left;
        }
        if (codf[i] == '1') {
            copie_rad = copie_rad->right;
        }
    }
    // daca cumva am gasit un satelit, dar stringul codif
    // s-a terminat si am iesit din for
    if (copie_rad->left == NULL && copie_rad->right == NULL)
        fprintf(g, "%s ", copie_rad->un_satelit.nume);
}

NodArbore cautare_nod_arbore(NodArbore radacina, char* nume) {
    if (radacina == NULL)
        // nu exista nodul asta in arbore
        return NULL;
    if (strcmp(radacina->un_satelit.nume, nume) == 0) {
         // am gasit nodul pe care trebuie
         // sa l leg de radacina
        return radacina;
    }
    // prima data o iau pe partea stanga si daca nu gasesc
    // merg pe partea dreapta a arborelui
    if (cautare_nod_arbore(radacina->left, nume) != NULL) {
        return cautare_nod_arbore(radacina->left, nume);
    }
    return cautare_nod_arbore(radacina->right, nume);
}

NodArbore cautare_arbori_mmulti(NodArbore rad_multi, char* nume) {
    // am radacina subarb multi
    if (rad_multi == NULL) {
        // nu e nodul in arb
        return NULL;
    }
    // incep sa caut
    for (int i = 0; i <= rad_multi->nr_copii_multi-1; i++) {
        if (strcmp(nume, rad_multi->copii_multicai[i]->un_satelit.nume) == 0)
            return rad_multi->copii_multicai[i];
        // daca nu e cel cautat apel direct cu el ca noua rad
        if (cautare_arbori_mmulti(rad_multi->copii_multicai[i], nume))
            return cautare_arbori_mmulti(rad_multi->copii_multicai[i], nume);
    }
    return NULL;
}

void creare_arbore_multi(NodArbore radacina_multi, FILE* f) {
    char nume_parinte[250], nume_copil[250];
    int nr_copii, nr_parinmti;
    // printf("introduceti cati paritnti: ");
    fscanf(f, "%d", &nr_parinmti);
    for (int i = 0; i <= nr_parinmti-1; i++) {
        // acum am un parinte
        // printf("Introdu numele parintelui: ");
        fscanf(f, "%s", nume_parinte);
        // caut parintele in tot arborele
        NodArbore parinte = NULL;

        if (strcmp(nume_parinte, radacina_multi->un_satelit.nume) == 0) {
            // adaug la radacina copii
            parinte = radacina_multi;
        } else {
            // caut sa vad ce nod trebuie sa devina parinte
            parinte = cautare_arbori_mmulti(radacina_multi, nume_parinte);
        }

        // printf("Cati copii are %s: ", nume_parinte);
        fscanf(f, "%d", &nr_copii);
        // aloc pe vector cati copiii am de citit
        parinte->nr_copii_multi = nr_copii;
        parinte->copii_multicai = malloc(sizeof(NodArbore) * nr_copii);

        for (int i = 0; i < nr_copii; i++) {
            // pentru fiecare copil aloc memorie
            // il citesc de la tastatura
            // il bag in vectorul de copii
            parinte->copii_multicai[i] = malloc(sizeof(struct nod_arbore));
            // citesc datele
            // printf("Frecv copil #%d: ", i + 1);
            fscanf(f, "%d", &parinte->copii_multicai[i]->un_satelit.frecv);
            // printf("Nume copil #%d: ", i + 1);
            fscanf(f, "%s", nume_copil);
            snprintf(parinte->copii_multicai[i]->un_satelit.nume,
            MAX_NAME_LENGHT, "%s", nume_copil);
            // fac legaturi
            parinte->copii_multicai[i]->left =
            parinte->copii_multicai[i]->right = NULL;
            parinte->copii_multicai[i]->nr_copii_multi = 0;
            parinte->copii_multicai[i]->copii_multicai = NULL;
            parinte->copii_multicai[i]->parinte = parinte;
        }
    }
}

void facere_cod(NodArbore nod_plecare, NodArbore radacina, FILE* g) {
    // merg dupa parinti pana ajung la radacina
    // vad pe unde am luat-o
    if (nod_plecare == radacina)
        // am terminat, plec acasa
        return;
    if (nod_plecare->parinte->left == nod_plecare) {
        // am ajuns pe 0 la nodul asta
        facere_cod(nod_plecare->parinte, radacina, g);
        // cand ma intorc afisez pentru a genera corect codul
        fprintf(g, "0");
    }
    if (nod_plecare->parinte->right == nod_plecare) {
        // am ajuns pe 1 la nodul parinte
        facere_cod(nod_plecare->parinte, radacina, g);
        fprintf(g, "1");
    }
}

NodArbore gasire_parinte_comun(char* nume, char* nume1, NodArbore radacina) {
    NodArbore satelit = cautare_nod_arbore(radacina, nume);
    NodArbore satelit1 = cautare_nod_arbore(radacina, nume1);
    // daca nu gasesc vreun nod ma intorc
    if (satelit == NULL || satelit1 == NULL)
        return NULL;
    // marchez stramosii primului nod
    NodArbore stramosi[20];
    int lungime = 0;
    // parcurg sa vad toti stramosii primului nod
    // pana la radacina
    while (satelit) {
        stramosi[lungime++] = satelit;
        satelit = satelit->parinte;
    }
    // merg cu celalalt pe parinti si vad unde se intalnesc
    while (satelit1) {
        for (int i = 0; i < lungime; i++) {
            if (satelit1 == stramosi[i]) {
                return satelit1;
            }
        }
        satelit1 = satelit1->parinte;
    }
    // nu exista parinte comun
    return NULL;
}

int drum_noduri(char* nume, char* nume1, NodArbore radacina,
    NodArbore* lista_rad_multi, int nr_subarb) {
    int dist = 0;
    NodArbore satelit = cautare_nod_arbore(radacina, nume);
    if (satelit == NULL && nr_subarb != 0) {
        // primul nod care are numele cautat l am scos
        for (int i = 0; i <= nr_subarb - 1 && !satelit; i++) {
            satelit = cautare_arbori_mmulti(lista_rad_multi[i], nume);
        }
    }
    NodArbore satelit1 = cautare_nod_arbore(radacina, nume1);
    if (satelit1 == NULL && nr_subarb != 0) {
        // primul nod care are numele cautat l am scos
        for (int i = 0; i <= nr_subarb-1 && !satelit1; i++) {
            satelit1 = cautare_arbori_mmulti(lista_rad_multi[i], nume1);
        }
    }
    // daca nu gasesc vreun nod ma intorc
    if (satelit == NULL || satelit1 == NULL)
        return dist;
    // marchez stramosii primului nod
    NodArbore stramosi[100];
    int lungime = 0;
    // parcurg sa vad toti stramosii primului nod
    // pana la radacina
    while (satelit) {
        stramosi[lungime++] = satelit;
        satelit = satelit->parinte;
    }
    // merg cu celalalt pe parinti si vad unde se intalnesc
    int gata = 1;
    while (satelit1 && gata) {
        for (int i = 0; i <= lungime-1; i++) {
            if (satelit1 == stramosi[i]) {
                // adaug toate drumurile de la satel1 pana la parinte
                dist = dist + i;
                gata = 0;
            }
        }
        dist = dist + 1;
        satelit1 = satelit1->parinte;
    }
    // returnez drumul
    // scad pentru ca imi mai aduna unu inainte
    // sa iasa din for
    dist--;
    return dist;
}

void free_morman(coada_prior* h) {
    free(h->elem_arbore);
    h->elem_arbore = NULL;
    free(h);
    h = NULL;
}

void free_arbore(NodArbore nod) {
    if (nod == NULL) {
        return;
    }
    if (nod->nr_copii_multi != 0 && nod->copii_multicai != NULL) {
        // am de sters arbore multicai
        for (int i = 0; i < nod->nr_copii_multi; ++i) {
            // mai intai nodul efectiv
            free_arbore(nod->copii_multicai[i]);
        }
        // apoi tot vectorul de noduri
        free(nod->copii_multicai);
    }
    free_arbore(nod->left);
    free_arbore(nod->right);
    free(nod);
}
