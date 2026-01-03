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
    vector<int> asteroidCollision(vector<int>& asteroids) {
        deque<int> pos;
        vector<int> ans;
        for (int n: asteroids) {
            if (n > 0) {
                pos.push_back(n);
            } else {
                while (!pos.empty() && abs(pos.back()) < abs(n)) {
                    pos.pop_back();
                }
                if (pos.empty()) {
                    ans.push_back(n);
                    continue;
                }
                if (abs(pos.back()) == abs(n)) {
                    pos.pop_back();
                }
            }
        }
        while (!pos.empty()) {
            ans.push_back(pos.front());
            pos.pop_front();
        }
        return ans;
    }
};