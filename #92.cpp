/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    void reverse(ListNode* node, ListNode* last) {
        if (node->next != nullptr) {
            reverse(node->next, node);
        }
        if (last != nullptr) {
            node->next = last;
        }
    }
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode *lf, *l, *r, *rn;
        lf = nullptr, l = head;
        right -= left;
        left--;
        while (left != 0) {
            left--;
            lf = l;
            l = l->next;
        }
        r = l;
        while (right != 0) {
            right--;
            r = r->next;
        }
        rn = r->next;
        r->next = nullptr;
        reverse(l, nullptr);
        if (lf != nullptr) {
            lf->next = r;
        }
        l->next = rn;
        if (l == head) {
            return r;
        }
        return head;
    }
};