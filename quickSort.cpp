#include <bits/stdc++.h>
using namespace std;

// alegem primul element ca pivot
int partitionare(vector<int>& a, int st, int dr) {
    int pivot = a[st];
    int poz = st + 1;

    for (int i = st + 1; i <= dr; i++) {
        if (a[i] < pivot) {
            swap(a[poz], a[i]);
            poz++;
        }
    }

    swap(a[st], a[poz - 1]);
    return poz - 1;
}

void quicksort(vector<int>& a, int st, int dr) {
    if (st >= dr)
        return;

    int pivot = partitionare(a, st, dr);
    quicksort(a, st, pivot - 1);
    quicksort(a, pivot + 1, dr);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    quicksort(a, 0, n - 1);

    assert(is_sorted(a.begin(), a.end()));
    return 0;
}
