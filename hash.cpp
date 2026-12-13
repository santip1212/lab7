#include "hash.hpp"

#include <boost/crc.hpp>
#include <boost/uuid/detail/md5.hpp>
#include <boost/algorithm/hex.hpp>

std::string hashCrc32(const std::vector<char>& block) {
    boost::crc_32_type crc;
    crc.process_bytes(block.data(), block.size());
    const auto value = crc.checksum();
    return std::to_string(value);
}

std::string hashMd5(const std::vector<char>& block) {
    boost::uuids::detail::md5 md5;
    md5.process_bytes(block.data(), block.size());
    boost::uuids::detail::md5::digest_type digest;
    md5.get_digest(digest);
    std::string res;
    res.reserve(32);
    boost::algorithm::hex_lower(digest, std::back_inserter(res));
    return res;
}
