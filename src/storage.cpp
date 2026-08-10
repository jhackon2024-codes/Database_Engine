#include "storage.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>

Page::Page(std::uint32_t pageNumber)
    : pageNumber(pageNumber), data(PAGE_SIZE, 0) {}

StorageManager::StorageManager(const std::string &path)
    : path_(path), file_(nullptr), totalPages_(0) {}

StorageManager::~StorageManager() {
    close();
}

bool StorageManager::open() {
    if (file_) {
        return true;
    }
    const auto parentPath = std::filesystem::path(path_).parent_path();
    if (!parentPath.empty()) {
        std::filesystem::create_directories(parentPath);
    }
    file_ = std::fopen(path_.c_str(), "r+b");
    if (!file_) {
        file_ = std::fopen(path_.c_str(), "w+b");
        if (!file_) {
            return false;
        }
        totalPages_ = 0;
        if (!flushHeader()) {
            return false;
        }
    }
    return loadHeader();
}

bool StorageManager::close() {
    if (!file_) {
        return true;
    }
    bool ok = flushHeader();
    ok = ok && std::fclose(file_) == 0;
    file_ = nullptr;
    return ok;
}

bool StorageManager::readPage(std::uint32_t pageNumber, Page &page) {
    if (!file_ || pageNumber >= totalPages_) {
        return false;
    }
    if (std::fseek(file_, HEADER_SIZE + pageNumber * PAGE_SIZE, SEEK_SET) != 0) {
        return false;
    }
    if (std::fread(page.data.data(), 1, PAGE_SIZE, file_) != PAGE_SIZE) {
        return false;
    }
    page.pageNumber = pageNumber;
    return true;
}

bool StorageManager::writePage(const Page &page) {
    if (!file_) {
        return false;
    }
    if (page.pageNumber >= totalPages_) {
        return false;
    }
    if (std::fseek(file_, HEADER_SIZE + page.pageNumber * PAGE_SIZE, SEEK_SET) != 0) {
        return false;
    }
    return std::fwrite(page.data.data(), 1, PAGE_SIZE, file_) == PAGE_SIZE;
}

std::uint32_t StorageManager::allocatePage() {
    if (!file_) {
        return UINT32_MAX;
    }
    Page page(totalPages_);
    if (std::fseek(file_, HEADER_SIZE + totalPages_ * PAGE_SIZE, SEEK_SET) != 0) {
        return UINT32_MAX;
    }
    if (std::fwrite(page.data.data(), 1, PAGE_SIZE, file_) != PAGE_SIZE) {
        return UINT32_MAX;
    }
    totalPages_++;
    if (!flushHeader()) {
        return UINT32_MAX;
    }
    return totalPages_ - 1;
}

std::uint32_t StorageManager::pageCount() const {
    return totalPages_;
}

bool StorageManager::flushHeader() {
    if (!file_) {
        return false;
    }
    if (std::fseek(file_, 0, SEEK_SET) != 0) {
        return false;
    }
    std::uint8_t header[HEADER_SIZE]{};
    std::memcpy(header, &totalPages_, sizeof(totalPages_));
    if (std::fwrite(header, 1, HEADER_SIZE, file_) != HEADER_SIZE) {
        return false;
    }
    std::fflush(file_);
    return true;
}

bool StorageManager::loadHeader() {
    if (!file_) {
        return false;
    }
    if (std::fseek(file_, 0, SEEK_SET) != 0) {
        return false;
    }
    std::uint8_t header[HEADER_SIZE]{};
    if (std::fread(header, 1, HEADER_SIZE, file_) != HEADER_SIZE) {
        return false;
    }
    std::memcpy(&totalPages_, header, sizeof(totalPages_));
    return true;
}
