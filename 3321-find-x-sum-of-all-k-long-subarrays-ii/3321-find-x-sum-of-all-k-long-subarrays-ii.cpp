#include <bits/stdc++.h>
using namespace std;

struct Cmp {
    // sort by freq desc, then value desc
    bool operator()(const pair<int,int>& a, const pair<int,int>& b) const {
        if (a.second != b.second) return a.second > b.second;
        return a.first > b.first;
    }
};

class Solution {
public:
    vector<long long> findXSum(vector<int>& nums, int k, int x) {
        int n = nums.size();
        vector<long long> ans;
        if (k > n) return ans;

        unordered_map<int,int> freq;
        set<pair<int,int>, Cmp> top;   // best x elements (value, freq)
        set<pair<int,int>, Cmp> rest;  // the rest
        long long sumTop = 0;

        auto rebalance_after_insert_or_remove = [&](int xlimit) {
            // fill top until it has min(xlimit, distinct)
            while ((int)top.size() < xlimit && !rest.empty()) {
                auto it = rest.begin();
                sumTop += 1LL * it->first * it->second;
                top.insert(*it);
                rest.erase(it);
            }
            // possibly swap best of rest with worst of top
            if (!rest.empty() && !top.empty()) {
                auto bestRest = *rest.begin();
                auto worstTopIt = prev(top.end());
                auto worstTop = *worstTopIt;
                // if bestRest is better than worstTop, swap them
                Cmp cmp;
                if (cmp(bestRest, worstTop)) {
                    rest.erase(rest.begin());
                    top.erase(worstTopIt);
                    sumTop += 1LL * bestRest.first * bestRest.second;
                    sumTop -= 1LL * worstTop.first * worstTop.second;
                    top.insert(bestRest);
                    rest.insert(worstTop);
                }
            }
        };

        auto addVal = [&](int val) {
            int oldF = freq[val];
            int newF = ++freq[val];

            if (oldF > 0) {
                pair<int,int> oldP = {val, oldF};
                // remove the old pair from whichever set it is in
                auto itTop = top.find(oldP);
                if (itTop != top.end()) {
                    sumTop -= 1LL * itTop->first * itTop->second;
                    top.erase(itTop);
                } else {
                    auto itRest = rest.find(oldP);
                    if (itRest != rest.end()) rest.erase(itRest);
                }
            }
            // insert updated pair into rest, then rebalance
            rest.insert({val, newF});
            rebalance_after_insert_or_remove(x);
        };

        auto removeVal = [&](int val) {
            int oldF = freq[val];
            int newF = --freq[val]; // maybe zero

            pair<int,int> oldP = {val, oldF};
            // remove old pair from whichever set
            auto itTop = top.find(oldP);
            if (itTop != top.end()) {
                sumTop -= 1LL * itTop->first * itTop->second;
                top.erase(itTop);
            } else {
                auto itRest = rest.find(oldP);
                if (itRest != rest.end()) rest.erase(itRest);
            }

            if (newF > 0) {
                rest.insert({val, newF});
            }
            rebalance_after_insert_or_remove(x);
        };

        // build first window
        for (int i = 0; i < k; ++i) addVal(nums[i]);
        ans.push_back(sumTop);

        // slide
        for (int i = k; i < n; ++i) {
            removeVal(nums[i - k]);
            addVal(nums[i]);
            ans.push_back(sumTop);
        }
        return ans;
    }
};
