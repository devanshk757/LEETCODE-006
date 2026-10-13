#include <bits/stdc++.h>
using namespace std;

struct DSU {
    int n;
    vector<int> p;
    DSU(int n): n(n), p(n+1) { for(int i=1;i<=n;i++) p[i]=i; }
    int find(int a){ return p[a]==a? a : p[a]=find(p[a]); }
    void unite(int a,int b){
        a = find(a); b = find(b);
        if(a==b) return;
        p[b]=a;
    }
};

class Solution {
public:
    vector<int> processQueries(int c, vector<vector<int>>& connections, vector<vector<int>>& queries) {
        DSU dsu(c);
        for(auto &e : connections) dsu.unite(e[0], e[1]);

        unordered_map<int, set<int>> online;
        for(int i=1;i<=c;i++) online[dsu.find(i)].insert(i);

        vector<bool> isOnline(c+1, true);
        vector<int> ans;

        for(auto &q : queries){
            int type = q[0], x = q[1];
            int r = dsu.find(x);

            if(type == 1){ // maintenance check
                if(isOnline[x]) ans.push_back(x);
                else if(online[r].empty()) ans.push_back(-1);
                else ans.push_back(*online[r].begin());
            }
            else if(type == 2){ // go offline
                if(isOnline[x]){
                    isOnline[x] = false;
                    online[r].erase(x);
                }
            }
        }
        return ans;
    }
};
