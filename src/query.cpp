#include "query.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>

static std::string toLower(const std::string &value) {
    std::string lower;
    lower.reserve(value.size());
    for (char c : value) {
        lower.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return lower;
}

static std::string trim(const std::string &value) {
    const auto first = value.find_first_not_of(" \t\n\r");
    const auto last = value.find_last_not_of(" \t\n\r");
    return (first == std::string::npos) ? std::string() : value.substr(first, last - first + 1);
}

QueryPlan QueryPlanner::plan(const std::string &sql) const {
    QueryPlan plan;
    std::istringstream stream(sql);
    std::string token;
    if (!(stream >> token)) {
        return plan;
    }

    const std::string command = toLower(token);
    if (command == "create") {
        stream >> token;
        const std::string object = toLower(token);
        if (object == "table") {
            plan.type = QueryType::CreateTable;
            stream >> plan.table;
        }
    } else if (command == "insert") {
        plan.type = QueryType::Insert;
        stream >> token;
        if (toLower(token) == "into") {
            stream >> plan.table;
            while (stream >> token) {
                if (toLower(token) == "values") {
                    break;
                }
            }
            std::string valueToken;
            while (stream >> valueToken) {
                if (!valueToken.empty() && valueToken.front() == '(') {
                    valueToken.erase(0, 1);
                }
                if (!valueToken.empty() && valueToken.back() == ')') {
                    valueToken.pop_back();
                }
                if (!valueToken.empty()) {
                    plan.values.push_back(trim(valueToken));
                }
            }
        }
    } else if (command == "select") {
        plan.type = QueryType::Select;
        std::string fieldList;
        while (stream >> token && toLower(token) != "from") {
            if (!fieldList.empty()) {
                fieldList += ' ';
            }
            fieldList += token;
        }
        std::istringstream columnStream(fieldList);
        while (std::getline(columnStream, token, ',')) {
            const std::string column = trim(token);
            if (!column.empty()) {
                plan.columns.push_back(column);
            }
        }

        stream >> plan.table;
        while (stream >> token) {
            if (toLower(token) == "where") {
                stream >> plan.predicateColumn;
                stream >> token;
                stream >> plan.predicateValue;
                break;
            }
        }
    }
    return plan;
}

std::optional<std::string> QueryPlanner::normalizeIdentifier(const std::string &token) const {
    if (token.empty()) {
        return std::nullopt;
    }
    std::string normalized;
    for (char c : token) {
        if (std::isalnum(static_cast<unsigned char>(c)) || c == '_') {
            normalized.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        }
    }
    if (normalized.empty()) {
        return std::nullopt;
    }
    return normalized;
}
