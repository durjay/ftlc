// The container in `v[i][i++]` is chosen before its index is evaluated.
#include <string>
#include <vector>

using Rows = std::vector<std::vector<int>>;

struct Table {
    std::vector<int> a = {0, 1, 2}, b = {10, 11, 12};
    std::vector<int>* row = &a;
    int n = 0;
    int next() { return a[n++]; }
    int other() { return (*row)[(row = &b, 1)]; }
};

constexpr int folded() {
    Rows v = {{0, 1, 2}, {10, 11, 12}};
    int i = 0;
    return v[i][++i];
}
static_assert(folded() == 1);

Rows global = {{0, 1, 2}, {10, 11, 12}};
int at = 0;
int read_global = global[at][++at];

struct Item {
    int n = 0;
    std::vector<int> data;
};
static Item make_item(int& i) {
    i = 1;
    return {7, {1}};
}

int main() {
    Rows v = global;
    int i = 0;
    if (v[i][i++] != 0 || i != 1) return 1;
    i = 0;
    v[i][++i] = 5;
    v[i][--i] += 7;
    if (v[0][1] != 5 || v[1][0] != 17 || v[1][1] != 11) return 2;

    std::vector<int> rows[2] = {{0, 1, 2}, {10, 11, 12}};
    i = 0;
    if (rows[i][++i] != 1) return 3;
    std::vector<int>* p = rows;
    if ((*p)[(++p, 2)] != 2 || p != rows + 1) return 4;
    bool first = true;
    if ((first ? rows[0] : rows[1])[(first = false, 1)] != 1) return 5;

    Table t;
    if (t.next() != 0 || t.next() != 1 || t.other() != 1 || t.other() != 11) return 6;

    std::string s[2] = {"abc", "def"};
    i = 0;
    if (s[i][++i] != 'b') return 7;
    i = 0;
    s[i][++i] = 'X';
    if (s[0] != "aXc" || s[1] != "def") return 8;
    i = 0;
    s[i].append(++i, '!');
    i = 0;
    s[i].erase(++i, 1);
    i = 0;
    s[i].insert(++i, "--");
    if (s[0] != "a--c!" || s[1] != "def") return 9;
    i = 0;
    s[i].assign(s[++i]);
    if (s[0] != "def" || s[1] != "def") return 10;

    i = 0;
    auto by_at = [&c = s[i].at(++i)] { c = 'E'; };
    i = 0;
    auto by_index = [&c = s[i][i++]] { c = 'D'; };
    by_at(), by_index();
    if (s[0] != "DEf" || s[1] != "def") return 14;

    std::vector<int> x = {1, 2}, y = {3, 4, 5}, *q = &x;
    q->push_back((q = &y, 9));
    q = &x;
    q->emplace_back((q = &y, 8));
    if (x != std::vector{1, 2, 9, 8} || y.size() != 3) return 15;
    q = &x;
    if (q->at((q = &y, 3)) != 8) return 16;
    i = 0;
    rows[i].resize(++i + 4);
    if (rows[0].size() != 5 || rows[1].size() != 3) return 17;

    // The assigned value comes before the object and the index.
    std::vector<std::vector<Item>> items(2, std::vector<Item>(2));
    i = 0;
    items[i].at(i++) = make_item(i);
    if (items[1][1].n != 7 || items[0][0].n || items[0][1].n) return 18;

    std::vector<int> grow = {1, 2, 3};
    if (grow[(grow.push_back(4), 3)] != 4 || grow.at((grow.push_back(5), 4)) != 5) return 11;
    std::vector<std::vector<bool>> bits = {{false, false}, {true, true}};
    i = 0;
    if (bits[i][++i]) return 12;
    return read_global == 1 ? 0 : 13;
}
