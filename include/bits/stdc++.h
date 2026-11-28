// Local stand-in for GCC's <bits/stdc++.h>, for Apple clang / libc++ on macOS.
// Codeforces compiles with GCC, which has the real header, so this file is
// only ever used locally (cf adds include/ to the include path).
#ifndef CF_LOCAL_BITS_STDCXX_H
#define CF_LOCAL_BITS_STDCXX_H
#pragma once

// C library
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <cinttypes>
#include <climits>
#include <clocale>
#include <cmath>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>

// C++ library
#include <algorithm>
#include <array>
#include <atomic>
#include <bitset>
#include <chrono>
#include <complex>
#include <condition_variable>
#include <deque>
#include <exception>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <ios>
#include <iosfwd>
#include <iostream>
#include <istream>
#include <iterator>
#include <limits>
#include <list>
#include <locale>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <numeric>
#include <ostream>
#include <queue>
#include <random>
#include <ratio>
#include <regex>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <system_error>
#include <thread>
#include <tuple>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <valarray>
#include <vector>

// C++17 and later (each one only if this libc++ ships it)
#if __has_include(<any>)
#include <any>
#endif
#if __has_include(<charconv>)
#include <charconv>
#endif
#if __has_include(<optional>)
#include <optional>
#endif
#if __has_include(<string_view>)
#include <string_view>
#endif
#if __has_include(<variant>)
#include <variant>
#endif
#if __has_include(<memory_resource>)
#include <memory_resource>
#endif
#if __cplusplus >= 202002L
#include <barrier>
#include <bit>
#include <compare>
#include <concepts>
#include <coroutine>
#include <latch>
#include <numbers>
#include <ranges>
#include <semaphore>
#include <source_location>
#include <span>
#include <stop_token>
#include <version>
#if __has_include(<format>)
#include <format>
#endif
#endif
#if __cplusplus > 202002L
#if __has_include(<expected>)
#include <expected>
#endif
#if __has_include(<print>)
#include <print>
#endif
#if __has_include(<stdfloat>)
#include <stdfloat>
#endif
#endif

// libstdc++ extensions that Codeforces code often uses and libc++ lacks.
// They exist here only so the same source compiles locally; on Codeforces the
// real libstdc++ versions are used.
#if defined(_LIBCPP_VERSION)
namespace std {
// floor(log2(n)), like libstdc++'s std::__lg. Undefined for n == 0 (same as GCC).
constexpr int __lg(int n) { return 31 - __builtin_clz((unsigned)n); }
constexpr int __lg(unsigned n) { return 31 - __builtin_clz(n); }
constexpr int __lg(long n) { return 63 - __builtin_clzl((unsigned long)n); }
constexpr int __lg(unsigned long n) { return 63 - __builtin_clzl(n); }
constexpr int __lg(long long n) { return 63 - __builtin_clzll((unsigned long long)n); }
constexpr int __lg(unsigned long long n) { return 63 - __builtin_clzll(n); }
// libc++'s own std::__gcd only accepts unsigned types; these cover signed ones. Plain Euclid, exactly
// like libstdc++'s std::__gcd (no abs), and valid in every standard from C++11 up: plain `g++` on
// macOS defaults to C++14, where std::gcd doesn't exist yet.
constexpr int __gcd(int m, int n) { return n == 0 ? m : __gcd(n, m % n); }
constexpr long __gcd(long m, long n) { return n == 0 ? m : __gcd(n, m % n); }
constexpr long long __gcd(long long m, long long n) { return n == 0 ? m : __gcd(n, m % n); }
}  // namespace std
#endif

#endif  // CF_LOCAL_BITS_STDCXX_H
