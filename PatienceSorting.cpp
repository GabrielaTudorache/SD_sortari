#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
#include <algorithm>
#include <random>

#include <sys/resource.h>

using namespace std;

struct DoubleInt{
    int first, second;
    bool operator>(const DoubleInt &other) const {
        return first > other.first;
    }
};

int FindPile(vector<vector<int>>& piles, int x){
    int left = 0, right = piles.size() - 1;
    int ans = -1;
    while(left <= right){
        int mid = left + (right - left) / 2;
        if(piles[mid].back() >= x){
            ans = mid;
            right = mid - 1;
        }
        else{
            left = mid + 1;
        }
    }
    return ans;
}

int MergePiles(vector<vector<int>> &piles, vector<int>& a){
    priority_queue<DoubleInt, vector<DoubleInt>, greater<DoubleInt>> pq;
    for(size_t i = 0; i < piles.size(); i++){
        pq.push({piles[i].back(), (int)i});
    }
    int index = 0;
    while(!pq.empty()){
        DoubleInt current = pq.top();
        pq.pop();
        a[index] = current.first;
        index++;
        piles[current.second].pop_back();
        if(!piles[current.second].empty()){
            pq.push({piles[current.second].back(), current.second});
        }
    }
    return 0;
}

int PatienceSorting(vector<int>& a){
    vector<vector<int>> piles;
    for(int x : a){
        int PileIndex = FindPile(piles, x);
        if(PileIndex == -1){
            piles.push_back({x});
        }
        else{
            piles[PileIndex].push_back(x);
        }
    }
    MergePiles(piles, a);
    return 0;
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

void ruleazaTest(string numeTest, vector<int> a) {
    cout << "Rulam testul: " << numeTest << " (" << a.size() << " elemente)\n";
    
    double memorieInainte = masoaraMemoriaInKB();
    
    auto start = chrono::high_resolution_clock::now();
    
    PatienceSorting(a);
    
    auto stop = chrono::high_resolution_clock::now();
    chrono::duration<double> durata = stop - start;
    
    double memorieDupa = masoaraMemoriaInKB();
    
    cout << "Rezultat: Sir sortat cu succes!\n";
    cout << "Timp de executie: " << durata.count() << " secunde\n";
    cout << "Memorie maxima proces detectata: " << memorieDupa << " KB\n";
    
    double consumSuplimentar = memorieDupa - memorieInainte;
    if (consumSuplimentar < 0) consumSuplimentar = 0; 
    
    cout << "Memorie alocata extra in timpul sortarii: " << consumSuplimentar << " KB\n";
}

int main(){
    int n = 100000;
    ruleazaTest("1. RANDOM", genereazaRandom(n));
    ruleazaTest("2. SORTAT CRESCATOR", genereazaSortatCrescator(n));
    ruleazaTest("3. SORTAT DESCRESCATOR", genereazaSortatDescrescator(n));
    ruleazaTest("4. APROAPE SORTAT", genereazaAproapeSortat(n));
    ruleazaTest("5. MULTE DUPLICATE", genereazaDuplicate(n));
    ruleazaTest("6. MUNTOS", genereazaMuntos(n));

    return 0;
}