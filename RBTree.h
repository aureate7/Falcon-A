#include <iostream>
#include <memory>
#include <utility>

/*
代码解释
Node结构体: 定义了红黑树节点的基本结构，包括键、值、颜色、左子节点、右子节点和父节点。

rotateLeft: 对节点x进行左旋转。左旋转使节点x的右子节点成为新的根节点，并将其左子节点连接为x的右子节点。

rotateRight: 对节点x进行右旋转。右旋转使节点x的左子节点成为新的根节点，并将其右子节点连接为x的左子节点。

fixInsert: 在插入节点后修复红黑树的性质。如果插入节点破坏了红黑树的性质（即连续两个红色节点），则通过重新着色和旋转来修复树的平衡。

fixDelete: 在删除节点后修复红黑树的性质。如果删除节点破坏了红黑树的性质（即黑色高度不平衡），则通过重新着色和旋转来修复树的平衡。

transplant: 用节点v替换节点u，适用于删除操作。

minimum: 获取子树的最小节点，用于删除操作中的节点替换。

insert: 插入节点，并调用fixInsert修复红黑树的性质。

remove: 删除节点，并调用fixDelete修复红黑树的性质。

find: 查找给定键的节点，并返回其值。如果找不到，则抛出异常。

get_min: 获取树的最小值。如果树为空，则抛出异常。

remove_min: 删除树的最小值。
*/

enum Color { RED, BLACK };

template <typename Key, typename Value>
class RBTree {
private:
    // 定义节点结构
    struct Node {
        Key key;
        Value value;
        Color color;
        std::shared_ptr<Node> left, right, parent;

        // 构造函数
        Node(Key k, Value v, Color c, std::shared_ptr<Node> p)
            : key(k), value(v), color(c), parent(p), left(nullptr), right(nullptr) {}
    };

    std::shared_ptr<Node> root; // 树的根节点

    // 左旋转
    void rotateLeft(std::shared_ptr<Node> x);

    // 右旋转
    void rotateRight(std::shared_ptr<Node> x);

    // 插入后修复红黑树性质
    void fixInsert(std::shared_ptr<Node> x);

    // 删除后修复红黑树性质
    void fixDelete(std::shared_ptr<Node> x);

    // 节点替换
    void transplant(std::shared_ptr<Node> u, std::shared_ptr<Node> v);

    // 获取子树的最小节点
    std::shared_ptr<Node> minimum(std::shared_ptr<Node> x) const;

public:
    // 构造函数
    RBTree() : root(nullptr) {}

    // 插入节点
    void insert(const Key& key, const Value& value);

    // 删除节点
    void remove(const Key& key);

    // 查找节点
    Value find(const Key& key) const;

    // 检查树是否为空
    bool is_empty() const { return root == nullptr; }

    // 获取最小值
    Value get_min() const;

    // 删除最小值
    void remove_min();
};

// 左旋转
template <typename Key, typename Value>
void RBTree<Key, Value>::rotateLeft(std::shared_ptr<Node> x) {
    std::shared_ptr<Node> y = x->right; // y指向x的右子节点
    x->right = y->left; // 将y的左子节点设置为x的右子节点
    if (y->left != nullptr) {
        y->left->parent = x; // 更新y的左子节点的父节点为x
    }
    y->parent = x->parent; // 将y的父节点设置为x的父节点
    if (x->parent == nullptr) {
        root = y; // 如果x是根节点，则更新根节点为y
    } else if (x == x->parent->left) {
        x->parent->left = y; // 如果x是左子节点，则将y设置为x的父节点的左子节点
    } else {
        x->parent->right = y; // 如果x是右子节点，则将y设置为x的父节点的右子节点
    }
    y->left = x; // 将x设置为y的左子节点
    x->parent = y; // 更新x的父节点为y
}

// 右旋转
template <typename Key, typename Value>
void RBTree<Key, Value>::rotateRight(std::shared_ptr<Node> x) {
    std::shared_ptr<Node> y = x->left; // y指向x的左子节点
    x->left = y->right; // 将y的右子节点设置为x的左子节点
    if (y->right != nullptr) {
        y->right->parent = x; // 更新y的右子节点的父节点为x
    }
    y->parent = x->parent; // 将y的父节点设置为x的父节点
    if (x->parent == nullptr) {
        root = y; // 如果x是根节点，则更新根节点为y
    } else if (x == x->parent->right) {
        x->parent->right = y; // 如果x是右子节点，则将y设置为x的父节点的右子节点
    } else {
        x->parent->left = y; // 如果x是左子节点，则将y设置为x的父节点的左子节点
    }
    y->right = x; // 将x设置为y的右子节点
    x->parent = y; // 更新x的父节点为y
}

