#include <iostream>
#include <vector>
using namespace std;
const int NMAX = 2e4;
int main(){
    vector <int> v;
    for( int i = 0; i < NMAX; i++ )
        v.push_back(NMAX - i);
}