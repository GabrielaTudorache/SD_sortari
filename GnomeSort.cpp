#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>

#include <sys/resource.h>

using namespace std;

void GnomeSort(vector<int> &a){
    int size = a.size(), index = 0;
    while(index < size){
        if(index == 0){
            index++;
        }
        else if(a[index] >= a[index - 1]){
            index++;
        }
        else{
            swap(a[index], a[index - 1]);
            index--;
        }
    }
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
    uniform_int_distribution<> dis(1, 100000);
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
    GnomeSort(a);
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
    int n = 30000; 
    
    ruleazaTest(genereazaRandom(n));
    ruleazaTest(genereazaSortatCrescator(n));
    ruleazaTest(genereazaSortatDescrescator(n));
    ruleazaTest(genereazaAproapeSortat(n));
    ruleazaTest(genereazaDuplicate(n));
    ruleazaTest(genereazaMuntos(n));

    return 0;
}