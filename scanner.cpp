#include "scanner.hpp"

#include <algorithm>
#include <iostream>


namespace {

boost::regex maskToRegex(const std::string& mask) {
    std::string expr;
    for (char c : mask) {
        if (c == '*') expr += ".*";
        else if (c == '?') expr += '.';
        else if (std::string(".^$|()[]{}+\\").find(c) != std::string::npos) expr += std::string("\\") + c;
        else expr += c;
    }
    return boost::regex(expr, boost::regex::icase);
}

}  

Scanner::Scanner(const std::vector<std::string>& exclude, int level,
                 std::uintmax_t minSize, const std::vector<std::string>& masks)
    : level_(level), minSize_(minSize) {
    for (const auto& dir : exclude) {
        boost::system::error_code ec;
        const boost::filesystem::path path = boost::filesystem::canonical(dir, ec);
        if (!ec) exclude_.insert(path);
    }
    for (const auto& mask : masks) masks_.push_back(maskToRegex(mask));
}

void Scanner::scan(const std::string& dir) {
    boost::system::error_code ec;
    const boost::filesystem::path root = boost::filesystem::canonical(dir, ec);
    if (ec || !boost::filesystem::is_directory(root, ec)) {
        std::cerr << "bayan: нет такой директории: " << dir << '\n';
        return;
    }
    if (exclude_.count(root)) return;

    boost::filesystem::recursive_directory_iterator it(root, boost::filesystem::directory_options::skip_permission_denied, ec);
    const boost::filesystem::recursive_directory_iterator end;
    while (!ec && it != end) {
        const boost::filesystem::path path = it->path();
        boost::system::error_code entryError;
        if (boost::filesystem::is_directory(path, entryError)) {
            if (it.depth() >= level_ || exclude_.count(path))
                it.disable_recursion_pending();
        } else {
            addFile(path);
        }
        it.increment(ec);
    }
    if (ec) std::cerr << "bayan: ошибка обхода " << dir << ": " << ec.message() << '\n';
}

void Scanner::addFile(const boost::filesystem::path& path) {
    boost::system::error_code ec;
    if (boost::filesystem::is_symlink(path, ec) || !boost::filesystem::is_regular_file(path, ec)) return;
    const std::uintmax_t size = boost::filesystem::file_size(path, ec);
    if (ec || size < minSize_ || !matches(path.filename().string())) return;
    files_[size].push_back(path);  
}

bool Scanner::matches(const std::string& name) const {
    if (masks_.empty()) return true;
    return std::any_of(masks_.begin(), masks_.end(),
                       [&](const boost::regex& re) { return boost::regex_match(name, re); });
}
