#include <iostream>
#include <vector>
#include <limits>
using namespace std;
const int NMAX = 1e7;
int main(){
    vector<int> worst;
    int MMAX = numeric_limits<int>::max();
    for(int i = 1; i <= NMAX/2; i++ ){
        worst.push_back(MMAX - i);   // 9-digit positives
        worst.push_back(-(MMAX - i)); // 9-digit negatives
        MMAX--;
    }
}