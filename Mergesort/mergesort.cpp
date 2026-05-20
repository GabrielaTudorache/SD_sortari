#include <bits/stdc++.h>
using namespace std;
void interclasare(vector<int>& v, int st1, int dr1, int st2, int dr2){
    int x = 0;
    int st = st1;
    int copie[dr2+1];
    while( st1 <= dr1 && st2 <= dr2 ){
        if ( v[st1] < v[st2] ) 
            copie[x++] = v[st1++];
        else 
            copie[x++] = v[st2++];
    }
    while( st1 <= dr1 ) 
        copie[x++] = v[st1++];

    while( st2 <= dr2 )
        copie[x++] = v[st2++];
    for( int i = 0; i < x; i++ )
      v[st + i] = copie[i];
}
void mergesort(vector<int>& a, int st, int dr) {
    if( st == dr )
        return ;
    int mij=(st + dr)/2;
    mergesort( a, st, mij);
    mergesort( a, mij + 1, dr);
    interclasare( a, st, mij, mij + 1, dr);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    mergesort(a, 1, n);
    return 0;
}