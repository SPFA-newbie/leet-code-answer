class Solution {
public:
    int numTeams(vector<int>& rating) {
        vector<int> bigger, smaller;
        for (auto it = rating.begin(); it != rating.end(); it++) {
            int l = 0, s = 0;
            for (auto it2 = it + 1; it2 != rating.end(); it2++) {
                if (*it2 > *it) l++;
                    else s++;
            }
            bigger.push_back(l);
            smaller.push_back(s);
        }
        int ans = 0;
        for (int i = 0; i < rating.size(); i++) {
            for (int j = i + 1; j < rating.size(); j++) {
                ans += (rating[i] > rating[j]) ? smaller[j] : bigger[j]; 
            }
        }
        return ans;
    }
};