#include <iostream>
using namespace std;

void subsetSumAll(int arr[], int n, int sum, int subset[], int subsetSize) {
    if (sum == 0) {
        cout << "{ ";
        for (int i = 0; i < subsetSize; i++)
            cout << subset[i] << " ";
        cout << "}" << endl;
        return;
    }

    if (n == 0) return;

    // Include current element if it does not exceed sum
    if (arr[n - 1] <= sum) {
        subset[subsetSize] = arr[n - 1];
        subsetSumAll(arr, n - 1, sum - arr[n - 1], subset, subsetSize + 1);
    }

    // Exclude current element
    subsetSumAll(arr, n - 1, sum, subset, subsetSize);
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    int sum;
    cout << "Enter target sum: ";
    cin >> sum;

    int subset[n];

    cout << "\nSubsets with sum " << sum << " are:" << endl;
    subsetSumAll(arr, n, sum, subset, 0);

    return 0;
}
