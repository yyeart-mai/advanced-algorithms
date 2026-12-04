// Practical Algorithm To Retrieve Information Coded In Alphanumeric

#include <string>
#include <iostream>

class Patricia {
    struct Node {
        std::string key;
        int bit;
        Node *left;
        Node *right;

        Node(std::string key, int bit, Node* left, Node* right)
            : bit(bit), key(key), left(left), right(right) {}
    };
    Node* head = nullptr;

    
    static void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }
        
        if (node->left && node->left->bit > node->bit) {
            destroy(node->left);
        }
        
        if (node->right && node->right->bit > node->bit) {
            destroy(node->right);
        }
        
        delete node;
    }

    static bool getBit(const std::string& key, int bit) {
        int byte = bit / 8;
        int shift = 7 - bit % 8;

        if (byte >= key.size()) {
            return false;
        }

        unsigned char c = key[byte];

        return (c >> shift) & 1;
    }

    static int firstDifferentBit(
        const std::string& a,
        const std::string& b
    ) {
        if (a == b) {
            return -1;
        }

        int bit = 0;

        while (getBit(a, bit) == getBit(b, bit)) {
            ++bit;
        }

        return bit;
    }
    
public:
    ~Patricia() {
        destroy(head);
    }

    Node* findCandidate(const std::string& key) const {
        if (head == nullptr) {
            return nullptr;
        }

        Node *prev = head;
        Node *curr = head->left;

        while (curr->bit > prev->bit) {
            prev = curr;

            if (!getBit(key, curr->bit)) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        return curr;
    }

    bool contains(const std::string& key) const {
        Node *candidate = findCandidate(key);

        return candidate != nullptr && candidate->key == key;
    }

    bool insert(const std::string& key) {
        if (head == nullptr) {
            head = new Node(key, -1, nullptr, nullptr);
            head->left = head;
            return true;
        }

        Node* candidate = findCandidate(key);
        if (candidate->key == key) {
            return false;
        }

        int diff = firstDifferentBit(key, candidate->key);

        Node* prev = head;
        Node* curr = head->left;
        while (curr->bit > prev->bit && curr->bit < diff) {
            prev = curr;

            if (!getBit(key, curr->bit)) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        Node* node = new Node(key, diff, nullptr, nullptr);

        if (!getBit(key, diff)) {
            node->left = node;
            node->right = curr;
        } else {
            node->left = curr;
            node->right = node;
        }

        if (prev == head || !getBit(key, prev->bit)) {
            prev->left = node;
        } else {
            prev->right = node;
        }

        return true;
    }

    bool erase(const std::string& key) {
        if (head == nullptr) {
            return false;
        }

        Node *g = nullptr;
        Node *p = head;
        Node *x = head->left;

        while (x->bit > p->bit) {
            g = p;
            p = x;
            if (!getBit(key, x->bit) == '0') {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        if (x->key != key) {
            return false;
        }

        if (head->left == head) {
            delete head;
            head = nullptr;
            return true;
        }

        bool goRight = getBit(key, p->bit);

        if (x != p) {
            Node *q = head;
            Node *curr = head->left;

            while (curr->bit > q->bit) {
                q = curr;

                if (!getBit(p->key, curr->bit)) {
                    curr = curr->left;
                } else {
                    curr = curr->right;
                }
            }

            bool qRight = getBit(p->key, q->bit);

            x->key = p->key;

            if (qRight) {
                q->right = x;
            } else {
                q->left = x;
            }
        }

        Node *child;
        if (goRight) {
            child = p->left;
        } else {
            child = p->right;
        }

        if (g->left == p) {
            g->left = child;
        } else {
            g->right = child;
        }

        delete p;

        return true;
    }
};
