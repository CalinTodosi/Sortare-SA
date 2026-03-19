#include <iostream>
#include <fstream>
#include <ctime>

using namespace std;

ifstream fin("input.txt");
ofstream fout("output.txt");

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

int main() {
    int n;
    cout << "Inserati cate numere sa fie sortate:\n";
    cin >> n;

    if(!fin) {
        cout << "Fisierul input.txt nu a putut fi deschis\n";
        return 0;
    }

    int *v = new int[n];
    for(int i = 0; i < n; i++) {
        fin >> v[i];
    }

    int *copie = new int[n];

    int optiune;
    do {
        cout << "\n1. Bubble Sort\n";
        cout << "2. Insertion Sort\n";
        cout << "3. Selection Sort\n";
        cout << "4. Radix Sort\n";
        cout << "0. Iesire\n";
        cin >> optiune;

        copiere(v, copie, n);

        clock_t start, stop;
        double timp;

        switch(optiune) {
            case 1:
                start = clock();
                bubbleSort(copie, n);
                stop = clock();
                timp = (double)(stop - start) / CLOCKS_PER_SEC;
                cout << timp << "\n";
                break;

            case 2:
                start = clock();
                insertionSort(copie, n);
                stop = clock();
                timp = (double)(stop - start) / CLOCKS_PER_SEC;
                cout << timp << "\n";
                break;

            case 3:
                start = clock();
                selectionSort(copie, n);
                stop = clock();
                timp = (double)(stop - start) / CLOCKS_PER_SEC;
                cout << timp << "\n";
                break;

            case 4:
                start = clock();
                radix_sort(copie, n);
                stop = clock();
                timp = (double)(stop - start) / CLOCKS_PER_SEC;
                cout << timp << "\n";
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