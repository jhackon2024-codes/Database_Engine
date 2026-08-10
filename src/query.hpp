#ifndef QUERY_HPP
#define QUERY_HPP

#include <string>
#include <vector>
#include <optional>

enum class QueryType {
    CreateTable,
    Insert,
    Select,
    Unknown,
};

struct QueryPlan {
    QueryType type = QueryType::Unknown;
    std::string table;
    std::vector<std::string> columns;
    std::vector<std::string> values;
    std::string predicateColumn;
    std::string predicateValue;
};

class QueryPlanner {
public:
    QueryPlan plan(const std::string &sql) const;
    std::optional<std::string> normalizeIdentifier(const std::string &token) const;
};

#endif // QUERY_HPP
