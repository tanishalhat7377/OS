#include <iostream> 
#include <vector> 
using namespace std; 
int main() { 
int n, m; 
cout << "Enter number of processes: "; 
cin >> n; 
cout << "Enter number of resource types: "; 
cin >> m; 
vector<vector<int>> allocation(n, vector<int>(m)); 
vector<vector<int>> request(n, vector<int>(m)); 
vector<int> available(m); 
cout << "Enter Allocation Matrix:\n"; 
for (int i = 0; i < n; i++) 
for (int j = 0; j < m; j++) 
cin >> allocation[i][j]; 
cout << "Enter Request Matrix:\n"; 
for (int i = 0; i < n; i++) 
for (int j = 0; j < m; j++) 
cin >> request[i][j]; 
    cout << "Enter Available Resources:\n"; 
    for (int j = 0; j < m; j++) 
        cin >> available[j]; 
 
    vector<bool> finish(n, false); 
    vector<int> work = available; 
    vector<int> safeSeq; 
 
    bool found; 
 
    for (int k = 0; k < n; k++) { 
        found = false; 
 
        for (int i = 0; i < n; i++) { 
            if (!finish[i]) { 
                bool canExecute = true; 
 
                for (int j = 0; j < m; j++) { 
                    if (request[i][j] > work[j]) { 
                        canExecute = false; 
                        break; 
                    } 
                } 
 
                if (canExecute) { 
                    for (int j = 0; j < m; j++) 
                        work[j] += allocation[i][j]; 
 
                    finish[i] = true; 
                    safeSeq.push_back(i); 
                    found = true; 
                } 
            } 
        } 
 
        if (!found) break; 
    } 
 
    // Check deadlock 
    bool deadlock = false; 
 
    for (int i = 0; i < n; i++) { 
        if (!finish[i]) { 
            deadlock = true; 
            break; 
} 
} 
if (deadlock) { 
cout << "\nDeadlock detected!\nProcesses in deadlock: "; 
for (int i = 0; i < n; i++) { 
if (!finish[i]) cout << "P" << i << " "; 
} 
} else { 
cout << "\nNo Deadlock detected.\nSafe sequence: "; 
for (int x : safeSeq) 
cout << "P" << x << " "; 
} 
return 0; 
}