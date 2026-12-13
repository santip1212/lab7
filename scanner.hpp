#pragma once

#include <boost/filesystem.hpp>
#include <boost/regex.hpp>
#include <cstdint>
#include <map>
#include <string>
#include "chunk_allocator.h"

class Scanner {
public:
    Scanner(const std::vector<std::string>& exclude, int level,
            std::uintmax_t minSize, const std::vector<std::string>& masks);
    void scan(const std::string& dir);
    
    // Возвращаем map с ChunkVector
    const std::map<std::uintmax_t, ChunkVector<boost::filesystem::path>>& files() const { return files_; }

private:
    void addFile(const boost::filesystem::path& path);
    bool matches(const std::string& name) const;

    int level_;
    std::uintmax_t minSize_;
    std::set<boost::filesystem::path> exclude_;
    std::vector<boost::regex> masks_;
    std::map<std::uintmax_t, ChunkVector<boost::filesystem::path>> files_;
};