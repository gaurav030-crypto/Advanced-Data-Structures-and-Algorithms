
#include <iostream>
#include <string>
using namespace std;

int main()
{
    int n;

    cout << "Enter number of locations (max 10): ";
    cin >> n;

    if (n < 2 || n > 10)
    {
        cout << "Please enter locations between 2 and 10.";
        return 0;
    }

    string location[10];
    int distance[10][10];
    bool visited[10] = {false};

    // Enter location names
    cout << "\nEnter location names:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Location " << i << ": ";
        cin >> ws;
        getline(cin, location[i]);
    }

    // Enter distance matrix
    cout << "\nEnter distance matrix in kilometres:\n";
    cout << "Enter " << n << " numbers in each row.\n\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> distance[i][j];
        }
    }

    int current = 0;
    int totalDistance = 0;

    visited[current] = true;

    cout << "\n===== DELIVERY ROUTE =====\n";
    cout << "Starting Location: " << location[current] << endl;

    // Select nearest unvisited location
    for (int count = 1; count < n; count++)
    {
        int nearest = -1;
        int minimumDistance = 999999;

        for (int j = 0; j < n; j++)
        {
            if (!visited[j] &&
                distance[current][j] < minimumDistance)
            {
                minimumDistance = distance[current][j];
                nearest = j;
            }
        }

        if (nearest == -1)
        {
            cout << "No reachable location found.\n";
            return 0;
        }

        cout << "\nFrom " << location[current]
             << ", go to " << location[nearest]
             << " (" << minimumDistance << " km)" << endl;

        visited[nearest] = true;
        totalDistance += minimumDistance;
        current = nearest;
    }

    // Return to starting location
    cout << "\nReturn from " << location[current]
         << " to " << location[0]
         << " (" << distance[current][0] << " km)" << endl;

    totalDistance += distance[current][0];

    cout << "\n===== FINAL SUMMARY =====\n";
    cout << "Complete Route: ";

    cout << location[0];

    current = 0;

    // Display route again using greedy choices
    bool shown[10] = {false};
    shown[0] = true;

    for (int count = 1; count < n; count++)
    {
        int nearest = -1;
        int minimumDistance = 999999;

        for (int j = 0; j < n; j++)
        {
            if (!shown[j] &&
                distance[current][j] < minimumDistance)
            {
                minimumDistance = distance[current][j];
                nearest = j;
            }
        }

        if (nearest == -1)
            break;

        cout << " -> " << location[nearest];

        shown[nearest] = true;
        current = nearest;
    }

    cout << " -> " << location[0] << endl;

    cout << "Total Distance: " << totalDistance << " km" << endl;

    return 0;
}
