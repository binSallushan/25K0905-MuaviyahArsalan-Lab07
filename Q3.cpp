#include <iostream>
#include <vector>
using namespace std;

void printBoxes(vector<int> boxes[]) {
    for (int b = 0; b < 10; b++) {
        cout << "Box " << b << ": ";
        for (size_t i = 0; i < boxes[b].size(); i++) cout << boxes[b][i] << " ";
        cout << endl;
    }
}

void printList(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of codes: ";
    cin >> n;
    int* a = new int[n];
    cout << "Enter codes: ";
    for (int i = 0; i < n; i++) cin >> a[i];

    int maxCode = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > maxCode) maxCode = a[i];

    int rounds = 0;
    for (int t = maxCode; t > 0; t /= 10) rounds++;
    cout << "Largest code: " << maxCode << ", rounds needed: " << rounds << endl;

    int exp = 1;
    for (int round = 1; round <= rounds; round++) {
        vector<int> boxes[10];
        for (int i = 0; i < n; i++)
            boxes[(a[i] / exp) % 10].push_back(a[i]);

        cout << "\nRound " << round << ":\n";
        printBoxes(boxes);

        int k = 0;
        for (int b = 0; b <= 9; b++)
            for (size_t i = 0; i < boxes[b].size(); i++)
                a[k++] = boxes[b][i];

        cout << "List: ";
        printList(a, n);
        exp *= 10;
    }

    cout << "\nFinal sorted list: ";
    printList(a, n);

    cout << "Repeated codes: ";
    bool any = false;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && a[j] == a[i]) j++;
        if (j - i > 1) {
            cout << a[i] << "(x" << j - i << ") ";
            any = true;
        }
        i = j;
    }
    if (!any) cout << "None";
    cout << endl;
    delete[] a;
    return 0;
}
