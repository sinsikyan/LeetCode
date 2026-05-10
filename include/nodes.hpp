#pragma once
#include <vector>
#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_map>
using namespace std;

struct PointerHash {
    template <typename T>
    std::size_t operator()(const T* ptr) const noexcept {
        return std::hash<const void*>{}(static_cast<const void*>(ptr));
    }
};

struct ListNode {
    int val;
    ListNode *next;
    ListNode *random;
    ListNode() : val(0), next(nullptr), random(nullptr) {}
    ListNode(int x) : val(x), next(nullptr), random(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next), random(nullptr) {}

    static ListNode* fromVec(vector<int> vec) {
        if (vec.size()==0) return nullptr;
        
        ListNode* ptr = new ListNode(vec.back());
        for (int i=vec.size()-2; i>=0; i--) {
            ptr = new ListNode(vec[i], ptr);
        }
        return ptr;
    }

    ListNode* append(ListNode* tail) {
        ListNode *ptr = this;
        while (ptr->next) ptr = ptr->next;
        ptr->next = tail;
        return this;
    }

    static bool areClone(
        const ListNode* lhs, const ListNode* rhs,
        auto bimap = new std::unordered_map<const ListNode*, const ListNode*, PointerHash>()
    ) {
        if (lhs == nullptr && rhs == nullptr) return true;
        if ((lhs == nullptr) ^ (rhs == nullptr)) return false;
        if (lhs->val != rhs->val) return false;
        if (bimap.contains(lhs)) return bimap[lhs] == rhs;
        bimap[lhs] = rhs;
        return areClone(lhs->next, rhs->next, bimap) && areClone(lhs->random, rhs->random, bimap);
    }
    
    bool operator==(const ListNode& other) const {
        unordered_map<const ListNode*, const ListNode*, PointerHash> bimap;
        return areClone(this, &other, bimap);
    }

    friend ostream& operator<<(ostream& os, const ListNode* node) {
        os << "[";
        while (node) {
            os << node->val;
            if (node->next) os << " -> ";
            node = node->next;
        }
        os << "]";
        return os;
    }

    friend ostream& operator<<(ostream& os, const ListNode& node) {
        return os << &node;
    }
};

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode *next;
    TreeNode() : val(0), left(nullptr), right(nullptr), next(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr), next(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right), next(nullptr) {}

    static TreeNode* fromStr(string levelOrder) {
        if (levelOrder.empty()) return nullptr;
        string trimmed;
        for (char c:levelOrder) {
            if (c != ' ') trimmed.push_back(c);
        }
        
        stringstream ss(trimmed);
        string token;
        queue<string> tokens;
        while (getline(ss, token, ',')) {
            tokens.push(token);
        }


        if (tokens.front() == "null") return nullptr;
        TreeNode* root = new TreeNode(stoi(tokens.front()));
        tokens.pop();
        queue<TreeNode*> trees;
        trees.push(root);

        while (!tokens.empty()) {
            if (tokens.front() != "null") {
                trees.front()->left = new TreeNode(stoi(tokens.front()));
                trees.push(trees.front()->left);
            }
            tokens.pop();
            if (tokens.empty()) break;

            if (tokens.front() != "null") {
                trees.front()->right = new TreeNode(stoi(tokens.front()));
                trees.push(trees.front()->right);
            } 
            tokens.pop(); 
            trees.pop();
        }
        return root;
    }

    static bool areClone(
        const TreeNode* lhs, const TreeNode* rhs,
        auto bimap = new std::unordered_map<const TreeNode*, const TreeNode*, PointerHash>()
    ) {
        if (lhs == nullptr && rhs == nullptr) return true;
        if ((lhs == nullptr) ^ (rhs == nullptr)) return false;
        if (lhs->val != rhs->val) return false;
        if (bimap.contains(lhs)) return bimap[lhs] == rhs;
        bimap[lhs] = rhs;
        return areClone(lhs->left, rhs->left, bimap) && areClone(lhs->right, rhs->right, bimap) && areClone(lhs->next, rhs->next, bimap);
    }

    bool operator==(const TreeNode& other) const {
        unordered_map<const TreeNode*, const TreeNode*, PointerHash> bimap;
        return areClone(this, &other, bimap);
    }

    friend ostream& operator<<(ostream& os, const TreeNode* root) {
        if (!root) {
            os << "null";
            return os;
        }

        queue<const TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            const TreeNode* node = q.front();
            q.pop();

            if (node) {
                os << node->val << " ";
                q.push(node->left);
                q.push(node->right);
            } else {
                os << "null ";
            }
        }
        return os;
    }

    friend ostream& operator<<(ostream& os, const TreeNode& root) {
        return os << &root;
    }
};

