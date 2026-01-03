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

struct Node {
    Node* next;
    Node* last;
    int key;
    int val;
    Node() = default;
    Node(int _key, int _val): key(_key), val(_val), next(nullptr), last(nullptr) {}
    Node(int _key, int _val, Node* _last): key(_key), val(_val), next(nullptr), last(_last) {
        last->next = this;
    }
};

class LRUCache {
public:
    unordered_map<int, Node*> mapper;
    Node* head;
    Node* tail;
    int count;
    int cap;
    LRUCache(int capacity) {
        head = new Node();
        tail = nullptr;
        cap = capacity;
        count = 0;
        mapper = unordered_map<int, Node*>();
    }
    
    int get(int key) {
        auto it = mapper.find(key);
        if (it == mapper.end()) {
            return -1;
        }
        Node* now = it->second;
        if (tail == now && tail->last != head) {
            tail = now->last;
        } else if (tail == nullptr) {
            tail = now;
        }
        if (now->next != nullptr) {
            now->next->last = now->last;
        }
        now->last->next = now->next;
        now->next = head->next;
        now->last = head;
        if (head->next != nullptr) {
            head->next->last = now;
        }
        head->next = now;
        return it->second->val;
    }
    
    void put(int key, int value) {
        auto it = mapper.find(key);
        if (it == mapper.end()) {
            Node* now = new Node(key, value);
            mapper.insert(make_pair(key, now));
            count++;
            if (count > cap) {
                count--;
                mapper.erase(mapper.find(tail->key));
                tail = tail->last;
                delete tail->next;
                tail->next = nullptr;
                if (tail == head) {
                    tail = nullptr;
                }
            }
            now->next = head->next;
            now->last = head;
            if (head->next != nullptr) {
                head->next->last = now;
            }
            head->next = now;
            if (tail == nullptr) {
                tail = now;
            }
        } else {
            Node* now = it->second;
            now->val = value;
            if (tail == now && tail->last != head) {
                tail = now->last;
            } else if (tail == nullptr) {
                tail = now;
            }
            if (now->next != nullptr) {
                now->next->last = now->last;
            }
            now->last->next = now->next;
            now->next = head->next;
            now->last = head;
            if (head->next != nullptr) {
                head->next->last = now;
            }
            head->next = now;
        }
    }
    ~LRUCache() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */