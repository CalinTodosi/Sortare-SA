#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>

using namespace std;

ofstream fout("output.txt");

///              BubbleSort
///
void bubbleSort(int v[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(v[j] > v[j + 1]) {
                int aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}
///              SelectionSort
///
void selectionSort(int v[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int min = i;
        for(int j = i + 1; j < n; j++) {
            if(v[j] < v[min]) {
                min = j;
            }
        }
        int aux = v[i];
        v[i] = v[min];
        v[min] = aux;
    }
}
///              InsertionSort
///
void insertionSort(int v[], int n) {
    for(int i = 1; i < n; i++) {
        int x = v[i];
        int j = i - 1;
        while(j >= 0 && v[j] > x) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;
    }
}
///              QuickSort
///
void quickSort(int v[], int st, int dr) {
    int i = st, j = dr;
    int pivot = v[(st + dr) / 2];

    while(i <= j) {
        while(v[i] < pivot) {
            i++;
        }
        while(v[j] > pivot) {
            j--;
        }
        if(i <= j) {
            int aux = v[i];
            v[i] = v[j];
            v[j] = aux;
            i++;
            j--;
        }
    }

    if(st < j) {
        quickSort(v, st, j);
    }
    if(i < dr) {
        quickSort(v, i, dr);
    }
}

///              MergeSort
///
void interclasare(int v[], int st, int mij, int dr) {
    int i = st;
    int j = mij + 1;
    int k = 0;
    int *aux = new int[dr - st + 1];

    while(i <= mij && j <= dr) {
        if(v[i] < v[j]) {
            aux[k] = v[i];
            i++;
        } else {
            aux[k] = v[j];
            j++;
        }
        k++;
    }
    while(i <= mij) {
        aux[k] = v[i];
        i++;
        k++;
    }
    while(j <= dr) {
        aux[k] = v[j];
        j++;
        k++;
    }
    for(i = st, k = 0; i <= dr; i++, k++) {
        v[i] = aux[k];
    }

    delete[] aux;
}

void mergeSort(int v[], int st, int dr) {
    if(st < dr) {
        int mij = (st + dr) / 2;
        mergeSort(v, st, mij);
        mergeSort(v, mij + 1, dr);
        interclasare(v, st, mij, dr);
    }
}
///              RadixSort
///
void radix_sort(int v[], int n) {
    int max = v[0];
    for(int i = 1; i < n; i++) {
        if(v[i] > max) {
            max = v[i];
        }
    }

    int *output = new int[n];

    for(int exp = 1; max / exp > 0; exp *= 10) {
        int count[10] = {0};

        for(int i = 0; i < n; i++) {
            count[(v[i] / exp) % 10]++;
        }

        for(int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }

        for(int i = n - 1; i >= 0; i--) {
            output[count[(v[i] / exp) % 10] - 1] = v[i];
            count[(v[i] / exp) % 10]--;
        }

        for(int i = 0; i < n; i++) {
            v[i] = output[i];
        }
    }

    delete[] output;
}

void copiere(int v[], int copie[], int n) {
    for(int i = 0; i < n; i++) {
        copie[i] = v[i];
    }
}

///              Generare date
///
void generareAleator(int v[], int n) {
    for(int i = 0; i < n; i++) {
        v[i] = rand() % 100000;
    }
}

void generareSortat(int v[], int n) {
    for(int i = 0; i < n; i++) {
        v[i] = i;
    }
}

void generareInversSortat(int v[], int n) {
    for(int i = 0; i < n; i++) {
        v[i] = n - i;
    }
}

void generarePlat(int v[], int n) {
    for(int i = 0; i < n; i++) {
        v[i] = rand() % 5;
    }
}

void generareDate(int v[], int n, int tip) {
    if(tip == 1) {
        generareAleator(v, n);
    }
    else if(tip == 2) {
        generareSortat(v, n);
    }
    else if(tip == 3) {
        generareInversSortat(v, n);
    }
    else if(tip == 4) {
        generarePlat(v, n);
    }
}

const char* numeTipDate(int tip) {
    if(tip == 1) return "Aleator";
    if(tip == 2) return "Sortat";
    if(tip == 3) return "Invers sortat";
    if(tip == 4) return "Plat";
    return "Necunoscut";
}

///              Rulare sortari
///
double ruleazaBubble(int v[], int n, int copie[]) {
    copiere(v, copie, n);
    clock_t start = clock();
    bubbleSort(copie, n);
    clock_t stop = clock();
    return (double)(stop - start) / CLOCKS_PER_SEC;
}

double ruleazaSelection(int v[], int n, int copie[]) {
    copiere(v, copie, n);
    clock_t start = clock();
    selectionSort(copie, n);
    clock_t stop = clock();
    return (double)(stop - start) / CLOCKS_PER_SEC;
}

double ruleazaInsertion(int v[], int n, int copie[]) {
    copiere(v, copie, n);
    clock_t start = clock();
    insertionSort(copie, n);
    clock_t stop = clock();
    return (double)(stop - start) / CLOCKS_PER_SEC;
}

double ruleazaQuick(int v[], int n, int copie[]) {
    copiere(v, copie, n);
    clock_t start = clock();
    quickSort(copie, 0, n - 1);
    clock_t stop = clock();
    return (double)(stop - start) / CLOCKS_PER_SEC;
}

double ruleazaMerge(int v[], int n, int copie[]) {
    copiere(v, copie, n);
    clock_t start = clock();
    mergeSort(copie, 0, n - 1);
    clock_t stop = clock();
    return (double)(stop - start) / CLOCKS_PER_SEC;
}

double ruleazaRadix(int v[], int n, int copie[]) {
    copiere(v, copie, n);
    clock_t start = clock();
    radix_sort(copie, n);
    clock_t stop = clock();
    return (double)(stop - start) / CLOCKS_PER_SEC;
}

///              Experiment automat
///
void experiment() {
    int dimensiuni[] = {10, 20, 50, 100, 1000, 10000};
    int nrDim = 6;

    fout << "REZULTATE EXPERIMENT\n";
    fout << "====================\n\n";

    for(int t = 1; t <= 4; t++) {
        fout << "TIP DATE: " << numeTipDate(t) << "\n";
        fout << "------------------------------\n";

        for(int d = 0; d < nrDim; d++) {
            int n = dimensiuni[d];

            int *v = new int[n];
            int *copie = new int[n];

            generareDate(v, n, t);

            fout << "Numar elemente: " << n << "\n";

            double timp;

            timp = ruleazaBubble(v, n, copie);
            fout << "Bubble Sort: " << timp << " secunde\n";

            timp = ruleazaSelection(v, n, copie);
            fout << "Selection Sort: " << timp << " secunde\n";

            timp = ruleazaInsertion(v, n, copie);
            fout << "Insertion Sort: " << timp << " secunde\n";

            timp = ruleazaQuick(v, n, copie);
            fout << "Quick Sort: " << timp << " secunde\n";

            timp = ruleazaMerge(v, n, copie);
            fout << "Merge Sort: " << timp << " secunde\n";

            timp = ruleazaRadix(v, n, copie);
            fout << "Radix Sort: " << timp << " secunde\n";

            fout << "\n";

            delete[] v;
            delete[] copie;
        }

        fout << "\n";
    }

    fout.flush();
}

///              Main
///
int main() {
    srand((unsigned)time(0));

    int n;
    cout << "Inserati cate numere sa fie sortate:\n";

    while(!(cin >> n)) {
        cout << "Numar invalid. Reincercati:\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    int *v = new int[n];
    int *copie = new int[n];

    int tipDate;
    cout << "\nAlegeti tipul datelor:\n";
    cout << "1. Aleator\n";
    cout << "2. Sortat\n";
    cout << "3. Invers sortat\n";
    cout << "4. Plat\n";
    cin >> tipDate;

    generareDate(v, n, tipDate);

    double timpuri[6] = {0, 0, 0, 0, 0, 0};
    bool rulat[6] = {false, false, false, false, false, false};

    int optiune;
    do {
        cout << "\n-----MENIU-----\n";
        cout << "1. Bubble Sort\n";
        cout << "2. Selection Sort\n";
        cout << "3. Insertion Sort\n";
        cout << "4. Quick Sort\n";
        cout << "5. Merge Sort\n";
        cout << "6. Radix Sort\n";
        cout << "------------------\n";
        cout << "7. Toate Sortarile\n";
        cout << "8. Export rezultate curente\n";
        cout << "9. Experiment automat complet\n";
        cout << "0. Iesire\n\n";
        cout << "introduceti optiunea:\n";
        cin >> optiune;

        switch(optiune) {
            case 1:
                timpuri[0] = ruleazaBubble(v, n, copie);
                rulat[0] = true;
                cout << "Bubble Sort: " << timpuri[0] << "\n";
                break;

            case 2:
                timpuri[1] = ruleazaSelection(v, n, copie);
                rulat[1] = true;
                cout << "Selection Sort: " << timpuri[1] << "\n";
                break;

            case 3:
                timpuri[2] = ruleazaInsertion(v, n, copie);
                rulat[2] = true;
                cout << "Insertion Sort: " << timpuri[2] << "\n";
                break;

            case 4:
                timpuri[3] = ruleazaQuick(v, n, copie);
                rulat[3] = true;
                cout << "Quick Sort: " << timpuri[3] << "\n";
                break;

            case 5:
                timpuri[4] = ruleazaMerge(v, n, copie);
                rulat[4] = true;
                cout << "Merge Sort: " << timpuri[4] << "\n";
                break;

            case 6:
                timpuri[5] = ruleazaRadix(v, n, copie);
                rulat[5] = true;
                cout << "Radix Sort: " << timpuri[5] << "\n";
                break;

            case 7:
                timpuri[0] = ruleazaBubble(v, n, copie);
                rulat[0] = true;
                cout << "Bubble Sort: " << timpuri[0] << "\n";

                timpuri[1] = ruleazaSelection(v, n, copie);
                rulat[1] = true;
                cout << "Selection Sort: " << timpuri[1] << "\n";

                timpuri[2] = ruleazaInsertion(v, n, copie);
                rulat[2] = true;
                cout << "Insertion Sort: " << timpuri[2] << "\n";

                timpuri[3] = ruleazaQuick(v, n, copie);
                rulat[3] = true;
                cout << "Quick Sort: " << timpuri[3] << "\n";

                timpuri[4] = ruleazaMerge(v, n, copie);
                rulat[4] = true;
                cout << "Merge Sort: " << timpuri[4] << "\n";

                timpuri[5] = ruleazaRadix(v, n, copie);
                rulat[5] = true;
                cout << "Radix Sort: " << timpuri[5] << "\n";
                break;

            case 8:
                fout << "REZULTATE CURENTE\n";
                fout << "=================\n";
                fout << "Numar elemente folosite: " << n << "\n";
                fout << "Tip date: " << numeTipDate(tipDate) << "\n\n";

                if(rulat[0]) {
                    fout << "Bubble Sort: " << timpuri[0] << " secunde\n";
                }
                if(rulat[1]) {
                    fout << "Selection Sort: " << timpuri[1] << " secunde\n";
                }
                if(rulat[2]) {
                    fout << "Insertion Sort: " << timpuri[2] << " secunde\n";
                }
                if(rulat[3]) {
                    fout << "Quick Sort: " << timpuri[3] << " secunde\n";
                }
                if(rulat[4]) {
                    fout << "Merge Sort: " << timpuri[4] << " secunde\n";
                }
                if(rulat[5]) {
                    fout << "Radix Sort: " << timpuri[5] << " secunde\n";
                }

                fout << "\nObservatie:\n";
                fout << "Quick Sort, Merge Sort si Radix Sort sunt in general mai rapide pe liste mari.\n";
                fout << "Bubble Sort, Selection Sort si Insertion Sort sunt mai lente pe liste mari.\n\n";

                fout.flush();
                cout << "Rezultatele au fost scrise in output.txt\n";
                break;

            case 9:
                experiment();
                cout << "Experimentul complet a fost scris in output.txt\n";
                break;

            case 0:
                break;

            default:
                cout << "Optiune invalida\n";
        }

    } while(optiune != 0);

    delete[] v;
    delete[] copie;

    return 0;
}