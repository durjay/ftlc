// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

static i64 a64_system_word(StringView t) {
    using Name = Pair<StringView, u32>;
    static constexpr Name hints[] = {{"wfe", 2}, {"wfi", 3}, {"sev", 4}, {"sevl", 5}, {"csdb", 20}};
    static constexpr Name domains[] = {{"oshld", 1}, {"oshst", 2}, {"osh", 3}, {"nshld", 5}, {"nshst", 6}, {"nsh", 7},
        {"ishld", 9}, {"ishst", 10}, {"ish", 11}, {"ld", 13}, {"st", 14}, {"sy", 15}};
    for (auto [name, n] : hints)
        if (t == name) return 0xD503201F | n << 5;
    if (t.starts_with("dmb ") || t.starts_with("dsb "))
        for (auto [name, n] : domains)
            if (t.substr(4) == name) return (t[1] == 'm' ? 0xD50330BF : 0xD503309F) | n << 8;
    return -1;
}
static i64 a64_system_register(StringView t) {
    static constexpr Pair<StringView, u32> regs[] = {
        {"cntvct_el0", 0x1BE040}, {"cntvctss_el0", 0x1BE0C0}, {"cntpct_el0", 0x1BE020}, {"cntfrq_el0", 0x1BE000},
        {"tpidr_el0", 0x1BD040}, {"ctr_el0", 0x1B0020}, {"dczid_el0", 0x1B00E0}, {"midr_el1", 0x180000},
        {"fpcr", 0x1B4400}, {"fpsr", 0x1B4420}};
    for (auto [name, bits] : regs)
        if (t == name) return bits;
    return -1;
}
// One crc32 instruction; `t` is the template with its spaces and comments reduced, in its own case.
Stmt* Parser::a64_crc_asm(StringView t, const Vec<AsmOperand>& outs, const Vec<AsmOperand>& ins,
                          const Vec<String>& clobbers, SrcLoc loc) {
    usize sp = t.find(' ');
    i64 enc = sp == StringView::npos ? -1 : a64_crc_builtin("__builtin_aarch64_" + String(t.substr(0, sp)));
    if (enc < 0 || outs.size() != 1) return nullptr;
    const AsmOperand& out = outs[0];
    bool tied = out.con == "+r";
    if (!tied && out.con != "=r" && out.con != "=&r") return nullptr;
    auto fits = [this](Type* ty) { return (ty->is_integer() || ty->is_ptr()) && !is_i128(ty) && !ty->bitw; };
    const AsmOperand* same = tied ? &out : nullptr; // whose value the output's register holds at the start
    Vec<StringView> names = {out.name};
    for (const AsmOperand& o : ins) {
        if (!fits(o.e->ty) || (o.con != "r" && o.con != "0")) return nullptr;
        if (o.con == "0") {
            if (same || o.e->ty->size > out.e->ty->size) return nullptr;
            same = &o;
        }
        if (!o.name.empty() && contains(names, StringView(o.name))) return nullptr;
        names.push_back(o.name);
    }
    const AsmOperand* use[3] = {};
    StringView rest = t.substr(sp + 1);
    for (int k = 0; k < 3; ++k) {
        usize e = k < 2 ? rest.find(',') : rest.size();
        if (e == StringView::npos) return nullptr;
        StringView one = rest.substr(0, e);
        rest.remove_prefix(k < 2 ? e + 1 : e);
        bool wide = k == 2 && enc >> 4 == 8;
        if (one.starts_with(wide ? "%x" : "%w")) one.remove_prefix(2);
        else if (wide && one.starts_with("%")) one.remove_prefix(1);
        else return nullptr;
        for (usize j = 0; j < names.size(); ++j)
            if (one == std::to_string(j) || (!names[j].empty() && one == "[" + String(names[j]) + "]"))
                use[k] = j ? &ins[j - 1] : &out;
        if (k ? !use[k] : use[k] != &out) return nullptr;
        if (k && use[k] == &out && !(use[k] = same)) return nullptr;
    }
    Expr* l = out.e;
    if (!fits(l->ty) || l->ty->kind == TypeKind::Bool || !l->is_lvalue()) return nullptr;
    if (cxx()) check_read_only(l, "asm output");
    else c_check_read_only(l, "asm output");
    if (!cxx() && c_const_obj(l)) fatal(l->loc, "asm output is read-only");
    if (l->bit_width && has_effects(l)) return nullptr;
    if (l->kind == ExprKind::Var) l->var->written = true;
    Expr* all = has_effects(l) ? pin_address(l, loc) : nullptr;
    Vec<Var*> in; // each input is evaluated once, however often the template names it
    for (const AsmOperand& o : ins) {
        in.push_back(new_temp(long_type, loc));
        all = comma(all, assign(var_ref(in.back(), loc), cast(rvalue(o.e), long_type)));
    }
    auto get = [&](const AsmOperand* o) { return o == &out ? rvalue(l) : var_ref(in[usize(o - ins.data())], loc); };
    if (contains(clobbers, "memory")) all = comma(all, asm_expr(AsmOp::Barrier, 0, {}, loc));
    Expr* crc = asm_expr(AsmOp::A64General, enc, {get(use[1]), get(use[2])}, loc);
    return expr_stmt(cast(comma(all, assign(l, cast(crc, l->ty))), void_type), loc);
}
Stmt* Parser::a64_system_asm(StringView t, const Vec<AsmOperand>& outs, const Vec<AsmOperand>& ins, SrcLoc loc) {
    if (i64 w = a64_system_word(t); w >= 0 && outs.empty() && ins.empty())
        return expr_stmt(cast(asm_expr(AsmOp::A64Word, w, {}, loc), void_type), loc);
    bool sync = t.starts_with("isb mrs ");
    if (sync) t.remove_prefix(4);
    bool move = t.starts_with("mov ");
    bool read = move || t.starts_with("mrs "), write = t.starts_with("msr fp");
    const Vec<AsmOperand>& one = read ? outs : ins;
    if ((!read && !write) || one.size() != 1 || outs.size() + ins.size() != 1) return nullptr;
    const AsmOperand& o = one[0];
    usize comma_at = t.find(',');
    if (comma_at == StringView::npos || o.con != (read ? "=r" : "r") || !(o.e->ty->is_integer() || o.e->ty->is_ptr()) || is_i128(o.e->ty))
        return nullptr;
    StringView left = t.substr(4, comma_at - 4), right = t.substr(comma_at + 1), arg = read ? left : right;
    i64 reg = a64_system_register(read ? right : left);
    if (move ? right != "sp" : reg < 0) return nullptr;
    String name = "%[" + o.name + "]";
    ascii_lower(name);
    bool named = !o.name.empty() && (arg == name || (arg.starts_with("%x") && arg.substr(2) == name.substr(1)));
    if (arg != "%0" && arg != "%x0" && !named) return nullptr;
    if (write) return expr_stmt(cast(asm_expr(AsmOp::A64Word, 0xD5000000 | reg, {o.e}, loc), void_type), loc);
    if (!o.e->is_lvalue()) return nullptr;
    i64 word = move ? 0x910003E0 : 0xD5200000 | reg;
    Expr* get = assign(o.e, cast(asm_expr(AsmOp::A64Word, word, {}, loc), o.e->ty));
    return expr_stmt(cast(sync ? comma(asm_expr(AsmOp::Isb, 0, {}, loc), get) : get, void_type), loc);
}
