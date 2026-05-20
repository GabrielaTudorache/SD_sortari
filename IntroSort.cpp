#include <iostream>
#include <cmath>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>

#include <sys/resource.h>

using namespace std;

void InsertionSort(vector<int> &a, int left, int right){
    for(int i = left + 1; i <= right; i++){
        int key = a[i];
        int j = i - 1;
        while(j >= left && a[j] > key){
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int partition(vector<int> &a, int left, int right){
    int pivot = a[left + (right - left) / 2];
    int i = left - 1, j = right + 1;
    while(true){
        do { i++; } while(a[i] < pivot);
        do { j--; } while(a[j] > pivot);
        if(i >= j){
            return j;
        }
        swap(a[i], a[j]);
    } 
}

void SiftDown(vector<int> &a, int n, int i, int offset){
    int index = i, left = 2 * i + 1, right = 2 * i + 2;
    if(left < n && a[offset + left] > a[offset + index]){
        index = left;
    }
    if(right < n && a[offset + right] > a[offset + index]){
        index = right;
    }
    if(index != i){
        swap(a[offset + i], a[offset + index]);
        SiftDown(a, n, index, offset);
    }
}

void CreateHeap(vector<int> &a, int left, int right){
    int n = right - left + 1;
    for(int i = n / 2 - 1; i >= 0; i--){
        SiftDown(a, n, i, left);
    }
}

void HeapSort(vector<int> &a, int left, int right){
    CreateHeap(a, left, right);
    vector<int> new_vector; 
    int counter = 0, n = right - left + 1, current_size = n;
    for(int i = 0; i < n; i++){
        new_vector.push_back(a[left]);
        a[left] = a[left + current_size - 1];
        current_size--;
        if(current_size > 0){
            SiftDown(a, current_size, 0, left);
        }
    }
    for(int i = 0; i < n; i++){
        a[right - i] = new_vector[i];
    }
}

void IntroSortRecursive(vector<int> &a, int left, int right, int limit){
    if(right - left <= 16){
        InsertionSort(a, left, right);
    }
    else if(limit == 0){
        HeapSort(a, left, right);
    }
    else{
        int p = partition(a, left, right);
        IntroSortRecursive(a, left, p, limit - 1);
        IntroSortRecursive(a, p + 1, right, limit - 1);
    }
}

void IntroSort(vector<int> &a){
    int limit = 2 * log2(a.size());
    IntroSortRecursive(a, 0, a.size() - 1, limit);
}

double masoaraMemoriaInKB() {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
        return (double)usage.ru_maxrss / 1024.0;
    }
    return 0.0;
}

vector<int> genereazaRandom(int n) {
    vector<int> a(n);
    mt19937 gen(42);
    uniform_int_distribution<> dis(1, 1000000);
    for(int i = 0; i < n; i++) { a[i] = dis(gen); }
    return a;
}

vector<int> genereazaSortatCrescator(int n) {
    vector<int> a(n);
    for(int i = 0; i < n; i++) { a[i] = i; }
    return a;
}

vector<int> genereazaSortatDescrescator(int n) {
    vector<int> a(n);
    for(int i = 0; i < n; i++) { a[i] = n - i; }
    return a;
}

vector<int> genereazaAproapeSortat(int n) {
    vector<int> a = genereazaSortatCrescator(n);
    mt19937 gen(42);
    int schimbari = n / 50;
    for(int i = 0; i < schimbari; i++) {
        int idx1 = gen() % n;
        int idx2 = gen() % n;
        swap(a[idx1], a[idx2]);
    }
    return a;
}

vector<int> genereazaDuplicate(int n) {
    vector<int> a(n);
    mt19937 gen(42);
    uniform_int_distribution<> dis(1, 5);
    for(int i = 0; i < n; i++) { a[i] = dis(gen); }
    return a;
}

vector<int> genereazaMuntos(int n) {
    vector<int> a(n);
    int mijloc = n / 2;
    for(int i = 0; i < mijloc; i++) { a[i] = i; }
    for(int i = mijloc; i < n; i++) { a[i] = n - i; }
    return a;
}

void ruleazaTest(vector<int> a) {
    double memorieInainte = masoaraMemoriaInKB();
    
    auto start = chrono::high_resolution_clock::now();
    IntroSort(a);
    auto stop = chrono::high_resolution_clock::now();
    
    chrono::duration<double> durata = stop - start;
    double memorieDupa = masoaraMemoriaInKB();
    
    double consumSuplimentar = memorieDupa - memorieInainte;
    if (consumSuplimentar < 0) consumSuplimentar = 0; 
    
    cout << a.size() << "\n";
    cout << durata.count() << "\n";
    cout << memorieDupa << "\n";
    cout << consumSuplimentar << "\n\n";
}

int main(){
    int n = 1000000; 
    
    ruleazaTest(genereazaRandom(n));
    ruleazaTest(genereazaSortatCrescator(n));
    ruleazaTest(genereazaSortatDescrescator(n));
    ruleazaTest(genereazaAproapeSortat(n));
    ruleazaTest(genereazaDuplicate(n));
    ruleazaTest(genereazaMuntos(n));

    return 0;
}