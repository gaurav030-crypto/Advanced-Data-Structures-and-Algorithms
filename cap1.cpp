#include <iostream>
using namespace std;

struct Aircraft
{
    int id;
    int arrivalTime;
};

// Merge two sorted parts
void merge(Aircraft arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Aircraft L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int i = 0; i < n2; i++)
        R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].arrivalTime <= R[j].arrivalTime)
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Divide and Conquer
void mergeSort(Aircraft arr[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

int main()
{
    int n;

    cout << "Enter number of aircraft: ";
    cin >> n;

    Aircraft arr[n];

    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter Aircraft ID: ";
        cin >> arr[i].id;

        cout << "Enter Arrival Time: ";
        cin >> arr[i].arrivalTime;
    }

    mergeSort(arr, 0, n - 1);

    cout << "\n--- Air Traffic Control Schedule ---\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Aircraft " << arr[i].id
             << " -> Arrival Time: "
             << arr[i].arrivalTime << endl;
    }

    return 0;
}
