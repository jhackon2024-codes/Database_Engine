#include "engine.hpp"
#include <iostream>

DatabaseEngine::DatabaseEngine(const std::string &path)
    : dataPath_(path), storage_(std::make_unique<StorageManager>(path)),
      transaction_(std::make_unique<TransactionManager>(path + ".wal")),
      index_(std::make_unique<BTreeIndex>()) {}

DatabaseEngine::~DatabaseEngine() = default;

bool DatabaseEngine::open() {
    if (!storage_->open()) {
        return false;
    }
    return transaction_->begin();
}

bool DatabaseEngine::execute(const std::string &sql) {
    QueryPlanner planner;
    QueryPlan plan = planner.plan(sql);

    switch (plan.type) {
        case QueryType::CreateTable:
            return executeCreateTable(plan);
        case QueryType::Insert:
            return executeInsert(plan);
        case QueryType::Select:
            return executeSelect(plan);
        default:
            std::cout << "Unsupported SQL statement: " << sql << "\n";
            return false;
    }
}

bool DatabaseEngine::beginTransaction() {
    return transaction_->begin();
}

bool DatabaseEngine::commit() {
    return transaction_->commit();
}

bool DatabaseEngine::rollback() {
    return transaction_->rollback();
}

bool DatabaseEngine::executeCreateTable(const QueryPlan &plan) {
    if (plan.table.empty()) {
        return false;
    }
    std::cout << "Table " << plan.table << " created.\n";
    return true;
}

bool DatabaseEngine::executeInsert(const QueryPlan &plan) {
    if (plan.table.empty() || plan.values.empty()) {
        return false;
    }
    const std::string key = plan.table + ":" + plan.values[0];
    std::uint64_t recordId = storage_->allocatePage();
    if (recordId == UINT32_MAX) {
        return false;
    }
    index_->insert(key, recordId);
    transaction_->log("INSERT " + key);
    std::cout << "Inserted record " << recordId << " into " << plan.table << ".\n";
    return true;
}

bool DatabaseEngine::executeSelect(const QueryPlan &plan) {
    if (plan.table.empty()) {
        return false;
    }
    if (!plan.predicateColumn.empty() && !plan.predicateValue.empty()) {
        const std::string key = plan.table + ":" + plan.predicateValue;
        auto result = index_->search(key);
        if (result) {
            std::cout << "Record found: " << *result << "\n";
            return true;
        }
        std::cout << "No record found for predicate.\n";
        return false;
    }
    std::cout << "Scanning table " << plan.table << " with " << plan.columns.size() << " columns.\n";
    return true;
}
