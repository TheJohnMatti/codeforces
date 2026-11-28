// Local-only debug printing. Only compiled when LOCAL is defined (cf always defines it);
// on Codeforces the template's #else branch turns dbg(...) into nothing.
//
//   dbg(n, v, mp);        ->  [a.cpp:17] n = 5 | v = [1, 2, 3] | mp = {1: 2, 3: 4}
//   dbgarr(a, n);         ->  [a.cpp:18] a[0..5) = [1, 2, 3, 4, 5]
//
// Prints to stderr, so it never changes your stdout answer. Handles nested containers,
// pairs/tuples, maps, sets, stack/queue/priority_queue, bitset, __int128, optional and
// strings. Any type with an operator<< works too.
#pragma once
#include <bits/stdc++.h>
#include <unistd.h>

namespace cf_dbg {

template <class T> void out(std::ostream& os, const T& x);

inline std::string i128_str(unsigned __int128 v) {
    if (v == 0) return "0";
    std::string s;
    while (v) s += char('0' + int(v % 10)), v /= 10;
    return std::string(s.rbegin(), s.rend());
}

template <class T> concept Streamable = requires(std::ostream& os, const T& x) { os << x; };
template <class T> concept Range = requires(const T& x) { std::begin(x); std::end(x); };
template <class T> concept TupleLike = requires { std::tuple_size<T>::value; };
template <class T> concept Adaptor = requires(T x) { x.pop(); typename T::container_type; };

template <class T> void out_range(std::ostream& os, const T& r) {
    using E = std::decay_t<decltype(*std::begin(r))>;
    constexpr bool is_map = TupleLike<E> && requires { typename T::mapped_type; };
    os << (is_map || requires { typename T::key_type; } ? '{' : '[');
    bool first = true;
    for (const auto& e : r) {
        if (!first) os << ", ";
        first = false;
        if constexpr (is_map) out(os, std::get<0>(e)), os << ": ", out(os, std::get<1>(e));
        else out(os, e);
    }
    os << (is_map || requires { typename T::key_type; } ? '}' : ']');
}

template <class T> void out(std::ostream& os, const T& x) {
    if constexpr (std::is_same_v<T, bool>) os << (x ? "true" : "false");
    else if constexpr (std::is_same_v<T, char>) os << '\'' << x << '\'';
    else if constexpr (std::is_same_v<T, __int128>) os << (x < 0 ? "-" : "") << i128_str(x < 0 ? -(unsigned __int128)x : (unsigned __int128)x);
    else if constexpr (std::is_same_v<T, unsigned __int128>) os << i128_str(x);
    else if constexpr (std::is_convertible_v<const T&, std::string_view>) os << '"' << std::string_view(x) << '"';
    else if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) {
        if constexpr (std::is_enum_v<T>) os << (long long)x;
        else os << x;
    }
    else if constexpr (requires { x.to_string(); x.count(); x.size(); }) os << x.to_string();  // bitset
    else if constexpr (requires { x.has_value(); *x; } && !Range<T>) {                     // optional
        if (x.has_value()) out(os, *x); else os << "nullopt";
    }
    else if constexpr (Range<T>) out_range(os, x);
    else if constexpr (Adaptor<T>) {  // stack / queue / priority_queue: print a copy, front first
        T c = x;
        os << '<';
        for (bool first = true; !c.empty(); first = false) {
            if (!first) os << ", ";
            if constexpr (requires { c.top(); }) out(os, c.top()); else out(os, c.front());
            c.pop();
        }
        os << '>';
    }
    else if constexpr (TupleLike<T>) {
        os << '(';
        std::apply([&](const auto&... e) { int i = 0; ((os << (i++ ? ", " : ""), out(os, e)), ...); }, x);
        os << ')';
    }
    else if constexpr (Streamable<T>) os << x;
    else os << "<?>";
}

inline std::vector<std::string> split_names(const char* s) {
    std::vector<std::string> names;
    std::string cur;
    int depth = 0;
    bool in_str = false;
    char quote = 0;
    for (const char* p = s; *p; ++p) {
        char c = *p;
        if (in_str) {
            cur += c;
            if (c == '\\' && p[1]) cur += *++p;
            else if (c == quote) in_str = false;
            continue;
        }
        if (c == '"' || c == '\'') in_str = true, quote = c;
        if (c == '(' || c == '[' || c == '{') ++depth;
        if (c == ')' || c == ']' || c == '}') --depth;
        if (c == ',' && depth == 0) {
            names.push_back(cur);
            cur.clear();
            continue;
        }
        if (!(cur.empty() && c == ' ')) cur += c;
    }
    names.push_back(cur);
    return names;
}

inline bool color() {
    static const bool on = isatty(2) && !getenv("NO_COLOR");
    return on;
}

template <class... Ts> void print(const char* file, int line, const char* names, const Ts&... xs) {
    std::ostringstream os;
    auto ns = split_names(names);
    os << (color() ? "\033[2m" : "") << '[' << file << ':' << line << "] " << (color() ? "\033[0m" : "");
    int i = 0;
    ((os << (i ? " | " : "") << (color() ? "\033[36m" : "") << (i < (int)ns.size() ? ns[i] : "?") << (color() ? "\033[0m" : "") << " = ", out(os, xs), ++i), ...);
    os << '\n';
    std::cerr << os.str() << std::flush;
}

template <class It> void print_arr(const char* file, int line, const char* name, It first, long long n) {
    std::ostringstream os;
    os << (color() ? "\033[2m" : "") << '[' << file << ':' << line << "] " << (color() ? "\033[0m" : "");
    os << (color() ? "\033[36m" : "") << name << "[0.." << n << ')' << (color() ? "\033[0m" : "") << " = [";
    for (long long i = 0; i < n; ++i, ++first) {
        if (i) os << ", ";
        out(os, *first);
    }
    os << "]\n";
    std::cerr << os.str() << std::flush;
}

template <class T> auto first_of(T& a) {
    if constexpr (std::is_array_v<T> || std::is_pointer_v<T>) return &a[0];
    else return std::begin(a);
}

}  // namespace cf_dbg

#ifdef __FILE_NAME__
#define CF_DBG_FILE __FILE_NAME__
#else
#define CF_DBG_FILE __FILE__
#endif

#define dbg(...) cf_dbg::print(CF_DBG_FILE, __LINE__, #__VA_ARGS__ __VA_OPT__(,) __VA_ARGS__)
#define dbgarr(a, n) cf_dbg::print_arr(CF_DBG_FILE, __LINE__, #a, cf_dbg::first_of(a), (n))
