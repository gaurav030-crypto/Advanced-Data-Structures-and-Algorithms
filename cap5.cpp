
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int n;
int cost[10][10];

bool assigned[10] = {false};

int bestScore = -1000000000;
int bestAssignment[10];
int currentAssignment[10];

string studentName[10];
string projectName[10];

void branchAndBound(int student, int currentScore)
{
    // All students are assigned
    if (student == n)
    {
        if (currentScore > bestScore)
        {
            bestScore = currentScore;

            for (int i = 0; i < n; i++)
            {
                bestAssignment[i] = currentAssignment[i];
            }
        }
        return;
    }

    // Calculate optimistic upper bound
    int bound = currentScore;

    for (int i = student; i < n; i++)
    {
        int maximum = -1000000000;

        for (int j = 0; j < n; j++)
        {
            if (!assigned[j] && cost[i][j] > maximum)
            {
                maximum = cost[i][j];
            }
        }

        if (maximum == -1000000000)
            return;

        bound += maximum;
    }

    // Prune if this branch cannot improve the best score
    if (bound <= bestScore)
        return;

    // Try assigning each available project
    for (int project = 0; project < n; project++)
    {
        if (!assigned[project])
        {
            assigned[project] = true;
            currentAssignment[student] = project;

            branchAndBound(
                student + 1,
                currentScore + cost[student][project]
            );

            // Backtrack
            assigned[project] = false;
        }
    }
}

int main()
{
    cout << "STUDENT PROJECT ASSIGNMENT OPTIMIZER\n";
    cout << "===================================\n";

    cout << "Enter number of students/projects (1-10): ";
    cin >> n;

    if (n < 1 || n > 10)
    {
        cout << "Invalid input! Enter a number between 1 and 10.\n";
        return 0;
    }

    // Input student names
    cout << "\nEnter student names:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Student " << i + 1 << ": ";
        cin >> ws;
        getline(cin, studentName[i]);
    }

    // Input project names
    cout << "\nEnter project names:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Project " << i + 1 << ": ";
        cin >> ws;
        getline(cin, projectName[i]);
    }

    // Input suitability scores
    cout << "\nEnter suitability scores:\n";
    cout << "Each row = student, each column = project.\n";

    for (int i = 0; i < n; i++)
    {
        cout << studentName[i] << ": ";

        for (int j = 0; j < n; j++)
        {
            cin >> cost[i][j];
        }
    }

    branchAndBound(0, 0);

    cout << "\n===== OPTIMAL ASSIGNMENT =====\n";

    for (int i = 0; i < n; i++)
    {
        cout << studentName[i]
             << " -> " << projectName[bestAssignment[i]]
             << " (Suitability Score: "
             << cost[i][bestAssignment[i]] << ")\n";
    }

    cout << "\nMaximum Total Suitability Score: "
         << bestScore << endl;

    return 0;
}
