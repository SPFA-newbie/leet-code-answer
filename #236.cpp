/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

#define GET_DEP(x) (info.find((x))->second.dep)
#define GET_ANCE(x,a) (info.find((x))->second.ance[(a)])

struct NodeInfo {
    int dep;
    TreeNode* ance[21];
    NodeInfo(int _dep): dep(_dep) {
        memset(ance, 0, sizeof(ance));
    }
};

class Solution {
public:
    unordered_map<TreeNode*, NodeInfo> info;
    void GetInfo(TreeNode* node, TreeNode* fa, int dep) {
        if (node == nullptr) {
            return;
        }
        NodeInfo now = NodeInfo(dep);
        int pos = 1;
        now.ance[0] = fa;
        while (now.ance[pos-1] != nullptr) {
            now.ance[pos] = GET_ANCE(now.ance[pos-1], pos - 1);
            pos++;
        }
        info.insert(make_pair(node, std::move(now)));
        GetInfo(node->left, node, dep + 1);
        GetInfo(node->right, node, dep + 1);
    }
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        info.clear();
        GetInfo(root, nullptr, 0);
        if (GET_DEP(p) < GET_DEP(q)) {
            TreeNode* tmp = p;
            p = q, q = tmp;
        }
        int pos = 20;
        while (GET_DEP(p) != GET_DEP(q)) {
            TreeNode* ance = GET_ANCE(p, pos);
            while (ance == nullptr || GET_DEP(ance) < GET_DEP(q)) {
                pos--;
                if (pos < 0) {
                    ance = p;
                    break;
                }
                ance = GET_ANCE(p, pos);
            }
            p = ance;
        }
        while (q != p) {
            pos = 20;
            TreeNode* anceP = GET_ANCE(p, pos);
            TreeNode* anceQ = GET_ANCE(q, pos);
            while (anceP == nullptr || anceP == anceQ) {
                pos--;
                if (pos < 0) {
                    break;
                }
                anceP = GET_ANCE(p, pos);
                anceQ = GET_ANCE(q, pos);
            }
            p = anceP;
            q = anceQ;
        }
        return q;
    }
};