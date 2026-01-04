#include<vector>
#include<map>
#include<stack>
#include<queue>
#include<cstring>
#include<string>
#include<algorithm>
#include<unordered_map>
#include<unordered_set>
using namespace std;

class Solution {
public:
    vector<int> uniMap;
    int find(int x) {
        if (uniMap[x] == x) return x;
        uniMap[x] = find(uniMap[x]);
        return uniMap[x];
    }
    void Union(int a, int b) {
        uniMap[find(a)] = find(b);
    }
    int longestConsecutive(vector<int>& nums) {
        int id = 0;
        uniMap.clear();
        unordered_map<int, int> ns;
        for (int n: nums) {
            if (ns.find(n) != ns.end()) {
                continue;
            }
            ns.insert(make_pair(n, id));
            uniMap.push_back(id);
            auto it = ns.find(n + 1);
            if (it != ns.end()) {
                Union(id, it->second);
            }
            it = ns.find(n - 1);
            if (it != ns.end()) {
                Union(id, it->second);
            }
            id++;
        }
        unordered_map<int, int> count;
        for (int i = 0; i < uniMap.size(); i++) {
            int tar = find(i);
            auto it = count.find(tar);
            if (it == count.end()) {
                count.insert(make_pair(tar, 1));
            } else {
                it->second++;
            }
        }
        int ans = 0;
        for (auto it = count.begin(); it != count.end(); it++) {
            if (it->second > ans) {
                ans = it->second;
            }
        }
        return ans;
    }
};