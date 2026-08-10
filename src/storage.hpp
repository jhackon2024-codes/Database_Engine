#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <cstdint>
#include <string>
#include <vector>

static constexpr std::size_t PAGE_SIZE = 4096;
static constexpr std::size_t HEADER_SIZE = 128;
static constexpr std::size_t MAX_ROWS_PER_PAGE = 32;

struct Page {
    std::uint32_t pageNumber;
    std::vector<std::uint8_t> data;

    Page(std::uint32_t pageNumber = 0);
};

class StorageManager {
public:
    explicit StorageManager(const std::string &path);
    ~StorageManager();

    bool open();
    bool close();
    bool readPage(std::uint32_t pageNumber, Page &page);
    bool writePage(const Page &page);
    std::uint32_t allocatePage();
    std::uint32_t pageCount() const;

private:
    bool flushHeader();
    bool loadHeader();

    std::string path_;
    FILE *file_;
    std::uint32_t totalPages_;
};

#endif // STORAGE_HPP
