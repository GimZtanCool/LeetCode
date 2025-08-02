#include<bits/stdc++.h>
using namespace std;    

class Solution {
public:
    pair<vector<int>, short> computeZmodified(const string &s, int patternLen) {
        
        while(true){
            int n = s.size();
            vector<int> Z(n, 0);
            short L = 0, R = 0;
            short found = -1;
            for (int i = 1; i < n; ++i) {
                if (i <= R)
                    Z[i] = min(R - i + 1, Z[i - L]);
                while (i + Z[i] < n && s[Z[i]] == s[i + Z[i]])
                    ++Z[i];
                if (i + Z[i] - 1 > R) {
                    L = i;
                    R = i + Z[i] - 1;
                }                
                //tenemos que ver si b esta dentro de a
                //si esta dentro se retornar un 0
                if (i > patternLen && Z[i]==patternLen)
                    return {Z,0};
                //se checkea en el caso que b este al final de a y luego al inicio
                short h=Z[i],horiginal=Z[i],contador;
                //h es el indice de la palabra en b 
                //j es el indice de la palabra a desde el inicio de a
                if(i>patternLen && i+Z[i]==n){   
                    //chekear si esta al inicio
                    do{
                        contador=0;
                        for(int j=patternLen+1;j<i;++j){
                            if(s[j]!=s[h]){
                                ////no se encontro b al inicio de a
                                //chekeamos si la siguiente letra es igual a la que estaba iniciando
                                //la palabra b en a
                                if(i>=n-1||(i<n&&s[i]!=s[i+1])){
                                    return {Z,-1};
                                } else break;
                            }else{
                                ++contador;++h;
                            }
                            if(contador==patternLen-horiginal)return {Z,1};
                        }   

                        //si no se encontro la palabra b al inicio de a
                        //y aun sigen habiendo letras iguales a donde inicia b al fina de a
                        //aun hay chance que se encuentre la palabra
                        //se itera otra vez pero apartir de la siguiente letra
                        h=--horiginal;
                        ++i;
                }while(true);
                }
            }

            return {Z, found};
        }
    }

    int repeatedStringMatch(string a, string b) {
        string a_times=a;
        short times=1;
        string concat;
        bool mayor=a.size()>b.size()?1:0;
        if(mayor) concat = b + "$" + a;
        else {
            while(a_times.size()<b.size()){
                a_times+=a;
                ++times;
            }
            concat = b + '$' + a_times;
        }
        auto [z_array,found] = computeZmodified(concat,b.size());
        if (found==-1)return -1;
        if(mayor)return 1+found;
        else return times+found;
    }
};


/*int main(){
    Solution sol;
    string a,b;
    a="aabaa";
    b="aaab";
    int ans = sol.repeatedStringMatch(a,b);
    cout<<ans;
}*/



/* fastest time
class Solution {
public:

    long long MOD=1000000007;

    int helper(string a,string b){
        int p=26;
        long long ah=0;
        long long power=1;
        for(int i=1;i<a.size();i++){
            power=(power*p)%MOD;
        }
        for(int i=0;i<a.size();i++){
            ah=(ah*p+(a[i]-'a'))%MOD;
        }
        long long rh=0;
        for(int i=0;i<a.size();i++){
            rh=(rh*p+(b[i]-'a'))%MOD;
        }
        if(rh==ah) return 1;

        for(int i=a.size();i<b.size();i++){
            rh=(rh-power*(b[i-a.size()]-'a'))%MOD;
            // if(rh<0){
            //     rh+=MOD;
            // }
            rh=(rh*p)%MOD;
            rh=(rh+(b[i]-'a'));
            if(rh==ah){
                return 1;
            }
        }
        return -1;
    }

    int repeatedStringMatch(string a, string b) {
        int count=1;
        string ns=a;
        while(ns.size()<b.size()){
            count++;
            ns+=a;
        }
        if(helper(b,ns)!=-1) return count;
        if(helper(b,ns+a)!=-1) return count+1;
        return -1;
    }
};

Certainly! Here’s a detailed explanation of your code:

Purpose
This code solves the "Repeated String Match" problem:
Given strings a and b, find the minimum number of times you must repeat a so that b is a substring of the repeated string. If impossible, return -1.

How It Works
1. Main Function: repeatedStringMatch
Repeats string a until its length is at least as long as b.
Checks if b is a substring of the repeated a (using the helper function).
If not, repeats a one more time and checks again.
Returns the minimum number of repeats needed, or -1 if not possible.
2. Helper Function: helper
Uses Rabin-Karp rolling hash to check if a is a substring of b.
Computes the hash of a (ah) and the hash of the first window of b (rh).
Slides a window of length a.size() over b, updating the hash efficiently.
If at any point the hashes match, returns 1 (substring found).
If no match is found, returns -1.
Step-by-Step Breakdown
Rolling Hash Details
p = 26: Base for lowercase letters.
MOD = 1e9+7: Large prime to avoid overflow and reduce hash collisions.
power: Precomputed value for removing the leftmost character from the rolling hash.
Hash Calculation
For a, compute its hash (ah).
For b, compute the hash of the first window of length a.size() (rh).
If ah == rh, substring found at the start.
Sliding Window
For each position in b after the first window:
Remove the leftmost character's contribution from the hash.
Multiply by p and add the new character.
If the hash matches ah, substring found.
Why Two Calls to helper?
First, check if b is a substring of the repeated a (just enough repeats to cover b).
If not, repeat a one more time and check again (to handle cases where b overlaps the boundary between repeats).
Example
Suppose a = "abc", b = "cabca":

Repeat a until length ≥ b → "abcabc"
Check if "cabca" is a substring of "abcabc" (not found).
Repeat one more time → "abcabcabc"
Now "cabca" is a substring, so return 3.
Summary Table
Step	         What Happens
Repeat a	     Until length ≥ b
Call helper	    Check if b is substring of repeated a
If not found	Repeat a one more time and check again
Return result	Minimum repeats or -1

In short:
This code uses a Rabin-Karp rolling hash to efficiently check if b is a substring of repeated a, minimizing memory usage and maximizing speed.
*/