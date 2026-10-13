#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();

        // Step 1: Check if it's even possible (GCD of all > 1 means impossible)
        int overall_gcd = nums[0];
        for (int i = 1; i < n; i++)
            overall_gcd = gcd(overall_gcd, nums[i]);
        if (overall_gcd != 1)
            return -1;

        // Step 2: If we already have ones
        int ones = count(nums.begin(), nums.end(), 1);
        if (ones > 0)
            return n - ones;

        // Step 3: Find smallest subarray with GCD == 1
        int min_len = INT_MAX;
        for (int i = 0; i < n; i++) {
            int g = nums[i];
            for (int j = i; j < n; j++) {
                g = gcd(g, nums[j]);
                if (g == 1) {
                    min_len = min(min_len, j - i + 1);
                    break;
                }
            }
        }

        // Step 4: (min_len - 1) to make one 1, + (n - 1) to make all 1s
        return (min_len - 1) + (n - 1);
    }
};
