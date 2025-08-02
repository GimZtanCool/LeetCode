#include <bits/stdc++.h>
using namespace std;

class BIT {
    vector<int> tree;
    int n;
public:
    BIT(int n): n(n), tree(n+2, 0) {}
    void update(int i, int delta) {
        for (++i; i < tree.size(); i += i & -i)
            tree[i] += delta;
    }
    int query(int i) {
        int res = 0;
        for (++i; i > 0; i -= i & -i)
            res += tree[i];
        return res;
    }
};

class Solution {
public:
    int numTeams(vector<int>& rating) {
        int n = rating.size();
        vector<int> sorted = rating;
        sort(sorted.begin(), sorted.end());
        unordered_map<int, int> compress;
        for (int i = 0; i < n; ++i)
            compress[sorted[i]] = i;
        
        vector<int> leftLess(n), leftGreater(n), rightLess(n), rightGreater(n);

        // Left to right
        BIT bit(n);
        for (int i = 0; i < n; ++i) {
            int idx = compress[rating[i]];
            leftLess[i] = bit.query(idx - 1);
            leftGreater[i] = i - bit.query(idx);
            bit.update(idx, 1);
        }

        // Right to left
        bit = BIT(n);
        for (int i = n - 1; i >= 0; --i) {
            int idx = compress[rating[i]];
            rightLess[i] = bit.query(idx - 1);
            rightGreater[i] = (n - 1 - i) - bit.query(idx);
            bit.update(idx, 1);
        }

        int res = 0;
        for (int i = 0; i < n; ++i)
            res += leftLess[i] * rightGreater[i] + leftGreater[i] * rightLess[i];
        return res;
    }
};