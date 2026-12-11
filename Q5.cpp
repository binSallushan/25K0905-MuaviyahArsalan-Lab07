#include <iostream>
using namespace std;

int swaps = 0;
int skipped = 0;

void doSwap(int a[], int i, int j) {
    if (i != j) {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
        swaps++;
    }
}

int partition(int a[], int l, int r) {
    int pivot = a[l];
    int i = l;
    for (int j = l + 1; j <= r; j++) {
        if (a[j] > pivot) {
            i++;
            doSwap(a, i, j);
        }
    }
    doSwap(a, l, i);
    return i;
}

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

void quickSort(int a[], int n, int l, int r, int K) {
    if (l >= r) return;
    int p = partition(a, l, r);
    printArray(a, n);
    cout << "Reference placed at position " << p << " (marks " << a[p] << ")\n";
    if (l <= p - 1) quickSort(a, n, l, p - 1, K);
    if (p + 1 <= r) {
        if (p + 1 > K - 1) skipped++;
        else quickSort(a, n, p + 1, r, K);
    }
}

int main() {
    int n, K;
    cout << "Enter number of students: ";
    cin >> n;
    int* a = new int[n];
    cout << "Enter marks: ";
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << "Enter K: ";
    cin >> K;
    if (K < 1 || K > n) {
        cout << "Invalid K" << endl;
        delete[] a;
        return 0;
    }

    quickSort(a, n, 0, n - 1, K);

    cout << "\nTotal swaps: " << swaps << endl;
    cout << "Top " << K << " marks: ";
    for (int i = 0; i < K; i++) cout << a[i] << " ";
    cout << endl;
    cout << "Groups skipped: " << skipped << endl;
    delete[] a;
    return 0;
}
