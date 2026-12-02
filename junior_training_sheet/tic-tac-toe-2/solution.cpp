#include <bits/stdc++.h>

typedef long long ll;

void init_io();
bool is_end(const std::string &);
void get_valid_boards(std::unordered_set<std::string> &);

int main() {
    init_io();

    std::unordered_set<std::string> valid_boards;
    get_valid_boards(valid_boards);

    std::string board;
    while (std::cin >> board) {
        if (board == "end") {
            break;
        }

        std::string result =
            (valid_boards.find(board) != valid_boards.end() && is_end(board))
                ? "valid"
                : "invalid";

        std::cout << result << '\n';
    }

    return 0;
}

void init_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

bool is_end(const std::string &board) {
    bool full = true;
    for (int i = 0; i < 9; i++) {
        if (board[i] == '.') {
            full = false;
            break;
        }
    }

    if (full) {
        return true;
    }

    bool row0 = board[0] != '.' && board[0] == board[1] && board[0] == board[2];
    bool row1 = board[3] != '.' && board[3] == board[4] && board[3] == board[5];
    bool row2 = board[6] != '.' && board[6] == board[7] && board[6] == board[8];

    bool row = row0 || row1 || row2;
    if (row) {
        return true;
    }

    bool col0 = board[0] != '.' && board[0] == board[3] && board[0] == board[6];
    bool col1 = board[1] != '.' && board[1] == board[4] && board[1] == board[4];
    bool col2 = board[2] != '.' && board[2] == board[5] && board[2] == board[8];

    bool col = col0 || col1 || col2;
    if (col) {
        return true;
    }

    bool diag0 =
        board[0] != '.' && board[0] == board[4] && board[0] == board[8];
    bool diag1 =
        board[2] != '.' && board[2] == board[4] && board[2] == board[6];

    bool diag = diag0 || diag1;
    if (diag) {
        return true;
    }

    return false;
}

void get_valid_boards(std::unordered_set<std::string> &valid_baords) {
    std::unordered_set<std::string> valid_boards;
    std::string config = ".........";

    // second value true -> Player 'X', else player 'O'
    std::queue<std::pair<std::string, bool>> container;
    container.emplace(config, true);

    while (!container.empty()) {
        auto front = container.front();
        std::string curr_config = front.first;
        bool is_x = front.second;

        container.pop();

        if (is_end(curr_config)) {
            continue;
        }

        for (int i = 0; i < 9; i++) {
            if (curr_config[i] != '.') {
                continue;
            }

            std::string new_config = curr_config;
            new_config[i] = is_x ? 'X' : 'O';
            if (valid_boards.find(new_config) == valid_boards.end()) {
                valid_boards.emplace(new_config);
                container.emplace(new_config, !is_x);
            }
        }
    }
}
