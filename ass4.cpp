#include <iostream>
using namespace std;

class Activity
{
    int start[100], end[100];

public:
    void input(int n)
    {
        cout << "Enter start and end time:\n";
        for (int i = 0; i < n; i++)
            cin >> start[i] >> end[i];
    } 
    void shopSelection(int n, int k)
    {
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (end[i] > end[j])
                {
                    swap(end[i], end[j]);
                    swap(start[i], start[j]);
                }
            }
        }
        int lastEnd[100];
        for (int i = 0; i < k; i++)
            lastEnd[i] = -1;
        int count = 0;
        cout << "\nSelected Shops:\n";
        for (int i = 0; i < n; i++)
        {
            for (int person = 0; person < k; person++)
            {
                if (start[i] >= lastEnd[person])
                {
                    cout << "Person " << person + 1
                         << " -> (" << start[i]
                         << ", " << end[i] << ")\n";

                    lastEnd[person] = end[i];
                    count++;
                    break;
                }
            }
        }
        cout << "\nMaximum Shops Visited = " << count << endl;
    }
};
int main()
{
    Activity a;
    int n, k;
    cout << "Enter number of shops: ";
    cin >> n;
    a.input(n);
    cout << "Enter number of persons: ";
    cin >> k;
    a.shopSelection(n, k);
    return 0;
}