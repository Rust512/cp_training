#include <bits/stdc++.h>
#include <cassert>
#include <queue>
#include <unordered_set>

typedef long long ll;

const int DIRS = 8;
const int MAX = 1e9;
const std::array<int, DIRS> DR{-1, -1, 0, 1, 1, 1, 0, -1};
const std::array<int, DIRS> DC{0, 1, 1, 1, 0, -1, -1, -1};

class cell {
  private:
    int row;
    int col;

  public:
    cell(int, int);
    cell(const cell &, int);
    [[nodiscard]] int get_row() const;
    [[nodiscard]] int get_col() const;
    [[nodiscard]] bool valid() const;
    [[nodiscard]] ll get_hash_val() const;

    bool operator==(const cell &) const;
};

void init_io();
bool valid(const cell &,
           const std::unordered_map<int, std::vector<std::pair<int, int>>> &);
int find_shortest_distance(
    const cell &, const cell &,
    const std::unordered_map<int, std::vector<std::pair<int, int>>> &);

template <> struct std::hash<cell> {
    std::size_t operator()(const cell &c) const noexcept {
        return std::hash<ll>{}(c.get_hash_val());
    }
};

int main() {
    init_io();

    int x0, y0, x1, y1;
    std::cin >> x0 >> y0 >> x1 >> y1;

    cell start(x0, y0);
    cell end(x1, y1);

    int n;
    std::cin >> n;

    std::unordered_map<int, std::vector<std::pair<int, int>>> row_map;

    for (int i = 0; i < n; i++) {
        int r, a, b;
        std::cin >> r >> a >> b;
        row_map[r].emplace_back(a, b);
    }

    int shortest_dist = find_shortest_distance(start, end, row_map);

    std::cout << shortest_dist << '\n';

    return 0;
}

void init_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

int find_shortest_distance(
    const cell &start, const cell &end,
    const std::unordered_map<int, std::vector<std::pair<int, int>>> &row_map) {
    std::queue<std::pair<cell, int>> container;
    container.emplace(start, 0);

    std::unordered_set<cell> visited;

    while (!container.empty()) {
        auto front = container.front();
        cell curr_cell = front.first;
        int curr_dist = front.second;

        container.pop();

        if (curr_cell == end) {
            return curr_dist;
        }

        if (visited.find(curr_cell) != visited.end()) {
            continue;
        }

        visited.emplace(curr_cell);

        for (int d = 0; d < DIRS; d++) {
            cell neighbor(curr_cell, d);
            if (!neighbor.valid() ||
                (visited.find(neighbor) != visited.end()) ||
                !valid(neighbor, row_map)) {
                continue;
            }

            container.emplace(neighbor, curr_dist + 1);
        }
    }

    return -1;
}

bool valid(
    const cell &c,
    const std::unordered_map<int, std::vector<std::pair<int, int>>> &row_map) {
    int row = c.get_row();
    int col = c.get_col();

    if (row_map.find(row) == row_map.end()) {
        return false;
    }

    for (auto entry : row_map.at(row)) {
        if (entry.first <= col && entry.second >= col) {
            return true;
        }
    }

    return false;
}

cell::cell(int row, int col) {
    this->row = row;
    this->col = col;
}

cell::cell(const cell &other, int d) {
    assert(d >= 0 && d < DIRS);
    row = other.row + DR[d];
    col = other.col + DC[d];
}

[[nodiscard]] int cell::get_row() const { return row; }

[[nodiscard]] int cell::get_col() const { return col; }

[[nodiscard]] bool cell::valid() const {
    return row >= 1 && row <= MAX && col >= 1 && col <= MAX;
}

[[nodiscard]] ll cell::get_hash_val() const {
    return 1LL * 1e9 * (row - 1) + 1LL * col;
}

bool cell::operator==(const cell &other) const {
    return other.row == row && other.col == col;
}
