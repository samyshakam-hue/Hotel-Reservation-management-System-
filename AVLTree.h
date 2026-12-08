#ifndef AVL_TREE_H
#define AVL_TREE_H
// ============================================================
//  AVLTree.h - Room number indexing (self-balancing BST)
//  insertion + balancing rotations, deletion, search, traversal
// ============================================================
#include "Models.h"

class AVLTree {
private:
    struct Node {
        Room data;
        Node* left;
        Node* right;
        int height;
        explicit Node(const Room& r) : data(r), left(nullptr), right(nullptr), height(1) {}
    };
    Node* root;
    int count;
    int rotations;
    bool logRotations;

    static int height(Node* n) { return n ? n->height : 0; }
    static int maxOf(int a, int b) { return a > b ? a : b; }
    static void update(Node* n) { n->height = 1 + maxOf(height(n->left), height(n->right)); }
    static int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

    Node* rotateRight(Node* y) {
        Node* x = y->left; Node* t = x->right;
        x->right = y; y->left = t;
        update(y); update(x);
        ++rotations;
        if (logRotations) std::cout << "  [AVL] Right rotation around room " << y->data.number << "\n";
        return x;
    }
    Node* rotateLeft(Node* x) {
        Node* y = x->right; Node* t = y->left;
        y->left = x; x->right = t;
        update(x); update(y);
        ++rotations;
        if (logRotations) std::cout << "  [AVL] Left rotation around room " << x->data.number << "\n";
        return y;
    }
    Node* rebalance(Node* n) {
        update(n);
        int bf = balanceFactor(n);
        if (bf > 1) {                                   // left heavy
            if (balanceFactor(n->left) < 0) n->left = rotateLeft(n->left);   // Left-Right case
            return rotateRight(n);                                           // Left-Left case
        }
        if (bf < -1) {                                  // right heavy
            if (balanceFactor(n->right) > 0) n->right = rotateRight(n->right); // Right-Left case
            return rotateLeft(n);                                              // Right-Right case
        }
        return n;
    }

    Node* insert(Node* n, const Room& r, bool& ok) {
        if (!n) { ok = true; return new Node(r); }
        if (r.number < n->data.number) n->left = insert(n->left, r, ok);
        else if (r.number > n->data.number) n->right = insert(n->right, r, ok);
        else { ok = false; return n; }                  // duplicate key
        return rebalance(n);
    }

    static Node* minNode(Node* n) { while (n->left) n = n->left; return n; }

    Node* remove(Node* n, int key, bool& ok) {
        if (!n) { ok = false; return nullptr; }
        if (key < n->data.number) n->left = remove(n->left, key, ok);
        else if (key > n->data.number) n->right = remove(n->right, key, ok);
        else {
            ok = true;
            if (!n->left || !n->right) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* s = minNode(n->right);                // in-order successor
            n->data = s->data;
            bool dummy;
            n->right = remove(n->right, s->data.number, dummy);
        }
        return rebalance(n);
    }

    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }

    static void inorderPrint(Node* n, bool onlyAvailable, int& printed) {
        if (!n) return;
        inorderPrint(n->left, onlyAvailable, printed);
        if (!onlyAvailable || n->data.available) { printRoom(n->data); ++printed; }
        inorderPrint(n->right, onlyAvailable, printed);
    }
    static void fillArray(Node* n, Room* arr, int& i) {
        if (!n) return;
        fillArray(n->left, arr, i);
        arr[i++] = n->data;
        fillArray(n->right, arr, i);
    }
    static Room* firstAvail(Node* n, const std::string& type) {
        if (!n) return nullptr;
        Room* r = firstAvail(n->left, type);
        if (r) return r;
        if (n->data.available && n->data.type == type) return &n->data;
        return firstAvail(n->right, type);
    }
    static int countAvail(Node* n) {
        if (!n) return 0;
        return (n->data.available ? 1 : 0) + countAvail(n->left) + countAvail(n->right);
    }
    static void printTree(Node* n, int depth) {          // sideways tree view
        if (!n) return;
        printTree(n->right, depth + 1);
        std::cout << std::string(depth * 6, ' ') << n->data.number
                  << " (bf=" << balanceFactor(n) << ")\n";
        printTree(n->left, depth + 1);
    }
    static void preorderPrint(Node* n) {
        if (!n) return;
        std::cout << n->data.number << " ";
        preorderPrint(n->left); preorderPrint(n->right);
    }
    static void postorderPrint(Node* n) {
        if (!n) return;
        postorderPrint(n->left); postorderPrint(n->right);
        std::cout << n->data.number << " ";
    }

public:
    AVLTree() : root(nullptr), count(0), rotations(0), logRotations(false) {}
    ~AVLTree() { destroy(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void setLogRotations(bool v) { logRotations = v; }

    bool insert(const Room& r) {
        bool ok = false;
        root = insert(root, r, ok);
        if (ok) ++count;
        return ok;
    }
    bool remove(int number) {
        bool ok = false;
        root = remove(root, number, ok);
        if (ok) --count;
        return ok;
    }
    Room* search(int number) {
        Node* c = root;
        while (c) {
            if (number == c->data.number) return &c->data;
            c = number < c->data.number ? c->left : c->right;
        }
        return nullptr;
    }
    Room* findFirstAvailable(const std::string& type) { return firstAvail(root, type); }

    int displayInorder(bool onlyAvailable) const {
        int printed = 0;
        if (!root) { std::cout << "  (no rooms)\n"; return 0; }
        printRoomHeader();
        inorderPrint(root, onlyAvailable, printed);
        if (printed == 0) std::cout << "  (no rooms match)\n";
        return printed;
    }
    // sorted (by room number) copy as dynamic array
    int toArray(Room*& arr) const {
        arr = count > 0 ? new Room[count] : nullptr;
        int i = 0; fillArray(root, arr, i);
        return count;
    }
    void displayStructure() const {
        if (!root) { std::cout << "  (empty tree)\n"; return; }
        std::cout << "Tree (root on the left, right subtree on top):\n";
        printTree(root, 0);
        std::cout << "Preorder : "; preorderPrint(root); std::cout << "\n";
        std::cout << "Postorder: "; postorderPrint(root); std::cout << "\n";
    }

    int size() const { return count; }
    int treeHeight() const { return height(root); }
    int rotationCount() const { return rotations; }
    int availableCount() const { return countAvail(root); }
};
#endif
