#include <iostream>
#include <string>
using namespace std;

struct Player {
    string name;
    int runs;
    int matches;
    int index;
};

int comparisons = 0;
int tieByMatches = 0;

void printRange(Player a[], int l, int r) {
    cout << "[";
    for (int i = l; i <= r; i++) {
        cout << a[i].name << "(" << a[i].runs << "," << a[i].matches << ")";
        if (i < r) cout << ", ";
    }
    cout << "]";
}

bool goesFirst(const Player& x, const Player& y) {
    comparisons++;
    if (x.runs != y.runs) return x.runs > y.runs;
    if (x.matches != y.matches) {
        tieByMatches++;
        return x.matches < y.matches;
    }
    return x.index < y.index;
}

void joinParts(Player a[], Player tmp[], int l, int mid, int r) {
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (goesFirst(a[i], a[j])) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int x = l; x <= r; x++) a[x] = tmp[x];
}

void mergeSort(Player a[], Player tmp[], int l, int r) {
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
    cout << "Enter number of players: ";
    cin >> n;
    Player* a = new Player[n];
    Player* tmp = new Player[n];
    for (int i = 0; i < n; i++) {
        cout << "Player " << i + 1 << " (name runs matches): ";
        cin >> a[i].name >> a[i].runs >> a[i].matches;
        a[i].index = i;
    }
    cout << endl;
    mergeSort(a, tmp, 0, n - 1);
    cout << "\nTotal comparisons: " << comparisons << endl;
    cout << "Final ranking:\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << ". " << a[i].name << " runs=" << a[i].runs
             << " matches=" << a[i].matches << endl;
    cout << "Ties decided by matches played: " << tieByMatches << endl;
    delete[] a;
    delete[] tmp;
    return 0;
}
