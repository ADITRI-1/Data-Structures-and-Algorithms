#include <iostream>
#include <vector>
#include <queue>
using namespace std;
vector<int> maxi(vector<int>& heights, int k) {
    priority_queue<pair<int, int>>h;
    vector<int> res;
    for (int i = 0; i < heights.size(); ++i) {
        h.push({heights[i], i});
        while (!h.empty() && h.top().second <= i - k) {
            h.pop();
        }
        if (i >= k - 1) {
            res.push_back(h.top().first);
        }
    }
    return res;
}
int main() {
    int n, k;
    cout << "number of towers: ";
    cin >> n;
    vector<int>hs(n);
    cout << "heights of towers:";
    for (int i = 0; i < n; ++i) {
        cin >> hs[i];
    }
    cout << "window size (k): ";
    cin >> k;
    vector<int> res = maxi(hs, k);
    cout << "Required tallest towers: ";
    for (int val : res) {
        cout << val << " ";
    }
    cout << endl;
    return 0;
}







// Test case 1:

// Input:
// heights = [4, 4, 4, 4, 4]
// k = 2

// Output:
// [4, 4, 4, 4]

// Test case 2:

// Input:
// heights = [1, 2, 3, 4, 5, 6]
// k = 4

// Output:
// [4, 5, 6]