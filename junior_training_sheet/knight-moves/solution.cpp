#include <bits/stdc++.h>
#include <cassert>

typedef long long ll;

class cell {
  private:
    int row;
    int col;

  public:
    cell(int, int);
    cell(const std::string &);
    cell(const cell &, int);

    [[nodiscard]] int get_row() const;
    [[nodiscard]] int get_col() const;
    [[nodiscard]] bool valid() const;
    bool operator==(const cell &) const;
};

const int SIZE = 8;
const int NEIGHBORS = 8;
const std::array<int, NEIGHBORS> dr = {-2, -1, 1, 2, 2, 1, -1, -2};
const std::array<int, NEIGHBORS> dc = {1, 2, 2, 1, -1, -2, -2, -1};

void init_io();
int min_moves(const std::string &, const std::string &);
bool get_visited(const std::vector<std::vector<bool>> &, const cell &);
void set_visited(std::vector<std::vector<bool>> &, const cell &, bool);

int main() {
    init_io();

    std::string start, end;
    while (std::cin >> start >> end) {
        int moves = min_moves(start, end);

        std::cout << "To get from " << start << " to " << end << " takes "
                  << moves << " knight moves.\n";
    }

    return 0;
}

void init_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

int min_moves(const std::string &start, const std::string &end) {
    cell start_cell(start);
    cell end_cell(end);

    std::vector<std::vector<bool>> visited(SIZE, std::vector<bool>(SIZE));
    std::queue<std::pair<cell, int>> container;
    container.emplace(start_cell, 0);

    while (!container.empty()) {
        auto front = container.front();
        auto curr_cell = front.first;
        auto dist = front.second;

        container.pop();

        if (curr_cell == end_cell) {
            return dist;
        }

        if (get_visited(visited, curr_cell)) {
            continue;
        }

        set_visited(visited, curr_cell, true);

        for (int i = 0; i < NEIGHBORS; i++) {
            cell neighbor(curr_cell, i);
            if (!neighbor.valid() || get_visited(visited, neighbor)) {
                continue;
            }

            container.emplace(neighbor, dist + 1);
        }
    }

    return 0;
}

bool get_visited(const std::vector<std::vector<bool>> &visited, const cell &c) {
    assert(c.valid());
    return visited[c.get_row()][c.get_col()];
}
void set_visited(std::vector<std::vector<bool>> &visited, const cell &c,
                 bool val) {
    assert(c.valid());
    visited[c.get_row()][c.get_col()] = val;
}

cell::cell(int row, int col) {
    this->row = row;
    this->col = col;
}

cell::cell(const std::string &desc) {
    assert(desc.length() == 2);
    assert(desc[1] >= '1' && desc[1] <= '8');
    assert(desc[0] >= 'a' && desc[0] <= 'h');

    row = desc[1] - '1';
    col = desc[0] - 'a';
}

cell::cell(const cell &other, int dir) {
    assert(dir >= 0 && dir < 8);

    row = other.row + dr[dir];
    col = other.col + dc[dir];
}

[[nodiscard]] int cell::get_row() const { return row; }
[[nodiscard]] int cell::get_col() const { return col; }

[[nodiscard]] bool cell::valid() const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

bool cell::operator==(const cell &other) const {
    return (row == other.row && col == other.col);
}
