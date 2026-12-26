#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[20]; // assuming max 20 elements
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int totalSubsets = 1 << n; // 2^n subsets
    int distinctSubsets[1 << 20][20]; // store subsets
    int subsetSizes[1 << 20];         // store sizes
    int distinctCount = 0;

    for (int mask = 0; mask < totalSubsets; mask++) {
        int subset[20];
        int subsetSize = 0;

        for (int j = 0; j < n; j++) {
            if (mask & (1 << j)) {
                subset[subsetSize++] = arr[j];
            }
        }

        // sort subset to normalize order
        sort(subset, subset + subsetSize);

        // check if already stored
        bool isDistinct = true;
        for (int k = 0; k < distinctCount; k++) {
            if (subsetSizes[k] != subsetSize) continue;

            bool same = true;
            for (int j = 0; j < subsetSize; j++) {
                if (distinctSubsets[k][j] != subset[j]) {
                    same = false;
                    break;
                }
            }
            if (same) {
                isDistinct = false;
                break;
            }
        }

        // store if distinct
        if (isDistinct) {
            subsetSizes[distinctCount] = subsetSize;
            for (int j = 0; j < subsetSize; j++)
                distinctSubsets[distinctCount][j] = subset[j];
            distinctCount++;
        }
    }

    cout << "\nDistinct subsets are:\n";
    for (int i = 0; i < distinctCount; i++) {
        cout << "{ ";
        for (int j = 0; j < subsetSizes[i]; j++) {
            cout << distinctSubsets[i][j] << " ";
        }
        cout << "}\n";
    }

    return 0;
}
