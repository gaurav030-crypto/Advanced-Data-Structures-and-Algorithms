#include <iostream>
using namespace std;

int main()
{
    int n, maxEnergy;

    cout << "Enter number of appliances: ";
    cin >> n;

    int energy[20];
    int benefit[20];

    cout << "\nEnter energy consumption and benefit:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "\nAppliance " << i + 1 << endl;

        cout << "Energy: ";
        cin >> energy[i];

        cout << "Benefit: ";
        cin >> benefit[i];
    }

    cout << "\nEnter maximum available energy: ";
    cin >> maxEnergy;

    int dp[20][100];

    // Initialize first row
    for (int j = 0; j <= maxEnergy; j++)
    {
        dp[0][j] = 0;
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= maxEnergy; j++)
        {
            if (energy[i - 1] <= j)
            {
                dp[i][j] =
                    max(
                        dp[i - 1][j],
                        benefit[i - 1] +
                        dp[i - 1][j - energy[i - 1]]
                    );
            }
            else
            {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }

    cout << "\nMaximum Energy Benefit: "
         << dp[n][maxEnergy] << endl;

    cout << "\nSelected Appliances:\n";

    int j = maxEnergy;

    for (int i = n; i > 0; i--)
    {
        if (dp[i][j] != dp[i - 1][j])
        {
            cout << "Appliance " << i
                 << " (Energy = "
                 << energy[i - 1]
                 << ", Benefit = "
                 << benefit[i - 1] << ")\n";

            j = j - energy[i - 1];
        }
    }

    return 0;
}