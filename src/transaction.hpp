#ifndef TRANSACTION_HPP
#define TRANSACTION_HPP

#include <cstdint>
#include <string>
#include <vector>

class TransactionManager {
public:
    explicit TransactionManager(const std::string &logPath);
    ~TransactionManager();

    bool begin();
    bool commit();
    bool rollback();
    bool log(const std::string &entry);
    const std::vector<std::string> &history() const;

private:
    std::string logPath_;
    std::vector<std::string> history_;
    bool active_;
};

#endif // TRANSACTION_HPP
