#include <iostream>

class AATree {
private:
    struct Node {
        int level_;
        int key_;
        Node* left_;
        Node* right_;
        Node() : level_(1), key_(int{}), left_(nullptr), right_(nullptr) {}
    };

    Node* root_;
    Node* skew(Node* n);
    Node* split(Node* n);
    Node* ins(Node* n,int key);
    Node* del_node(Node* n,int key);
    //void print_data(Node* n)const{
    //    if (n == nullptr) {
    //        return;
    //    }
    //    print_data(n->right_);
    //    std::cout << "Data: " << n->key_ << '\n';
    //    std::cout << " Level: " << n->level_ << '\n';
    //    print_data(n->left_);
    //}
public:
    AATree() : root_(nullptr) {}
    ~AATree() {
        delete_tree(root_);
    }

    void delete_tree(Node* n) {
        if (n != nullptr) {
            delete_tree(n->left_);
            delete_tree(n->right_);
            delete n;
        }
    }

    bool search(int key);
    static void update_level(Node* n);
    int remove(int key);
    int insert(int key);
   /* void print() const {
        if (root_ != nullptr) {
            std::cout << "AATree: \n";
            print_data(root_);
            std::cout << "Root: " << root_->key_ << '\n';
            std::cout << '\n';
        }
    }*/
};


AATree::Node* AATree::skew(typename AATree::Node* n) {
    if (n == nullptr || n->left_ == nullptr) {
        return n;
    }

    if (n->left_->level_ == n->level_) {
        Node* l = n->left_;
        n->left_ = l->right_;
        l->right_ = n;
        return l;
    }
    return n;
}


AATree::Node* AATree::split(AATree::Node* n) {
    if (n == nullptr || n->right_ == nullptr || n->right_->right_ == nullptr) {
        return n;
    }

    if (n->right_->right_->level_ == n->level_) {
        Node* r = n->right_;
        n->right_ = r->left_;
        r->left_ = n;
        r->level_ = n->level_ + 1;
        return r;
    }
    return n;
}


bool AATree::search(int key) {
    Node* tmp = root_;
    while (tmp != nullptr) {
        if (key == tmp->key_) {
            return true;
        }
        tmp = (tmp->key_ > key) ? tmp->left_ : tmp->right_;
    }
    return false;
}

void AATree::update_level(AATree::Node* n) {
    int left_level = 0;
    if (n->left_) {
        left_level = n->left_->level_;
    }
    int right_level = 0;
    if (n->right_) {
        right_level = n->right_->level_;
    }
    int level = std::min(left_level, right_level) + 1;
    if (level < n->level_) {
        n->level_ = level;
        if (right_level > level && n->right_) {
            n->right_->level_ = level;
        }
    }
}

typename AATree::Node* AATree::del_node(AATree::Node* n, int key) {
    if (n == nullptr) {
        return nullptr;
    }
    if (key > n->key_) {
        n->right_ = del_node(n->right_, key);
    }
    else if (key < n->key_) {
        n->left_ = del_node(n->left_, key);
    }
    else {
        if (n->left_ == nullptr) {
            Node* tmp = n->right_;
            n->right_ = nullptr;
            delete n;
            return tmp;
        }
        if (n->right_ == nullptr) {
            Node* tmp = n->left_;
            n->left_ = nullptr;
            delete n;
            return tmp;
        }
        if (n->left_ == nullptr && n->right_ == nullptr) {
            delete n;
            return nullptr;
        }
        Node* min_node = n->right_;
        while (min_node->left_ != nullptr) {
            min_node = min_node->left_;
        }
        n->key_ = min_node->key_;
        n->right_ = del_node(n->right_, min_node->key_);
    }

    update_level(n);

    n = skew(n);
    if (n->right_ != nullptr) {
        n->right_ = skew(n->right_);
        if (n->right_->right_ != nullptr) {
            n->right_->right_ = skew(n->right_->right_);
        }
    }
    n = split(n);
    if (n->right_ != nullptr) {
        n->right_ = split(n->right_);
    }
    return n;
}




typename AATree::Node* AATree::ins(AATree::Node* n, int key) {
    if (n == nullptr) {
        n = new Node();
        n->level_ = 1;
        n->key_ = key;
        n->left_ = nullptr;
        n->right_ = nullptr;
        return n;
    }

    if (key < n->key_) {
        n->left_ = ins(n->left_, key);
    }
    else if (key > n->key_) {
        n->right_ = ins(n->right_, key);
    }

    n = skew(n);
    n = split(n);
    return n;
}


int AATree::insert(int key) {
    root_ = ins(root_, key);
    return root_ == nullptr ? 0 : root_->level_;
}


int AATree::remove(int key) {
    root_ = del_node(root_, key);
    return root_ == nullptr ? 0 : root_->level_;
}
