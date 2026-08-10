#include "transaction.hpp"
#include <fstream>

TransactionManager::TransactionManager(const std::string &logPath)
    : logPath_(logPath), active_(false) {}

TransactionManager::~TransactionManager() = default;

bool TransactionManager::begin() {
    if (active_) {
        return false;
    }
    history_.clear();
    active_ = true;
    return true;
}

bool TransactionManager::commit() {
    if (!active_) {
        return false;
    }
    std::ofstream out(logPath_, std::ios::app);
    if (!out) {
        return false;
    }
    for (const auto &entry : history_) {
        out << entry << "\n";
    }
    history_.clear();
    active_ = false;
    return true;
}

bool TransactionManager::rollback() {
    if (!active_) {
        return false;
    }
    history_.clear();
    active_ = false;
    return true;
}

bool TransactionManager::log(const std::string &entry) {
    if (!active_) {
        return false;
    }
    history_.push_back(entry);
    return true;
}

const std::vector<std::string> &TransactionManager::history() const {
    return history_;
}
