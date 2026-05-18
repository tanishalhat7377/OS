#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n, tq;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[20], bt[20], rem[20], wt[20] = {0}, tat[20], ct[20];
    int rt[20], firstExec[20];

    cout << "Enter Arrival Time:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << ": ";
        cin >> at[i];
    }

    cout << "Enter Burst Time:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << ": ";
        cin >> bt[i];
        rem[i] = bt[i];
        firstExec[i] = -1; 
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    int time = 0;

    // For Gantt Chart
    int ganttP[100], ganttT[100];
    int gIndex = 0;

    cout << "\nExecution:\n";
    cout << "Time\tProcess\tOriginalBT\tRemainingBT\n";
    cout << "------------------------------------------------\n";

    while(true) {
        bool done = true;
        bool found = false;

        for(int i = 0; i < n; i++) {
            if(rem[i] > 0 && at[i] <= time) {
                found = true;
                done = false;

                // Record first execution time
                if(firstExec[i] == -1) {
                    firstExec[i] = time;
                }

                cout << time << "\tP" << i+1 << "\t" << bt[i] << "\t\t";

                ganttP[gIndex] = i;
                ganttT[gIndex] = time;
                gIndex++;

                if(rem[i] > tq) {
                    rem[i] -= tq;
                    time += tq;
                } else {
                    time += rem[i];
                    rem[i] = 0;
                    ct[i] = time;
                }

                cout << rem[i] << endl;
            }
        }

        if(!found) {
            time++;
        }

        if(done) break;
    }

    ganttT[gIndex] = time; // last time mark

    // Calculate TAT, WT, RT
    for(int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        rt[i] = firstExec[i] - at[i];
    }

    // Gantt Chart
    cout << "\nGantt Chart:\n";

    int width = 6; 

    cout << " ";
    for(int i = 0; i < gIndex; i++) {
        cout << "------";
    }
    cout << endl;

    cout << "|";
    for(int i = 0; i < gIndex; i++) {
        cout << setw(width-1) << ("P" + to_string(ganttP[i]+1)) << "|";
    }
    cout << endl;

    cout << " ";
    for(int i = 0; i < gIndex; i++) {
        cout << "------";
    }
    cout << endl;

    cout << setw(1) << ganttT[0];
    for(int i = 1; i <= gIndex; i++) {
        cout << setw(width) << ganttT[i];
    }
    cout << endl;

    // Final Table
    cout << "\n\nFinal Result Table:\n";
    cout << "----------------------------------------\n";
    cout << "Process\tAT\tBT\tCT\tTAT\tWT\tRT\n";

    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\t"
             << rt[i] << endl;
    }

    return 0;
}