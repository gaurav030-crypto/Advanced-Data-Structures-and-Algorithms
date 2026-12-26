#include <iostream>
using namespace std;
int main() {
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;
    int* a = new int[n];
    cout << "Enter the elements (0s and 1s): ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    cout << "Original array: ";
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;
    int left = 0;
    int right = n - 1;
    while (left < right) {

        while (left < right && a[left] == 1)
            left++;

        while (left < right && a[right] == 0)
            right--;

        if (left < right) {
            int temp = a[left];
            a[left] = a[right];
            a[right] = temp;

            left++;
            right--;
        }
    }
    cout << "Array with 1s and 0s sorted: ";
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;
    int fzero = n;
    for (int i = 0; i < n; i++) {
        if (a[i] == 0) {
            fzero = i;
            break;
        }
    }
    int count = n - fzero;
    cout << "Number of zeros: " << count << endl;
    delete[] a;
    return 0;
}