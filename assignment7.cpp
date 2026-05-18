#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int main()
{
    int n, head, disk_size;

    cout << "Enter disk size: ";
    cin >> disk_size;

    cout << "Enter number of disk requests: ";
    cin >> n;

    vector<int> req(n);

    cout << "Enter disk requests:\n";
    for(int i = 0; i < n; i++)
    {
        cin >> req[i];

        if(req[i] < 0 || req[i] >= disk_size)
        {
            cout << "Invalid request! Must be between 0 and " << disk_size-1 << endl;
            return 0;
        }
    }

    cout << "Enter initial head position: ";
    cin >> head;

    if(head < 0 || head >= disk_size)
    {
        cout << "Invalid head position!" << endl;
        return 0;
    }

    int totalSeek = 0;

    cout << "\nStep\tCurrent\tNext\tSeek Time\n";

    for(int i = 0; i < n; i++)
    {
        int seek = abs(head - req[i]);

        cout << i+1 << "\t" << head << "\t" << req[i] << "\t" << seek << endl;

        totalSeek += seek;
        head = req[i];
    }

    cout << "\nTotal Seek Time: " << totalSeek << endl;

    return 0;
}