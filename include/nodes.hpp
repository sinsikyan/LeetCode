#include <vector>
#include <iostream>
using namespace std;

struct Node {
    // ---------------- Linked List Node ----------------
    int val = 0;
    Node* next = nullptr;
    Node* random = nullptr;

    // ---------------- Binary Tree Node ----------------
    Node* left = nullptr;
    Node* right = nullptr;
    // Node* next = nullptr;     // optional (for "next right pointer" problems)

    // ---------------- Graph Node ----------------
    vector<Node*> neighbors;

    // ---------------- Quad Tree Node ----------------
    bool boolVal = false;
    bool isLeaf = false;
    Node* topLeft = nullptr;
    Node* topRight = nullptr;
    Node* bottomLeft = nullptr;
    Node* bottomRight = nullptr;

    // ----------------  Node Types ---------------- 
    enum class Type {
        LinkedList,
        BinaryTree,
        Graph,
        QuadTree
    };

    Type type;

    // ---------------- Constructors ----------------
    Node(int _val, Node* _next=nullptr) : val(_val), next(_next) {type = Type::LinkedList;}
    Node(int _val, Node* _left, Node* _right)
        : val(_val), left(_left), right(_right) {type = Type::BinaryTree;}
    Node(int _val, vector<Node*> _neighbors)
        : val(_val), neighbors(_neighbors) {type = Type::Graph;}
    Node(bool _val, bool _isLeaf,
         Node* _topLeft = nullptr, Node* _topRight = nullptr,
         Node* _bottomLeft = nullptr, Node* _bottomRight = nullptr)
        : boolVal(_val), isLeaf(_isLeaf),
          topLeft(_topLeft), topRight(_topRight),
          bottomLeft(_bottomLeft), bottomRight(_bottomRight) {type = Type::QuadTree;}


    // ---------------- Equality Operator ----------------
    bool equalLinkedList(const Node& other) const {
        if (val != other.val) return false;
        if (next == nullptr && other.next == nullptr) return true;
        if (next == nullptr || other.next == nullptr) return false;
        return next->equalLinkedList(*other.next);
    }

    bool equalBinaryTree(const Node& other) const {
        if (val != other.val) return false;
        if ((left == nullptr) != (other.left == nullptr)) return false;
        if (left && other.left && !left->equalBinaryTree(*other.left)) return false;
        if ((right == nullptr) != (other.right == nullptr)) return false;
        if (right && other.right && !right->equalBinaryTree(*other.right)) return false;
        return true;
    }

    bool equalGraph(const Node& other) const {
        if (val != other.val) return false;
        if (neighbors.size() != other.neighbors.size()) return false;
        for (size_t i = 0; i < neighbors.size(); ++i) {
            if (neighbors[i]->equalGraph(*other.neighbors[i])) return false;
        }
        return true;
    }

    bool equalQuadTree(const Node& other) const {
        if (boolVal != other.boolVal || isLeaf != other.isLeaf) return false;
        if (isLeaf && other.isLeaf) return true;

        if ((topLeft == nullptr) != (other.topLeft == nullptr)) return false;
        if (topLeft && other.topLeft && !topLeft->equalQuadTree(*other.topLeft)) return false;

        if ((topRight == nullptr) != (other.topRight == nullptr)) return false;
        if (topRight && other.topRight && !topRight->equalQuadTree(*other.topRight)) return false;

        if ((bottomLeft == nullptr) != (other.bottomLeft == nullptr)) return false;
        if (bottomLeft && other.bottomLeft && !bottomLeft->equalQuadTree(*other.bottomLeft)) return false;

        if ((bottomRight == nullptr) != (other.bottomRight == nullptr)) return false;
        if (bottomRight && other.bottomRight && !bottomRight->equalQuadTree(*other.bottomRight)) return false;

        return true;
    }

    bool operator==(const Node& other) const {
        switch (type) {
            case Type::LinkedList:
                return equalLinkedList(other);
            case Type::BinaryTree:
                return equalBinaryTree(other);
            case Type::Graph:
                return equalGraph(other);
            case Type::QuadTree:
                return equalQuadTree(other);
        }
        return false;
    }
};

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}

    static ListNode* fromVec(vector<int> vec) {
        if (vec.size()==0) return nullptr;
        
        ListNode* ptr = new ListNode(vec.back());
        for (int i=vec.size()-2; i>=0; i--) {
            ptr = new ListNode(vec[i], ptr);
        }
        return ptr;
    }
    
    bool operator==(const ListNode& other) const {
        if (val != other.val) return false;
        if (next == nullptr && other.next == nullptr) return true;
        if (next == nullptr || other.next == nullptr) return false;
        return *next == *other.next;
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
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}

    bool operator==(const TreeNode& other) const {
        if (val != other.val) return false;

        if ((left == nullptr) != (other.left == nullptr)) return false;
        if (left && other.left && !(*left == *other.left)) return false;

        if ((right == nullptr) != (other.right == nullptr)) return false;
        if (right && other.right && !(*right == *other.right)) return false;

        return true;
    }
};