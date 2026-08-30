# Tema 2 - Arbori Binari, Min-Heap & Arbori Multicai (Satelitul Huffman)

Implementarea conține rezolvarea a 5 task-uri bazate pe construirea și parcurgerea unui arbore de codificare Huffman folosind un Min-Heap, determinarea de căi/codificări, identificarea celui mai apropiat strămoș comun (LCA) și extinderea arhitecturii prin arbori multicai pentru calculul distanțelor între noduri.

---

## 1. Structuri de Date Utilizate

Am definit structurile conform specificației temei:
* **`SatelliteData`**: Conține datele efective ale satelitului (nume, frecvență).
* **`TreeNode`**: Reprezintă un nod din arbore (atât pentru arborele binar, cât și extins pentru cel multicai). Reține datele satelitului, legăturile `left`, `right`, `parent`, precum și un vector alocat dinamic de pointeri către copii (`children`) alături de numărul curent de copii (`num_children`).
* **`MinHeap`**: Structură bazată pe un vector dinamic de noduri, folosită pentru a menține ordinea crescătoare a frecvențelor și a optimiza construirea arborelui.

---

## 2. Implementare pe Task-uri

### Task 1 - Construirea Arborelui Binar (Huffman) folosind Min-Heap
* Am introdus inițial toți sateliții („frunzele”) în vectorul din structura de heap, apelând la fiecare inserare procedura de **cernere în sus** (`heapify-up`) pentru a respecta invariantul de min-heap.
* Am implementat funcția de generare a arborelui binar:
  * Cât timp heap-ul conține mai mult de un element, extrag iterativ cele mai mici două noduri (apelând **cernere în jos** / `heapify-down` după fiecare extracție).
  * Creez un nod părinte comun (cu frecvența egală cu suma frecvențelor celor doi copii și numele obținut prin concatenare), îi setez copiii stânga/dreapta și îl reintroduc în heap.
* Ultimul nod rămas în min-heap devine rădăcina arborelui binar final.
* Pentru afișarea nodurilor pe niveluri am utilizat o funcție recursivă adaptată.

### Task 2 - Decodificare Drum (Căutare Satelit după Cod)
* Am implementat o funcție de parcurgere a arborelui ghidată de șirul binar de codificare:
  * Pentru caracterul `0`, navighez pe ramura stângă (`left`).
  * Pentru caracterul `1`, navighez pe ramura dreaptă (`right`).
* Parcurgerea continuă până la finalul șirului de biți sau până la întâlnirea unui nod frunză, moment în care afișez datele satelitului identificat.

### Task 3 - Codificare Cale (Nod $\to$ Rădăcină)
* **`cautare_nod_arbore`**: Parcurge recursiv arborele binar și identifică nodul căutat pe baza numelui.
* **`facere_cod`**: Plecând de la nodul găsit, urc recursiv prin pointerii de părinte (`parent`) până la rădăcină. La revenirea din apelurile recursive (`unwinding`), afișez `0` dacă nodul curent era copilul stâng al părintelui său, respectiv `1` dacă era copilul drept.

### Task 4 - Cel mai Apropiat Strămoș Comun (LCA)
* Pentru identificarea strămoșului comun al mai multor sateliți, am aplicat algoritmul iterativ: calculez strămoșul comun pentru primii doi, iar apoi actualizez rezultatul comparându-l succesiv cu următorii sateliți din listă.
* **`gasire_parinte_comun`**:
  * Identific nodurile în arbore folosind `cautare_nod_arbore`.
  * Pentru primul satelit, construiesc un vector de strămoși în care salvez toți părinții de pe drumul către rădăcină.
  * Pentru al doilea satelit, parcurg lanțul de părinți către rădăcină și verific la fiecare pas dacă nodul curent se regăsește în vectorul de strămoși al primului nod. Primul nod coincident găsit este returnat direct ca fiind cel mai apropiat strămoș comun (LCA).

### Task 5 - Conectare Subarbori Multicai & Calcul Distanță
* **Creare Arbori Multicai:**
  * Am gestionat un vector alocat dinamic care reține rădăcinile subarborilor multicai.
  * Pentru fiecare subarbore, caut nodul de legătură din arborele binar, îi setez pointerii `left` și `right` pe `NULL` și îi aloc vectorul de copii pentru a reține rădăcina subarborelui multicai.
  * În `creare_arbore_multi`, citesc fiecare părinte, îl localizez în arborele multicai prin căutare recursivă (`cautare_arbori_multi`), îi aloc copiii și refac legăturile de părinte/copil.
* **Calcul Distanță (`drum_noduri`):**
  * Pentru a determina distanța dintre doi sateliți aflați în structură, am extins mecanismul de la LCA: generez vectorul de strămoși pentru primul nod (unde indexul din vector reprezintă distanța parcursă până la fiecare părinte).
  * Urc prin părinții celui de-al doilea nod, incrementând la fiecare pas un contor de distanță.
  * Când întâlnesc primul strămoș comun în vectorul primului nod, adun contorul la indexul corespunzător din vector și returnez distanța totală minimă dintre cele două noduri.

---
