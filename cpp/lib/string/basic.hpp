#pragma once

#include <base.hpp>

// string
char lower(char c) { return char(tolower((unsigned char)c)); }
string lower(string s) {
    for (char &c : s) {
        c = lower(c);
    }
    return s;
}
char upper(char c) { return char(toupper((unsigned char)c)); }
string upper(string s) {
    for (char &c : s) {
        c = upper(c);
    }
    return s;
}
/**
 * @brief 数字文字を対応する整数値に変換する。
 *
 * 例: '0' -> 0, '9' -> 9
 *
 * @param c 数字文字。
 * @return c - '0'。
 */
int ctoi(char c) { return c - '0'; }
int ord(char c) { return static_cast<unsigned char>(c); }
char chr(int x) { return static_cast<char>(x); }
