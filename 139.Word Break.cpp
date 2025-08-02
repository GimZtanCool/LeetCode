#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct TrieNode {
        map<char, TrieNode*> children;
        bool isEndOfWord = false;
    };

    TrieNode* root;

    Solution() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            if (current->children.find(ch) == current->children.end()) {
                current->children[ch] = new TrieNode();
            }
            current = current->children[ch];
        }
        current->isEndOfWord = true;
    }

    bool wordBreak(string s, vector<string>& wordDict) {
        for (const string& word : wordDict) {
            insert(word);
        }

        int n = s.length();
        vector<bool> dp(n + 1, false);
        dp[0] = true; 

        for (int i = 0; i < n; ++i) {
            if (!dp[i]) continue; 

            TrieNode* current = root;
            for (int j = i; j < n; ++j) {
                char ch = s[j];
                if (current->children.find(ch) == current->children.end()) {
                    break; 
                }
                current = current->children[ch];
                if (current->isEndOfWord) {
                    dp[j + 1] = true; 
                }
            }
        }

        return dp[n];
    }
};

int main()
{
    Solution solution;
    string s = "applepenapple";
    vector<string> wordDict = {"apple", "pen"};
    bool result = solution.wordBreak(s, wordDict);
    cout << (result ? "true" : "false") << endl;
}