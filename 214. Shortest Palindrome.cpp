#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    size_t modifiedcomputeZ(string s,size_t size) {
        //intuition find the biggest encounter
        //the postion - the begining after the & 
        //that all the letter that are missing
        size_t n = size*2+1;//checkear si es x2 o no
        size_t mayor=0;
        s+='$';
        vector<int> Z(n, 0);
        int L = 0, R = 0;
        for (int i = 1; i < n; ++i) {
            //insertar al final de s
            if (i <= R)
                Z[i] = min(R - i + 1, Z[i - L]);
            while (i + Z[i] < n && s[Z[i]] == s[i + Z[i]])
                ++Z[i];
            if (i + Z[i] - 1 > R) {
                L = i;
                R = i + Z[i] - 1;
            }
            //chekear si z==size
            if(Z[i]==size)return -1;
            if(i-1<n/2)s.push_back(s[size-i]);
            //if(i-1<n/2)s+=s[size-i];
            else{
                if(Z[i]==Z.size()-i && Z[i]>=Z[mayor])mayor=i;
            }

            //buscar la coincidencia mas grande
            //pensar que hacer cuando no hay coincidencia mas grande, proablemente
            //supone que toda la palabra tiene que insertarse
        }
        return mayor;
        //"ababb babbaba$ababb abbbaba"
        //ababbabbbab abb abbbaba 
        //ababbbabbaba
        //"ababbabbba b abbbabbaba"

       
    }
    string shortestPalindrome(string s) {
        if (s.empty()) return s; 
        size_t n = s.size();
        size_t mayor = modifiedcomputeZ(s,n);
        if (mayor == -1) return s;
        string new_part="";
        size_t min = s.size() - (mayor - s.size());
        for(int i=n-1;i>min;--i){
            new_part+=s[i];
        }

        return new_part+s;
    }
};



/*int main(){
    
    Solution sol;
    string solution = sol.shortestPalindrome("abcd");
    cout<<solution;
    
}*/

/*best solution
class Solution {
    public:
    string shortestPalindrome(string s) {
        int n = s.size();
        int p = 31, mod = 1e9 + 7;

        int i = 0;
        long long prefix = 0, suffix = 0, pow = 1;
        int long_palin = 0;

        while (i < n) {
            prefix = (prefix * p + (s[i] - 'a' + 1) + mod) % mod;
            suffix = (suffix + (s[i] - 'a' + 1) * pow + mod) % mod;
            pow = (pow * p + mod) % mod;
            if (prefix == suffix) long_palin = i + 1;
            i++;
        }

        string s1 = s.substr(long_palin);
        reverse(s1.begin(), s1.end());
        return s1 + s;
    }
                                            
};*/