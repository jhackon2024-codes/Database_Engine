#include "engine.hpp"

extern "C" {

struct DBHandle {
    DatabaseEngine *engine;
};

DBHandle *db_open(const char *path) {
    auto handle = new DBHandle();
    handle->engine = new DatabaseEngine(path);
    if (!handle->engine->open()) {
        delete handle->engine;
        delete handle;
        return nullptr;
    }
    return handle;
}

void db_close(DBHandle *handle) {
    if (!handle) {
        return;
    }
    delete handle->engine;
    delete handle;
}

bool db_execute(DBHandle *handle, const char *sql) {
    if (!handle || !sql) {
        return false;
    }
    return handle->engine->execute(sql);
}

bool db_begin(DBHandle *handle) {
    return handle && handle->engine && handle->engine->beginTransaction();
}

bool db_commit(DBHandle *handle) {
    return handle && handle->engine && handle->engine->commit();
}

bool db_rollback(DBHandle *handle) {
    return handle && handle->engine && handle->engine->rollback();
}

}
