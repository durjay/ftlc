// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once
#include "front/lexer.h"
#include "front/packet_headers.h"

namespace Ftl {

struct PreprocessedText {
    const char* input = nullptr;
    const Vec<LineMapEntry>* map = nullptr;
    bool markers = true;
    StringView text;
    Vec<usize> line_starts;
    String out;
    UnorderedMap<StringView, Vec<const LexResult::LineMark*>> file_marks;

    void index_marks(const LexResult& lx) {
        for (const LexResult::LineMark& m : lx.line_marks) {
            const LineMapEntry* f = map ? line_map_find(map, m.from) : nullptr;
            file_marks[f ? StringView(f->file) : StringView()].push_back(&m);
        }
    }
    Pair<StringView, u32> where(u32 line) const {
        const LineMapEntry* e = map ? line_map_find(map, line) : nullptr;
        StringView file = e && e->file != "-" ? StringView(e->file) : StringView(input);
        i64 l = e ? i64{e->orig_line} + (line - e->first) : i64{line};
        const LexResult::LineMark* m = nullptr;
        if (auto at = file_marks.find(e ? StringView(e->file) : StringView()); at != file_marks.end()) {
            auto it = std::ranges::lower_bound(at->second, line, {}, &LexResult::LineMark::from);
            if (it != at->second.begin()) m = it[-1];
        }
        if (m) {
            l += m->delta;
            if (!m->file.empty()) file = m->file;
        }
        return {file, u32(max<i64>(l, 1))};
    }

    static bool word_char(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '$'
            || u8(c) >= 0x80;
    }
    static bool would_join(const Token& ta, StringView a, StringView b) {
        char x = a.back(), y = b.front();
        bool num = ta.kind == Tok::IntLit || ta.kind == Tok::FloatLit || ta.kind == Tok::PPNumber;
        if (word_char(x) && word_char(y)) return true;
        if (num && (y == '.' || y == '\'' || ((y == '+' || y == '-') && (x == 'e' || x == 'E' || x == 'p' || x == 'P'))))
            return true;
        if (x == '.' && y >= '0' && y <= '9') return true;
        if ((x == '"' || x == '\'') && word_char(y)) return true;
        if (ta.kind == Tok::Ident && (y == '"' || y == '\'')) return true;
        static const char* const pairs[] = {"++", "--", "+=", "-=", "->", "*=", "/=", "%=", "<<", "<=", "<:", "<%",
                                            ">>", ">=", "==", "!=", "&&", "&=", "||", "|=", "^=", "::", "##", "%>",
                                            "%:", ":>", "..", "/*", "//"};
        for (const char* p : pairs)
            if (p[0] == x && p[1] == y) return true;
        return false;
    }

    // The text has the structures that the program saw, so the #include lines must not insert them again. All macros are
    // expanded, so a macro name that is still there is the program's own.
    void keep_packet_headers(const LexResult& lx, usize base) {
        auto included = [&](const PacketLines& m) {
            return any_of(lx.includes, [&](const String& h) { return packet_header(m.headers, h) != nullptr; });
        };
        for (const PacketLines& m : packet_types)
            if (included(m)) out += "#define " + packet_guard(m) + "\n";
        UnorderedSet<u32> seen;
        for (const PacketLines& m : packet_macros) {
            if (!included(m)) continue;
            if (seen.empty())
                for (usize k = base; k < lx.tokens.size(); ++k)
                    if (lx.tokens[k].kind == Tok::Ident) seen.insert(lx.tokens[k].sym);
            for (StringView rest = m.lines; !rest.empty(); rest = rest.substr(rest.find('\n') + 1))
                if (StringView name = rest.substr(0, rest.find_first_of(" (")); seen.contains(interner().intern(name)))
                    packet_undef += "#undef " + String(name) + "\n";
        }
    }
    String packet_undef;

    void newline(bool& line_start) {
        out += '\n';
        line_start = true;
    }