struct GraphNode {
    int val;
    vector<GraphNode*> neighbors;

    GraphNode(int _val = 0) : val(_val) {}
    GraphNode(int _val, vector<GraphNode*> _neighbors)
        : val(_val), neighbors(_neighbors) {}

    static bool areClone(
        const GraphNode* lhs, const GraphNode* rhs,
        unordered_map<const GraphNode*, const GraphNode*, PointerHash>* bimap = new unordered_map<const GraphNode*, const GraphNode*, PointerHash>()
    ) {
        if (lhs == nullptr && rhs == nullptr) return true;
        if ((lhs == nullptr) ^ (rhs == nullptr)) return false;
        if (lhs->val != rhs->val) return false;
        if (bimap->contains(lhs)) return (*bimap)[lhs] == rhs;
        (*bimap)[lhs] = rhs;
        
        if (lhs->neighbors.size() != rhs->neighbors.size()) return false;
        for (int i=0; i<lhs->neighbors.size(); i++) {
            if (!areClone(lhs->neighbors[i], rhs->neighbors[i], bimap)) return false;
        }
        return true;
    }

    bool operator==(const GraphNode& other) const {
        auto bimap = new unordered_map<const GraphNode*, const GraphNode*, PointerHash>();
        return areClone(this, &other, bimap);
    }

    friend ostream& operator<<(ostream& os, const GraphNode* root) {
        return os<<"Graph";
    }

    friend ostream& operator<<(ostream& os, const GraphNode& root) {
        return os<<"Graph";
    }
};

struct QuadNode {
    bool boolVal = false;
    bool isLeaf = false;
    QuadNode* topLeft = nullptr;
    QuadNode* topRight = nullptr;
    QuadNode* bottomLeft = nullptr;
    QuadNode* bottomRight = nullptr;

    QuadNode(bool _val) : boolVal(_val), isLeaf(true) {}
    QuadNode(bool _val, bool _isLeaf,
         QuadNode* _topLeft = nullptr, QuadNode* _topRight = nullptr,
         QuadNode* _bottomLeft = nullptr, QuadNode* _bottomRight = nullptr)
        : boolVal(_val), isLeaf(_isLeaf),
          topLeft(_topLeft), topRight(_topRight),
          bottomLeft(_bottomLeft), bottomRight(_bottomRight) {}
    
    static QuadNode* fromMatrix(const vector<vector<int>>& grid) {
        return build(grid, 0, 0, grid.size());
    }
    
    bool operator==(const QuadNode& other) const {
        if (isLeaf != other.isLeaf) return false;
        if (isLeaf) return boolVal == other.boolVal;

        // Compare children recursively
        bool tl = (topLeft && other.topLeft) ? (*topLeft == *other.topLeft) : (topLeft == other.topLeft);
        bool tr = (topRight && other.topRight) ? (*topRight == *other.topRight) : (topRight == other.topRight);
        bool bl = (bottomLeft && other.bottomLeft) ? (*bottomLeft == *other.bottomLeft) : (bottomLeft == other.bottomLeft);
        bool br = (bottomRight && other.bottomRight) ? (*bottomRight == *other.bottomRight) : (bottomRight == other.bottomRight);

        return tl && tr && bl && br;
    }

    friend ostream& operator<<(ostream& os, const QuadNode* root) {
        return os<<"Quad Tree";
    }

    friend ostream& operator<<(ostream& os, const QuadNode& root) {
        return os<<"Quad Tree";
    }

private:
    static QuadNode* build(const vector<vector<int>>& grid,
                           int row0, int col0, int size) {
        if (size == 1) {
            return new QuadNode(grid[row0][col0], true);
        }

        int half = size / 2;
        QuadNode* tl = build(grid, row0, col0, half);
        QuadNode* tr = build(grid, row0, col0 + half, half);
        QuadNode* bl = build(grid, row0 + half, col0, half);
        QuadNode* br = build(grid, row0 + half, col0 + half, half);

        if (tl->isLeaf && tr->isLeaf && bl->isLeaf && br->isLeaf &&
            tl->boolVal == tr->boolVal &&
            tl->boolVal == bl->boolVal &&
            tl->boolVal == br->boolVal) {
            bool mergedVal = tl->boolVal;
            delete tl; delete tr; delete bl; delete br;
            return new QuadNode(mergedVal, true);
        }

        QuadNode* node = new QuadNode(false, false);
        node->topLeft = tl;
        node->topRight = tr;
        node->bottomLeft = bl;
        node->bottomRight = br;
        return node;
    }
};