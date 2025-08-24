#ifndef IS_BTREE
#define IS_BTREE
#include <iostream>

class BTreeNode {
public:
    int* keys;
    int key_num;
    int degree;
    bool is_leaf;
    int ind ;
    int* child_ind;
    int children_num;
    BTreeNode** arr_;
    BTreeNode();
    BTreeNode(int degree_, bool leaf_);
    static void quick_sort(BTreeNode** arr, int left, int right);
    static int binary_search(BTreeNode** arr, int size, int n);
    static bool is_validTree(BTreeNode* node, BTreeNode** nodes, int size, int left, int right, int lvl);
    ~BTreeNode() {
        delete[] keys;
        delete[] arr_;
        delete[] child_ind;
    }
};

BTreeNode::BTreeNode() {
    keys = nullptr;
    key_num = 0;
    degree = 0;
    is_leaf = false;
    ind = 0;
    child_ind = nullptr;
    children_num = 0;
    arr_ = nullptr;
}

BTreeNode::BTreeNode(int degree_, bool leaf_) : BTreeNode() {
    degree = degree_;
    is_leaf = leaf_;
}

void BTreeNode::quick_sort(BTreeNode** arr, int left, int right) {
    if (left >= right) {
        return;
    }
    int pivot = arr[left + (right - left) / 2]->ind;

    int i = left;
    int j = right;
    while (i <= j) {
        while (arr[i]->ind < pivot) {
            i++;
        }
        while (arr[j]->ind > pivot) {
            j--;
        }

        if (i <= j) {
            BTreeNode* tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    if (left < j) {
        quick_sort(arr, left, j);
    }
    if (right > i) {
        quick_sort(arr, i, right);
    }
}

int BTreeNode::binary_search(BTreeNode** arr, int size, int n) {
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid]->ind == n) {
            return mid;
        }
        else if (arr[mid]->ind < n) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -3;
}

bool BTreeNode::is_validTree(BTreeNode* node, BTreeNode** nodes, int size, int left, int right, int level) {
    if (node->keys[0] < left || node->keys[node->key_num - 1] > right) {
        return false;
    }

    for (int i = 1; i < node->key_num; ++i) {
        if (node->keys[i - 1] > node->keys[i]) {
            return false;
        }
    }

    if (node->is_leaf) {
        return true;
    }

    int prev_child_lvl = 0;
    for (int i = 0; i < node->children_num; ++i) {
        int tmp_left, tmp_right;
        if (i - 1 >= 0) {
             tmp_left = node->keys[i - 1];
        }
        else {
             tmp_left = left;
        }

        if (i < node->key_num) {
             tmp_right = node->keys[i];
        }
        else {
             tmp_right = right;
        }
       
        if (nodes[binary_search(nodes, size, node->child_ind[i])] == nullptr) {
            return false;
        }
        node->arr_[i] = nodes[binary_search(nodes, size, node->child_ind[i])];
        int max_l = std::max(tmp_left, left);
        int min_r = std::min(tmp_right, right);
        if (!is_validTree(nodes[binary_search(nodes, size, node->child_ind[i])], nodes, size, max_l, min_r, level + 1)) {
            return false;
        }
        if (prev_child_lvl != 0 && level + 1 != prev_child_lvl) {
            return false;
        }
        prev_child_lvl = level + 1;
    }

    return true;
}


#endif // !IS_BTREE
