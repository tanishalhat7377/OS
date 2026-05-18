#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int at[20], bt[20], wt[20], tat[20];

    cout << "Enter Arrival Time:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << ": ";
        cin >> at[i];
    }

    cout << "Enter Burst Time:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << ": ";
        cin >> bt[i];
    }

    // Sort by Arrival Time (simple method)
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(at[i] > at[j]) {
                int temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;
            }
        }
    }

    int time = 0;

    for(int i = 0; i < n; i++) {
        if(time < at[i]) {
            time = at[i]; 
        }

        wt[i] = time - at[i];
        time = time + bt[i];
        tat[i] = wt[i] + bt[i];
    }

    cout << "\nProcess\tAT\tBT\tWT\tTAT\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << "\t" << at[i] << "\t" << bt[i]
             << "\t" << wt[i] << "\t" << tat[i] << endl;
    }

    return 0;
}