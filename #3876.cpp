class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        bool isEven = true;
        int minn = 1e9 + 1;
        for (auto it = nums1.begin(); it != nums1.end(); it++) {
            if (*it % 2) isEven = false;
            minn = min(minn, *it);
        }
        if (minn % 2) return true;
        return isEven;
    }
};