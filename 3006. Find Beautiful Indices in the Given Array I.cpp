#include<bits/stdc++.h>
using namespace std;    

class Solution {
public:
    // Computes the prefix function (lps array) for KMP
    vector<int> computeLPS(const string &pattern) {
        int n = pattern.size();
        vector<int> lps(n, 0);
        int len = 0;
        for(int i = 1; i < n; ++i) {
            while(len > 0 && pattern[i] != pattern[len])
                len = lps[len - 1];
            if(pattern[i] == pattern[len])
                ++len;
            lps[i] = len;
        }
        return lps;
    }

    // Returns the starting indices of all occurrences of pattern in text
    vector<int> KMP(const string &text, const string &pattern) {
        vector<int> lps = computeLPS(pattern);
        vector<int> result;
        int j = 0;
        for(int i = 0; i < text.size(); ++i) {
            while(j > 0 && text[i] != pattern[j])
                j = lps[j - 1];
            if(text[i] == pattern[j])
                ++j;
            if(j == pattern.size()) {
                result.push_back(i - j + 1);
                j = lps[j - 1];
            }
        }
        return result;
    }
    vector<int> beautifulIndices(string s, string a, string b, int k) {
        vector<int> ans;
        vector<int> a_ocurences = KMP(s, a);
        vector<int> b_ocurences = KMP(s, b);

        for (int idx_a : a_ocurences) {
            for (int idx_b : b_ocurences) {
                if (abs(idx_a - idx_b) <= k) {
                    ans.push_back(idx_a);
                    break; 
                }
                if (idx_b > idx_a + k) break; 
            }
        }
        return ans;
    }
};

/*int main(){
    Solution sol;
    string s,a,b;
    int k;
    vector<int> indices;
    indices=sol.beautifulIndices(s,a,b,k);
    for(auto indice:indices){
        cout<<indice;
    }
}*/