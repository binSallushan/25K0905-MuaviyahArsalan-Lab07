#include <iostream>
using namespace std;

int swaps = 0;

void doSwap(int a[], int i, int j) {
    if (i != j) {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
        swaps++;
    }
}

int partition(int a[], int l, int r) {
    int pivot = a[r];
    int i = l - 1;
    for (int j = l; j < r; j++) {
        if (a[j] <= pivot) {
            i++;
            doSwap(a, i, j);
        }
    }
    doSwap(a, i + 1, r);
    return i + 1;
}

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main() {
    int n, K;
    cout << "Enter number of parcels: ";
    cin >> n;
    int* a = new int[n];
    cout << "Enter weights: ";
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << "Enter K: ";
    cin >> K;
    if (K < 1 || K > n) {
        cout << "Invalid K" << endl;
        delete[] a;
        return 0;
    }

    int target = K - 1;
    int skipped = 0;
    int l = 0, r = n - 1;

    while (l < r) {
        int p = partition(a, l, r);
        printArray(a, n);
        cout << "Reference placed at position " << p << " (weight " << a[p] << ")\n";
        if (p == target) break;
        if (target < p) {
            if (p + 1 <= r) skipped++;
            r = p - 1;
        } else {
            if (l <= p - 1) skipped++;
            l = p + 1;
        }
    }

    cout << "\nTotal swaps: " << swaps << endl;
    cout << K << "-th lightest weight: " << a[target] << endl;
    cout << "Groups skipped: " << skipped << endl;
    delete[] a;
    return 0;
}
