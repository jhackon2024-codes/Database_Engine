#include "btree.hpp"
#include <algorithm>

BTreeIndex::Node::Node(bool leaf) : leaf(leaf) {}

BTreeIndex::Node::~Node() {
    for (auto child : children) {
        delete child;
    }
}

BTreeIndex::BTreeIndex() : root_(new Node(true)) {}

BTreeIndex::~BTreeIndex() {
    delete root_;
}

bool BTreeIndex::insert(std::string key, std::uint64_t recordId) {
    if (!root_) {
        root_ = new Node(true);
    }
    if (root_->keys.size() == MAX_KEYS) {
        Node *newRoot = new Node(false);
        newRoot->children.push_back(root_);
        splitChild(newRoot, 0);
        root_ = newRoot;
    }
    insertNonFull(root_, std::move(key), recordId);
    return true;
}

void BTreeIndex::splitChild(Node *parent, std::size_t index) {
    Node *node = parent->children[index];
    Node *split = new Node(node->leaf);
    const std::size_t medianIndex = MIN_DEGREE - 1;
    const std::string medianKey = node->keys[medianIndex];

    split->keys.assign(node->keys.begin() + medianIndex + 1, node->keys.end());
    split->values.assign(node->values.begin() + medianIndex + 1, node->values.end());

    node->keys.resize(medianIndex);
    node->values.resize(medianIndex);

    if (!node->leaf) {
        split->children.assign(node->children.begin() + medianIndex + 1, node->children.end());
        node->children.resize(medianIndex + 1);
    }

    parent->children.insert(parent->children.begin() + index + 1, split);
    parent->keys.insert(parent->keys.begin() + index, medianKey);
}

void BTreeIndex::insertNonFull(Node *node, std::string key, std::uint64_t recordId) {
    std::size_t i = node->keys.size();
    if (node->leaf) {
        node->keys.push_back(std::move(key));
        node->values.push_back(recordId);
        while (i > 0 && node->keys[i] < node->keys[i - 1]) {
            std::swap(node->keys[i], node->keys[i - 1]);
            std::swap(node->values[i], node->values[i - 1]);
            --i;
        }
        return;
    }

    while (i > 0 && key < node->keys[i - 1]) {
        --i;
    }
    if (node->children[i]->keys.size() == MAX_KEYS) {
        splitChild(node, i);
        if (key > node->keys[i]) {
            ++i;
        }
    }
    insertNonFull(node->children[i], std::move(key), recordId);
}

std::optional<std::uint64_t> BTreeIndex::search(const std::string &key) const {
    return searchNode(root_, key);
}

std::optional<std::uint64_t> BTreeIndex::searchNode(Node *node, const std::string &key) const {
    std::size_t i = 0;
    while (i < node->keys.size() && key > node->keys[i]) {
        ++i;
    }
    if (i < node->keys.size() && key == node->keys[i]) {
        return node->values[i];
    }
    if (node->leaf) {
        return std::nullopt;
    }
    return searchNode(node->children[i], key);
}

std::vector<std::uint64_t> BTreeIndex::rangeScan(const std::string &lower, const std::string &upper) const {
    std::vector<std::uint64_t> results;
    rangeScanNode(root_, lower, upper, results);
    return results;
}

void BTreeIndex::rangeScanNode(Node *node, const std::string &lower, const std::string &upper, std::vector<std::uint64_t> &results) const {
    std::size_t i = 0;
    while (i < node->keys.size() && node->keys[i] < lower) {
        ++i;
    }
    for (; i < node->keys.size() && node->keys[i] <= upper; ++i) {
        if (node->keys[i] >= lower) {
            results.push_back(node->values[i]);
        }
    }
    if (!node->leaf) {
        for (std::size_t j = 0; j <= node->keys.size(); ++j) {
            rangeScanNode(node->children[j], lower, upper, results);
        }
    }
}
