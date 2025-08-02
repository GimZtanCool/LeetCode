#include<bits/stdc++.h>
using namespace std;

class NumArray {
    vector<int> bit, arr;
    int n;

    int lowbit(int x) { return x & -x; }

    void add(int i, int delta) {
        for (++i; i <= n; i += lowbit(i))
            bit[i] += delta;
    }

    int prefixSum(int i) {
        int res = 0;
        for (++i; i > 0; i -= lowbit(i))
            res += bit[i];
        return res;
    }

public:
    NumArray(vector<int>& nums) {
        n = nums.size();
        arr = nums;
        bit.assign(n + 1, 0);
        for (int i = 0; i < n; ++i)
            add(i, nums[i]);
    }
    
    void update(int index, int val) {
        int delta = val - arr[index];
        arr[index] = val;
        add(index, delta);
    }
    
    int sumRange(int left, int right) {
        return prefixSum(right) - prefixSum(left - 1);
    }
};

/**
 * Your NumArray object will be instantiated and called as such:
 * NumArray* obj = new NumArray(nums);
 * obj->update(index,val);
 * int param_2 = obj->sumRange(left,right);
 */