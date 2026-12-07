#pragma once

#ifdef DEFINED_ONLY_IN_LOCAL

#include <atcoder/modint>
#include <cpp-dump/cpp-dump.hpp>

// ============================================================
// atcoder::modint に対する cpp-dump の拡張
// ============================================================

namespace cpp_dump::_detail {

// static_modint
template <int m>
inline std::string
export_var(const atcoder::static_modint<m> &mint, const std::string &indent,
           std::size_t last_line_length, std::size_t current_depth,
           bool fail_on_newline, const export_command &command) {
    return export_var(mint.val(), indent, last_line_length, current_depth,
                      fail_on_newline, command);
}

// dynamic_modint
template <int m>
inline std::string
export_var(const atcoder::dynamic_modint<m> &mint, const std::string &indent,
           std::size_t last_line_length, std::size_t current_depth,
           bool fail_on_newline, const export_command &command) {
    return export_var(mint.val(), indent, last_line_length, current_depth,
                      fail_on_newline, command);
}

} // namespace cpp_dump::_detail

// ============================================================
// デバッグ用マクロと出力設定
// ============================================================

// 任意個の変数・式をデバッグ出力する
#define debug(...) cpp_dump(__VA_ARGS__)

namespace cp = cpp_dump;

CPP_DUMP_SET_OPTION_GLOBAL(max_line_width, 80);

// ログのラベルにソースファイル名などの位置情報を表示
CPP_DUMP_SET_OPTION_GLOBAL(log_label_func, cp::log_label::filename());

// イテレータなど、間接参照可能な型の出力を有効に
CPP_DUMP_SET_OPTION_GLOBAL(enable_asterisk, true);

#else

// ============================================================
// 提出環境での処理
// ============================================================

#define debug(...)
#define CPP_DUMP_SET_OPTION(...)
#define CPP_DUMP_SET_OPTION_GLOBAL(...)
#define CPP_DUMP_DEFINE_EXPORT_OBJECT(...)
#define CPP_DUMP_DEFINE_EXPORT_ENUM(...)
#define CPP_DUMP_DEFINE_EXPORT_OBJECT_GENERIC(...)

#endif


