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
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int row = 0, col = 0;
        while (row < matrix.size() && matrix[row][0] <= target) {
            row++;
        }
        if (row == 0) {
            return false;
        }
        row--;
        while (col < matrix[row].size() && matrix[row][col] < target) {
            col++;
        }
        if (col == matrix[row].size() || matrix[row][col] > target) {
            return false;
        }
        return true;
    }
};