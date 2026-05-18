#include <iostream>
using namespace std;

int main() {
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int allocation[n][m], request[n][m], available[m];

    cout << "\nEnter Allocation Matrix:\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            cin >> allocation[i][j];
        }
    }

    cout << "\nEnter Request Matrix:\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            cin >> request[i][j];
        }
    }

    cout << "\nEnter Available Resources:\n";
    for(int i = 0; i < m; i++) {
        cin >> available[i];
    }

    bool finish[n] = {false};
    int safeSeq[n];   
    int index = 0;

    int work[m];
    for(int i = 0; i < m; i++) {
        work[i] = available[i];
    }

    bool found;
    do {
        found = false;

        for(int i = 0; i < n; i++) {
            if(!finish[i]) {
                bool canExecute = true;

                for(int j = 0; j < m; j++) {
                    if(request[i][j] > work[j]) {
                        canExecute = false;
                        break;
                    }
                }

                if(canExecute) {
                    for(int j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                    }
                    finish[i] = true;
                    safeSeq[index++] = i;  
                    found = true;

                    cout << "Process P" << i << " executed\n";
                }
            }
        }

    } while(found);

    // Check deadlock
    bool deadlock = false;
    for(int i = 0; i < n; i++) {
        if(!finish[i]) {
            deadlock = true;
            cout << "Process P" << i << " is in deadlock\n";
        }
    }

    if(!deadlock) {
        cout << "\nNo Deadlock detected\n";

        cout << "Safe Sequence: ";
        for(int i = 0; i < n; i++) {
            cout << "P" << safeSeq[i] << " ";
        }
        cout << endl;
    }

    return 0;
}