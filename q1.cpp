#include <iostream>
#include <string>
using namespace std;

struct Patient {
    string name;
    int urgency;
    int arrival;
};

int comparisons = 0;

void printRange(Patient a[], int l, int r) {
    cout << "[";
    for (int i = l; i <= r; i++) {
        cout << a[i].name << "(" << a[i].urgency << ")";
        if (i < r) cout << ", ";
    }
    cout << "]";
}

bool goesFirst(const Patient& x, const Patient& y) {
    comparisons++;
    if (x.urgency != y.urgency) return x.urgency > y.urgency;
    return x.arrival <= y.arrival;
}

void joinParts(Patient a[], Patient tmp[], int l, int mid, int r) {
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (goesFirst(a[i], a[j])) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int x = l; x <= r; x++) a[x] = tmp[x];
}

void mergeSort(Patient a[], Patient tmp[], int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cout << "Cut:  Left = ";
    printRange(a, l, mid);
    cout << "  Right = ";
    printRange(a, mid + 1, r);
    cout << endl;
    mergeSort(a, tmp, l, mid);
    mergeSort(a, tmp, mid + 1, r);
    joinParts(a, tmp, l, mid, r);
    cout << "Join: ";
    printRange(a, l, r);
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of patients: ";
    cin >> n;
    Patient* a = new Patient[n];
    Patient* tmp = new Patient[n];
    for (int i = 0; i < n; i++) {
        cout << "Patient " << i + 1 << " (name urgency arrival): ";
        cin >> a[i].name >> a[i].urgency >> a[i].arrival;
    }
    cout << endl;
    mergeSort(a, tmp, 0, n - 1);
    cout << "\nTotal comparisons: " << comparisons << endl;
    cout << "Final list:\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << ". " << a[i].name << " urgency=" << a[i].urgency
             << " arrival=" << a[i].arrival << endl;
    cout << "First to see the doctor: " << a[0].name << endl;
    delete[] a;
    delete[] tmp;
    return 0;
}
