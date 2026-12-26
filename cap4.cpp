#include <iostream>
using namespace std;

int n;

string employees[10];
string shifts[10];

string schedule[10];

bool isSafe(int employee, string shift)
{
    // Same employee cannot have same shift
    // as previous employee

    if (employee > 0 && schedule[employee - 1] == shift)
    {
        return false;
    }

    return true;
}

bool scheduleShifts(int employee)
{
    // All employees assigned
    if (employee == n)
    {
        return true;
    }

    for (int i = 0; i < n; i++)
    {
        if (isSafe(employee, shifts[i]))
        {
            schedule[employee] = shifts[i];

            // Recursive call
            if (scheduleShifts(employee + 1))
            {
                return true;
            }

            // Backtracking
            schedule[employee] = "";
        }
    }

    return false;
}

int main()
{
    cout << "Enter number of employees: ";
    cin >> n;

    cout << "\nEnter employee names:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> employees[i];
    }

    shifts[0] = "Morning";
    shifts[1] = "Evening";
    shifts[2] = "Night";

    if (scheduleShifts(0))
    {
        cout << "\n--- Employee Shift Schedule ---\n";

        for (int i = 0; i < n; i++)
        {
            cout << employees[i]
                 << " -> "
                 << schedule[i] << endl;
        }
    }
    else
    {
        cout << "\nNo valid schedule found.";
    }

    return 0;
}