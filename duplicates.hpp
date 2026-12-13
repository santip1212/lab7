#pragma once

#include "hash.hpp"
#include "chunk_allocator.h"

#include <boost/filesystem.hpp>

#include <cstdint>
#include <vector>

// Делит файлы одного размера на группы, читая блоки по одному.
// Файл, оставшийся в группе один, дальше не читается
ChunkVector<ChunkVector<boost::filesystem::path>>
findDuplicates(const ChunkVector<boost::filesystem::path>& files, 
               std::uintmax_t size,
               std::size_t blockSize, 
               HashFunction hash);