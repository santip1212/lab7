#pragma once

#include <string>
#include <vector>

// Паттерн «Стратегия»: алгоритм хэширования выбирается при запуске
using HashFunction = std::string (*)(const std::vector<char>&);

std::string hashCrc32(const std::vector<char>& block);
std::string hashMd5(const std::vector<char>& block);