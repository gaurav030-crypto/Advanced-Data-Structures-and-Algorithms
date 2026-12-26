#include <iostream>
using namespace std;

bool canFinishInTime(int task[], int n, int D, int maxCapacity)
{
    int daysNeeded = 1;
    int currentDayWork = 0;

    for (int i = 0; i < n; i++)
    {
        if (currentDayWork + task[i] > maxCapacity)
        {
            daysNeeded++;
            currentDayWork = task[i];
        }
        else
        {
            currentDayWork += task[i];
        }
    }

    return daysNeeded <= D;
}

int minWorkPerDay(int task[], int n, int D)
{
    int maxWork = task[0];
    int totalWork = 0;

    for (int i = 0; i < n; i++)
    {
        if (task[i] > maxWork)
            maxWork = task[i];

        totalWork += task[i];
    }

    int low = maxWork;
    int high = totalWork;
    int minCapacity = high;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (canFinishInTime(task, n, D, mid))
        {
            minCapacity = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return minCapacity;
}

int main()
{
    int n, D;

    cout << "Enter number of tasks: ";
    cin >> n;

    int task[100];

    cout << "Enter task workload:\n";
    for (int i = 0; i < n; i++)
        cin >> task[i];

    cout << "Enter number of days: ";
    cin >> D;

    cout << "Minimum work to be done per day: "
         << minWorkPerDay(task, n, D);

    return 0;
}