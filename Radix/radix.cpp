#include <bits/stdc++.h>
using namespace std;
void counting_sort(vector<int>& a, int exp ){
    vector <int> cf[10];
    for( auto x : a )
        cf[(x/exp) % 10].push_back(x);
    
    int idx = 0;
    for( int i = 0; i < 10; i++ )
        for( auto x : cf[i] )
            a[idx++] = x;

}
void radix_sort(vector<int>& a) {
    if( a.empty() )
        return;
    int maxi = *max_element( a.begin(), a.end() );
    for( int exp = 1; maxi / exp; exp *= 10 )
        counting_sort(a, exp);
}
void custom_sort(vector<int>& a) {
    vector<int> negs, pos;
    for( auto x : a ){
        if( x < 0 )
            negs.push_back(-x); 
        else 
            pos.push_back(x);
    }

    radix_sort(pos);
    radix_sort(negs);
    reverse(negs.begin(), negs.end());

    int idx = 0;
    for( auto x : negs ) 
        a[idx++] = -x;
    for( auto x : pos )  
        a[idx++] = x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    custom_sort(a);
    for( auto x : a )
        cout << x << " ";
    return 0;
}