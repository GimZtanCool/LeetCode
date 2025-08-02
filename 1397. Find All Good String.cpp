#include <bits/stdc++.h>
using namespace std;

class Solution {
    static constexpr int MOD = 1e9 + 7;
    int n;
    string s1, s2, evil;
    vector<int> lps;
    vector<vector<vector<vector<int>>>> memo;

    vector<int> computeLPS(const string &pattern) {
        int m = pattern.size();
        vector<int> lps(m, 0);
        int len = 0;
        for (int i = 1; i < m; ++i) {
            while (len > 0 && pattern[i] != pattern[len])
                len = lps[len - 1];
            if (pattern[i] == pattern[len])
                ++len;
            lps[i] = len;
        }
        return lps;
    }

    int dp(int pos, bool tightLow, bool tightHigh, int matched) {
        if (matched == evil.size()) return 0; 
        if (pos == n) return 1; 

        int &res = memo[pos][tightLow][tightHigh][matched];
        if (res != -1) return res;
        res = 0;

        char from = tightLow ? s1[pos] : 'a';
        char to = tightHigh ? s2[pos] : 'z';

        for (char c = from; c <= to; ++c) {
            int nextMatched = matched;
            // KMP transition
            while (nextMatched > 0 && c != evil[nextMatched])
                nextMatched = lps[nextMatched - 1];
            if (c == evil[nextMatched])
                ++nextMatched;

            bool nextTightLow = tightLow && (c == from);
            bool nextTightHigh = tightHigh && (c == to);

            res = (res + dp(pos + 1, nextTightLow, nextTightHigh, nextMatched)) % MOD;
        }
        return res;
    }

public:
    int findGoodStrings(int n_, string s1_, string s2_, string evil_) {
        n = n_;
        s1 = s1_;
        s2 = s2_;
        evil = evil_;
        lps = computeLPS(evil);
        memo.assign(n, vector<vector<vector<int>>>(2, vector<vector<int>>(2, vector<int>(evil.size(), -1))));
        return dp(0, 1, 1, 0);
    }
};

//se uso IA para el uso de memoization table y su entendimiento. 