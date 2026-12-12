//  util.h - fungsi bantu (input dan pencocokan teks)
#ifndef UTIL_H
#define UTIL_H

#include <iostream>
#include <string>
using namespace std;

inline string toLowerStr(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    return s;
}

// Bandingkan teks tanpa peduli huruf besar/kecil
inline int sameText(const string& a, const string& b) {
    return toLowerStr(a) == toLowerStr(b);
}

inline string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// Baca bilangan bulat >= 0. Mengembalikan -1 jika tidak valid.
inline int readInt(const string& prompt) {
    string s = readLine(prompt);
    if (s.empty()) return -1;
    int v = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        v = v * 10 + (s[i] - '0');
        if (v > 100000) return -1;
    }
    return v;
}

// "dex" -> "Dex". Mengembalikan "" jika bukan stat valid.
inline string normalizeStat(const string& in) {
    string t = toLowerStr(in);
    if (t == "str") return "Str";
    if (t == "dex") return "Dex";
    if (t == "int") return "Int";
    if (t == "fai") return "Fai";
    if (t == "arc") return "Arc";
    return "";
}

// "b" -> 'B'. Mengembalikan '\0' jika bukan grade valid (S,A,B,C,D,E).
inline char normalizeGrade(const string& in) {
    if (in.size() != 1) return '\0';
    char g = in[0];
    if (g >= 'a' && g <= 'z') g = g - 'a' + 'A';
    string valid = "SABCDE";
    if (valid.find(g) == string::npos) return '\0';
    return g;
}

#endif
