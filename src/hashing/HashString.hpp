/*
 * d4
 * Copyright (C) 2020  Univ. Artois & CNRS
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301 USA
 */
#pragma once

#include <sys/types.h>

#include <cstddef>
#include <functional>
#include <iostream>
#include <string_view>
#include <typeinfo>

namespace d4 {
class HashString {
  // Portable byte hash. The original used libstdc++'s internal std::_Hash_bytes
  // (MurmurHash2), which is absent under libc++ (macOS). std::hash<string_view>
  // is an equally well-distributed byte hash; the exact value is irrelevant
  // because it is only used for cache bucketing (entries are compared for
  // equality), so counts are unaffected.
  static inline unsigned hashBytes(const void *key, std::size_t len) {
    return static_cast<unsigned>(std::hash<std::string_view>{}(
        std::string_view(static_cast<const char *>(key), len)));
  }  // hashBytes

 public:
  inline unsigned hash(char *key, unsigned len) {
    return hashBytes(key, len);
  }  // hash

  inline unsigned hash(char *key, unsigned len, u_int64_t info) {
    unsigned dataHash = hashBytes(key, len);
    unsigned infoHash = hashBytes(&info, sizeof(u_int64_t));
    return dataHash ^
           (infoHash + 0x9e3779b9 + (dataHash << 6) + (dataHash >> 2));
  }  // hash
};
}  // namespace d4