// 插入后修复红黑树性质
template <typename Key, typename Value>
void RBTree<Key, Value>::fixInsert(std::shared_ptr<Node> x) {
    while (x->parent != nullptr && x->parent->color == RED) {
        if (x->parent == x->parent->parent->left) {
            std::shared_ptr<Node> y = x->parent->parent->right;
            if (y != nullptr && y->color == RED) {
                x->parent->color = BLACK;
                y->color = BLACK;
                x->parent->parent->color = RED;
                x = x->parent->parent;
            } else {
                if (x == x->parent->right) {
                    x = x->parent;
                    rotateLeft(x);
                }
                x->parent->color = BLACK;
                x->parent->parent->color = RED;
                rotateRight(x->parent->parent);
            }
        } else {
            std::shared_ptr<Node> y = x->parent->parent->left;
            if (y != nullptr && y->color == RED) {
                x->parent->color = BLACK;
                y->color = BLACK;
                x->parent->parent->color = RED;
                x = x->parent->parent;
            } else {
                if (x == x->parent->left) {
                    x = x->parent;
                    rotateRight(x);
                }
                x->parent->color = BLACK;
                x->parent->parent->color = RED;
                rotateLeft(x->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

// 删除后修复红黑树性质
template <typename Key, typename Value>
void RBTree<Key, Value>::fixDelete(std::shared_ptr<Node> x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            std::shared_ptr<Node> w = x->parent->right;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rotateLeft(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rotateRight(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                rotateLeft(x->parent);
                x = root;
            }
        } else {
            std::shared_ptr<Node> w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rotateRight(x->parent);
                w = x->parent->left;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    rotateLeft(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rotateRight(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

// 节点替换
template <typename Key, typename Value>
void RBTree<Key, Value>::transplant(std::shared_ptr<Node> u, std::shared_ptr<Node> v) {
    if (u->parent == nullptr) {
        root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != nullptr) {
        v->parent = u->parent;
    }
}

// 获取子树的最小节点
template <typename Key, typename Value>
std::shared_ptr<typename RBTree<Key, Value>::Node> RBTree<Key, Value>::minimum(std::shared_ptr<Node> x) const {
    while (x->left != nullptr) {
        x = x->left;
    }
    return x;
}

// 插入节点
template <typename Key, typename Value>
void RBTree<Key, Value>::insert(const Key& key, const Value& value) {
    std::shared_ptr<Node> z = std::make_shared<Node>(key, value, RED, nullptr);
    std::shared_ptr<Node> y = nullptr;
    std::shared_ptr<Node> x = root;

    while (x != nullptr) {
        y = x;
        if (z->key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    z->parent = y;
    if (y == nullptr) {
        root = z;
    } else if (z->key < y->key) {
        y->left = z;
    } else {
        y->right = z;
    }

    fixInsert(z);
}

// 删除节点
template <typename Key, typename Value>
void RBTree<Key, Value>::remove(const Key& key) {
    std::shared_ptr<Node> z = root;
    while (z != nullptr) {
        if (z->key == key) {
            break;
        }
        if (key < z->key) {
            z = z->left;
        } else {
            z = z->right;
        }
    }

    if (z == nullptr) {
        return;
    }

    std::shared_ptr<Node> y = z;
    std::shared_ptr<Node> x;
    Color yOriginalColor = y->color;
    if (z->left == nullptr) {
        x = z->right;
        transplant(z, z->right);
    } else if (z->right == nullptr) {
        x = z->left;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);
        yOriginalColor = y->color;
        x = y->right;
        if (y->parent == z) {
            if (x != nullptr) {
                x->parent = y;
            }
        } else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    if (yOriginalColor == BLACK && x != nullptr) {
        fixDelete(x);
    }
}

// 查找节点
template <typename Key, typename Value>
Value RBTree<Key, Value>::find(const Key& key) const {
    std::shared_ptr<Node> x = root;
    while (x != nullptr) {
        if (key == x->key) {
            return x->value;
        }
        if (key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    throw std::runtime_error("Key not found");
}

// 获取最小值
template <typename Key, typename Value>
Value RBTree<Key, Value>::get_min() const {
    if (root == nullptr) {
        throw std::runtime_error("Tree is empty");
    }
    std::shared_ptr<Node> x = minimum(root);
    return x->value;
}

// 删除最小值
template <typename Key, typename Value>
void RBTree<Key, Value>::remove_min() {
    if (root == nullptr) {
        throw std::runtime_error("Tree is empty");
    }
    std::shared_ptr<Node> x = minimum(root);
    remove(x->key);
}
