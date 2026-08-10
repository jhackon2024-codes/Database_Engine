#ifndef BTREE_HPP
#define BTREE_HPP

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class BTreeIndex {
public:
    struct Entry {
        std::string key;
        std::uint64_t recordId;
    };

    BTreeIndex();
    ~BTreeIndex();

    bool insert(std::string key, std::uint64_t recordId);
    std::optional<std::uint64_t> search(const std::string &key) const;
    std::vector<std::uint64_t> rangeScan(const std::string &lower, const std::string &upper) const;

private:
    struct Node {
        bool leaf;
        std::vector<std::string> keys;
        std::vector<std::uint64_t> values;
        std::vector<Node*> children;

        explicit Node(bool leaf);
        ~Node();
    };

    void splitChild(Node *parent, std::size_t index);
    void insertNonFull(Node *node, std::string key, std::uint64_t recordId);
    std::optional<std::uint64_t> searchNode(Node *node, const std::string &key) const;
    void rangeScanNode(Node *node, const std::string &lower, const std::string &upper, std::vector<std::uint64_t> &results) const;

    static constexpr std::size_t MIN_DEGREE = 3;
    static constexpr std::size_t MAX_KEYS = 2 * MIN_DEGREE - 1;
    static constexpr std::size_t MIN_KEYS = MIN_DEGREE - 1;

    Node *root_;
};

#endif // BTREE_HPP
