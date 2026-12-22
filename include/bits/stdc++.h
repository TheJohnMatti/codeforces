// Local stand-in for GCC's <bits/stdc++.h>. Apple clang / libc++ has no such header at all;
// MinGW's libstdc++ does, and this file shadows it (cf puts include/ first on the include path),
// so the list below is a superset of the real header's. Codeforces always uses its own GCC copy.
#ifndef CF_LOCAL_BITS_STDCXX_H
#define CF_LOCAL_BITS_STDCXX_H
#pragma once

// C library
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfenv>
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
#include <forward_list>
#include <fstream>
#include <functional>
#include <future>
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
#include <scoped_allocator>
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

// C++14
#if __has_include(<shared_mutex>)
#include <shared_mutex>
#endif

// C++17 and later (each one only if this standard library ships it)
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
#if __has_include(<filesystem>)
#include <filesystem>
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
#if __has_include(<syncstream>)
#include <syncstream>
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
#if __has_include(<flat_map>)
#include <flat_map>
#endif
#if __has_include(<flat_set>)
#include <flat_set>
#endif
#if __has_include(<generator>)
#include <generator>
#endif
#if __has_include(<spanstream>)
#include <spanstream>
#endif
#if __has_include(<stacktrace>)
#include <stacktrace>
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
