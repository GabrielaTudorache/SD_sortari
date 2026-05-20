#include <bits/stdc++.h>
using namespace std;

void bubbleSort(vector<int>& a) {
    int n = a.size();
    bool ok;
  
    for( int i = 0; i < n - 1; i++ ){
        ok = false;
        for( int j = 0; j < n - i - 1; j++ ){
            if( a[j] > a[j + 1]){
                swap(a[j], a[j + 1]);
                ok = true;
            }
        }
        if( !ok )
            break;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    bubbleSort(a);

    return 0;
}