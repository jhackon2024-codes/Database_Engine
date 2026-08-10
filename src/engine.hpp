#ifndef DATABASE_ENGINE_HPP
#define DATABASE_ENGINE_HPP

#include "storage.hpp"
#include "query.hpp"
#include "transaction.hpp"
#include "btree.hpp"
#include <memory>
#include <string>

class DatabaseEngine {
public:
    explicit DatabaseEngine(const std::string &path);
    ~DatabaseEngine();

    bool open();
    bool execute(const std::string &sql);
    bool beginTransaction();
    bool commit();
    bool rollback();

private:
    bool executeCreateTable(const QueryPlan &plan);
    bool executeInsert(const QueryPlan &plan);
    bool executeSelect(const QueryPlan &plan);

    std::string dataPath_;
    std::unique_ptr<StorageManager> storage_;
    std::unique_ptr<TransactionManager> transaction_;
    std::unique_ptr<BTreeIndex> index_;
};

#endif // DATABASE_ENGINE_HPP