    void write(LexResult& lx, usize base) {
        static const u32 sym_pragma = interner().intern("_Pragma"), sym_begin = interner().intern(packet_begin),
                         sym_end = interner().intern(packet_end);
        String cur_file;
        u32 cur_line = 0;
        bool line_start = true, resync = true;
        Pair<StringView, u32> here;
        u32 here_line = ~0u;
        index_marks(lx);
        const Token* prev = nullptr;
        String prev_text;
        if (markers) out += "# 1 \"" + escaped(input) + "\"\n";
        keep_packet_headers(lx, base);
        bool any = false;
        for (usize k = 0; k < lx.includes.size(); ++k) {
            const String& h = lx.includes[k];
            if (std::find(lx.includes.begin(), lx.includes.begin() + k, h)
                != lx.includes.begin() + k)
                continue;
            out += "#include <" + h + ">\n";
            any = true;
        }
        out += packet_undef;
        if (!any && markers) cur_file = input, cur_line = 1, resync = false;
        const Vec<Token>& ts = lx.tokens;
        for (usize k = base; k < ts.size(); ++k) {
            const Token& t = ts[k];
            if (t.kind == Tok::Eof) break;
            if (t.line != here_line) here = where(here_line = t.line);
            auto [file, line] = here;
            if (t.kind == Tok::Ident && t.sym == sym_pragma && k + 3 < ts.size() && ts[k + 1].kind == Tok::LParen
                && ts[k + 2].kind == Tok::StrLit && ts[k + 3].kind == Tok::RParen) {
                if (!line_start) newline(line_start);
                String s = spell_token(lx, ts[k + 2]), d;
                for (usize i = s.find('"') + 1; i + 1 < s.size(); ++i)
                    d += s[i] == '\\' && (s[i + 1] == '"' || s[i + 1] == '\\') ? s[++i] : s[i];
                out += "#pragma " + d;
                newline(line_start);
                k += 3;
                resync = true, prev = nullptr;
                continue;
            }
            if (t.kind == Tok::Ident && (t.sym == sym_begin || t.sym == sym_end)) {
                // Another compiler takes the structures from its own header.
                if (!line_start) newline(line_start);
                out += t.sym == sym_begin ? "#ifdef __FTLC__\n" : "#endif\n";
                resync = true, prev = nullptr;
                continue;
            }
            String text = t.kind == Tok::EmbedLit ? embed_text(lx, t) : spell_token(lx, t);
            text.insert(0, global_std_text(t));
            if (t.kind == Tok::Ident && prev && prev->line == t.line && prev->col == t.col && !line_start
                && (prev->kind == Tok::StrLit || prev->kind == Tok::CharLit || prev->kind == Tok::IntLit
                    || prev->kind == Tok::FloatLit)
                && text.starts_with("operator\"\"")) {
                prev_text = text.substr(10);
                out += prev_text;
                prev = &t;
                continue;
            }
            if (resync || file != StringView(cur_file) || line < cur_line || line > cur_line + 8) {
                if (!line_start) newline(line_start);
                if (markers) out += "# " + std::to_string(line) + " \"" + escaped(file) + "\"\n";
                cur_file = String(file), cur_line = line, resync = false;
            }
            if (!markers && cur_line < line) {
                if (!line_start) newline(line_start);
                cur_line = line;
            }
            while (cur_line < line) newline(line_start), ++cur_line;
            if (line_start) {
                u32 indent = min<u32>(first_col(t) > 0 ? first_col(t) - 1 : 0, 120);
                if (t.kind == Tok::Hash && indent == 0) indent = 1;
                out.append(indent, ' ');
            } else if (prev && !text.empty() && !prev_text.empty()) {
                bool gap = t.space || ((t.line != prev->line || t.col != prev->col) && blank_before(t));
                if (gap || would_join(*prev, prev_text, text)) out += ' ';
            }
            out += text;
            for (char c : text) cur_line += c == '\n';
            line_start = false;
            prev = &t;
            prev_text = std::move(text);
        }
        if (!line_start) out += '\n';
    }

    static u32 first_col(const Token& t) { return t.col - min(max(t.col, 1u) - 1, u32(global_std_text(t).size())); }
    bool blank_before(const Token& t) {
        if (line_starts.empty()) {
            line_starts.push_back(0);
            line_starts.push_back(0);
            for (usize k = 0; k < text.size(); ++k)
                if (text[k] == '\n') line_starts.push_back(k + 1);
        }
        if (t.line >= line_starts.size() || first_col(t) <= 1) return true;
        usize at = line_starts[t.line] + first_col(t) - 2;
        if (at >= text.size()) return true;
        char c = text[at];
        return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
    }

    static String embed_text(const LexResult& lx, const Token& t) {
        String r;
        for (char c : lx.strings[t.str]) r += (r.empty() ? "" : ",") + std::to_string(u8(c));
        return r;
    }
    static String escaped(StringView s) {
        String r;
        for (char c : s) {
            if (c == '"' || c == '\\') r += '\\';
            r += c;
        }
        return r;
    }
};

}
