#pragma once
#undef _GLIBCXX_DEBUG
#include <bits/stdc++.h>
using namespace std;

// header to print data structures easily :)

// =====================================================================
// All custom formatting lives in namespace dbg so it never collides
// with std::to_string. Overloads for int/long/etc. just forward to
// std::to_string (qualified, unambiguous); double/float get their own
// precision-controlled formatting. Everything else is a straight
// unqualified `to_string(...)` call, which resolves within this
// namespace with no ambiguity anywhere.
// =====================================================================
namespace dbg {

// ---- forward declarations (needed for recursive/mutual calls) -------
template <typename A, typename B>
string to_string(const pair<A, B>& p);
template <typename... Args>
string to_string(const tuple<Args...>& t);
template <typename K, typename V>
string to_string(const map<K, V>& m);
template <typename K, typename V>
string to_string(const unordered_map<K, V>& m);
template <typename K, typename V>
string to_string(const multimap<K, V>& m);
template <typename T>
string to_string(const optional<T>& o);
template <typename... Ts>
string to_string(const variant<Ts...>& v);
template <typename A>
string to_string(A v);

// ---- numeric types: forward to std::to_string except float/double ---
string to_string(int x) { return std::to_string(x); }
string to_string(long x) { return std::to_string(x); }
string to_string(long long x) { return std::to_string(x); }
string to_string(unsigned x) { return std::to_string(x); }
string to_string(unsigned long x) { return std::to_string(x); }
string to_string(unsigned long long x) { return std::to_string(x); }
string to_string(long double x) { return std::to_string(x); }

string to_string(double x) {
    ostringstream oss;
    oss << fixed << setprecision(4) << x;
    return oss.str();
}
string to_string(float x) {
    return to_string((double)x);
}

// ---- basic types -----------------------------------------------------
string to_string(const string& s) {
    return '"' + s + '"';
}
string to_string(const char* s) {
    return to_string((string)s);
}
string to_string(char c) {
    return string("'") + c + "'";
}
string to_string(bool b) {
    return b ? "1" : "0";
}

// ---- vector<bool> - proxy references, no real T& ---------------------
string to_string(const vector<bool>& v) {
    string res = "{";
    for (size_t i = 0; i < v.size(); i++) {
        if (i) res += ", ";
        res += to_string((bool)v[i]);
    }
    res += "}";
    return res;
}

// ---- bitset -----------------------------------------------------------
template <size_t N>
string to_string(const bitset<N>& v) {
    string res;
    for (size_t i = 0; i < N; i++) res += static_cast<char>('0' + v[i]);
    return res;
}

// ---- pointers (nullptr-safe, prints address) --------------------------
// NOTE: const char* / char* are matched by the exact overloads above,
// so this template is only picked for other pointer types.
template <typename T>
string to_string(T* p) {
    if (!p) return "nullptr";
    ostringstream oss;
    oss << "0x" << hex << reinterpret_cast<uintptr_t>(p);
    return oss.str();
}

// ---- complex numbers ----------------------------------------------------
template <typename T>
string to_string(const complex<T>& c) {
    return to_string(make_pair(c.real(), c.imag()));
}

// ---- optional / variant (C++17) ---------------------------------------
template <typename T>
string to_string(const optional<T>& o) {
    return o.has_value() ? to_string(*o) : string("nullopt");
}
template <typename... Ts>
string to_string(const variant<Ts...>& v) {
    return visit([](const auto& x) { return to_string(x); }, v);
}

// ---- generic container (anything with begin/end: vector, set, deque,
//      unordered_set, multiset, array, ...) -----------------------------
template <typename A>
string to_string(A v) {
    bool first = true;
    string res = "{";
    for (const auto& x : v) {
        if (!first) res += ", ";
        first = false;
        res += to_string(x);
    }
    res += "}";
    return res;
}

// ---- maps get "key: value" formatting instead of "(key, value)" -------
template <typename K, typename V>
string to_string(const map<K, V>& m) {
    string res = "{";
    bool first = true;
    for (const auto& [k, val] : m) {
        if (!first) res += ", ";
        first = false;
        res += to_string(k) + ": " + to_string(val);
    }
    res += "}";
    return res;
}
template <typename K, typename V>
string to_string(const unordered_map<K, V>& m) {
    string res = "{";
    bool first = true;
    for (const auto& [k, val] : m) {
        if (!first) res += ", ";
        first = false;
        res += to_string(k) + ": " + to_string(val);
    }
    res += "}";
    return res;
}
template <typename K, typename V>
string to_string(const multimap<K, V>& m) {
    string res = "{";
    bool first = true;
    for (const auto& [k, val] : m) {
        if (!first) res += ", ";
        first = false;
        res += to_string(k) + ": " + to_string(val);
    }
    res += "}";
    return res;
}

// ---- pair / tuple -------------------------------------------------------
template <typename A, typename B>
string to_string(const pair<A, B>& p) {
    return "(" + to_string(p.first) + ", " + to_string(p.second) + ")";
}
template <typename... Args>
string to_string(const tuple<Args...>& t) {
    string res = "(";
    bool first = true;
    apply(
        [&](const auto&... args) {
            ((res += (first ? "" : ", ") + to_string(args), first = false), ...);
        },
        t);
    res += ")";
    return res;
}

// ---- container adaptors: stack / queue / priority_queue have NO
//      iterators, so the generic template above fails to compile on
//      them. These take a copy (debug_out takes args by value anyway)
//      and drain it into a vector. -------------------------------------
template <typename T, typename Container>
string to_string(stack<T, Container> st) {
    vector<T> v;
    while (!st.empty()) {
        v.push_back(st.top());
        st.pop();
    }
    reverse(v.begin(), v.end());
    return to_string(v);
}
template <typename T, typename Container>
string to_string(queue<T, Container> q) {
    vector<T> v;
    while (!q.empty()) {
        v.push_back(q.front());
        q.pop();
    }
    return to_string(v);
}
template <typename T, typename Container>
string to_string(deque<T, Container> dq) {
    // deque already has begin/end and would work via the generic
    // template, but it's included explicitly here for clarity/speed.
    return to_string(vector<T>(dq.begin(), dq.end()));
}
template <typename T, typename Container, typename Compare>
string to_string(priority_queue<T, Container, Compare> pq) {
    vector<T> v;
    while (!pq.empty()) {
        v.push_back(pq.top());
        pq.pop();
    }
    return to_string(v);
}

// ---- variadic debug_out --------------------------------------------------
void debug_out() {
    cerr << endl;
}
template <typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << " " << to_string(H);
    debug_out(T...);
}

