#include <iostream>
using namespace std;

// Function to display allocation
void printAllocation(int process[], int allocation[], int originalBlock[], int currentBlock[], int n) {
    cout << "\nProcess No.\tProcess Size\tBlock Size\tUsed\tRemaining\n";

    for (int i = 0; i < n; i++) {
        cout << i + 1 << "\t\t" << process[i] << "\t\t";

        if (allocation[i] != -1) {
            int b = allocation[i];
            cout << originalBlock[b] << "\t\t";   // Original block size
            cout << process[i] << "\t";           // Used memory
            cout << currentBlock[b];              // Remaining memory
        } else {
            cout << "Not Allocated\t-\t-";
        }
        cout << endl;
    }
}

// First Fit
void firstFit(int block[], int originalBlock[], int m, int process[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (block[j] >= process[i]) {
                allocation[i] = j;
                block[j] -= process[i];
                break;
            }
        }
    }

    cout << "\n--- First Fit ---";
    printAllocation(process, allocation, originalBlock, block, n);
}

// Best Fit
void bestFit(int block[], int originalBlock[], int m, int process[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        int bestIndex = -1;
        for (int j = 0; j < m; j++) {
            if (block[j] >= process[i]) {
                if (bestIndex == -1 || block[j] < block[bestIndex])
                    bestIndex = j;
            }
        }

        if (bestIndex != -1) {
            allocation[i] = bestIndex;
            block[bestIndex] -= process[i];
        }
    }

    cout << "\n--- Best Fit ---";
    printAllocation(process, allocation, originalBlock, block, n);
}

// Worst Fit
void worstFit(int block[], int originalBlock[], int m, int process[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        int worstIndex = -1;
        for (int j = 0; j < m; j++) {
            if (block[j] >= process[i]) {
                if (worstIndex == -1 || block[j] > block[worstIndex])
                    worstIndex = j;
            }
        }

        if (worstIndex != -1) {
            allocation[i] = worstIndex;
            block[worstIndex] -= process[i];
        }
    }

    cout << "\n--- Worst Fit ---";
    printAllocation(process, allocation, originalBlock, block, n);
}

// Next Fit
void nextFit(int block[], int originalBlock[], int m, int process[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    int lastIndex = 0;

    for (int i = 0; i < n; i++) {
        int count = 0;

        while (count < m) {
            if (block[lastIndex] >= process[i]) {
                allocation[i] = lastIndex;
                block[lastIndex] -= process[i];
                break;
            }

            lastIndex = (lastIndex + 1) % m;
            count++;
        }
    }

    cout << "\n--- Next Fit ---";
    printAllocation(process, allocation, originalBlock, block, n);
}

int main() {
    int m, n;

    cout << "Enter number of memory blocks: ";
    cin >> m;
    int block[m];

    cout << "Enter sizes of blocks:\n";
    for (int i = 0; i < m; i++) {
        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> n;
    int process[n];

    cout << "Enter sizes of processes:\n";
    for (int i = 0; i < n; i++) {
        cin >> process[i];
    }

    // Store original block sizes
    int originalBlock[m];
    for (int i = 0; i < m; i++) {
        originalBlock[i] = block[i];
    }

    // Copy arrays for each method
    int block1[m], block2[m], block3[m], block4[m];

    for (int i = 0; i < m; i++) {
        block1[i] = block[i];
        block2[i] = block[i];
        block3[i] = block[i];
        block4[i] = block[i];
    }

    firstFit(block1, originalBlock, m, process, n);
    bestFit(block2, originalBlock, m, process, n);
    worstFit(block3, originalBlock, m, process, n);
    nextFit(block4, originalBlock, m, process, n);

    return 0;
}