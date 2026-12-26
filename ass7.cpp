#include <iostream>
using namespace std;

void findCombinations(int coins[], int n, int sum,
                      int index, int current[], int size, int &count)
{
    if (sum == 0)
    {
        count++;
        cout << "{ ";
        for (int i = 0; i < size; i++)
            cout << current[i] << " ";
        cout << "}" << endl;
        return;
    }

    for (int i = index; i < n; i++)
    {
        if (coins[i] <= sum)
        {
            current[size] = coins[i];
            findCombinations(coins, n, sum - coins[i], i, current, size + 1, count);
        }
    }
}

int main()
{
    int n;
    cout << "Enter number of coin types: ";
    cin >> n;

    int coins[n];
    cout << "Enter coin values: ";
    for (int i = 0; i < n; i++)
        cin >> coins[i];

    int target;
    cout << "Enter target sum: ";
    cin >> target;

    int current[100];
    int count = 0;

    cout << "\nArray: { ";
    for (int i = 0; i < n; i++)
        cout << coins[i] << " ";
    cout << "}, Sum: " << target << endl;

    cout << "Possible combinations:" << endl;
    findCombinations(coins, n, target, 0, current, 0, count);

    cout << "Total number of ways = " << count << endl;

    return 0;
}