// =====================================================================
// Matrix / grid printing: one row per line instead of one giant
// {{...},{...}} blob. This is the thing flat to_string() is bad at.
// =====================================================================

// 2D numeric/generic matrix, column-aligned.
template <typename A>
void print_matrix(const vector<vector<A>>& mat, const string& name = "") {
    if (!name.empty()) cerr << name << " (" << mat.size() << " x "
                             << (mat.empty() ? 0 : mat[0].size()) << "):\n";
    vector<vector<string>> cells(mat.size());
    size_t width = 0;
    for (size_t i = 0; i < mat.size(); i++) {
        cells[i].reserve(mat[i].size());
        for (const auto& x : mat[i]) {
            string s = to_string(x);
            width = max(width, s.size());
            cells[i].push_back(std::move(s));
        }
    }
    int idxWidth = mat.empty() ? 1 : (int)to_string((long long)mat.size() - 1).size();
    for (size_t i = 0; i < cells.size(); i++) {
        cerr << "  [" << setw(idxWidth) << i << "] ";
        for (const auto& s : cells[i]) cerr << setw((int)width + 1) << s;
        cerr << "\n";
    }
}

// Character grid (vector<string>), printed row-by-row with no braces —
// the common case for maze/board problems.
void print_grid(const vector<string>& g, const string& name = "") {
    if (!name.empty()) cerr << name << " (" << g.size() << " x "
                             << (g.empty() ? 0 : g[0].size()) << "):\n";
    int idxWidth = g.empty() ? 1 : (int)to_string((long long)g.size() - 1).size();
    for (size_t i = 0; i < g.size(); i++)
        cerr << "  [" << setw(idxWidth) << i << "] " << g[i] << "\n";
}

// =====================================================================
// Raw C-style arrays / pointers with an explicit length. Ordinary
// to_string() can't know the length of a raw pointer, so these are
// separate helpers rather than to_string overloads.
// =====================================================================
template <typename T>
string to_string_arr(const T* arr, int n) {
    string res = "{";
    for (int i = 0; i < n; i++) {
        if (i) res += ", ";
        res += to_string(arr[i]);
    }
    res += "}";
    return res;
}

template <typename T>
void print_matrix_arr(const T* const* arr, int n, int m, const string& name = "") {
    if (!name.empty()) cerr << name << " (" << n << " x " << m << "):\n";
    vector<vector<string>> cells(n);
    size_t width = 0;
    for (int i = 0; i < n; i++) {
        cells[i].reserve(m);
        for (int j = 0; j < m; j++) {
            string s = to_string(arr[i][j]);
            width = max(width, s.size());
            cells[i].push_back(std::move(s));
        }
    }
    int idxWidth = (int)to_string((long long)max(n - 1, 0)).size();
    for (int i = 0; i < n; i++) {
        cerr << "  [" << setw(idxWidth) << i << "] ";
        for (const auto& s : cells[i]) cerr << setw((int)width + 1) << s;
        cerr << "\n";
    }
}

}  // namespace dbg

// ---- macros (global scope, dispatch into namespace dbg) -------------
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:", dbg::debug_out(__VA_ARGS__)
#define debug_matrix(x) dbg::print_matrix(x, #x)
#define debug_grid(x) dbg::print_grid(x, #x)
#define debug_arr(arr, n) cerr << "[" << #arr << "]: " << dbg::to_string_arr(arr, n) << endl
#define debug_arr2d(arr, n, m) dbg::print_matrix_arr(arr, n, m, #arr)
