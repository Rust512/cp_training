#include <bits/stdc++.h>

typedef long long ll;

void init_io();
void solve(int);
bool is_win(const std::string &);

int main() {
    init_io();
    int t;
    std::cin >> t;

    for (int i = 1; i <= t; i++) {
        solve(i);
    }
    return 0;
}

void init_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

void solve(int case_id) {
    std::string board;

    for (int i = 0; i < 3; i++) {
        std::string row;
        std::cin >> row;

        board.append(row);
    }

    std::string config = ".........";

    std::queue<std::pair<std::string, bool>> container;
    container.emplace(config, true);

    std::string answer = "no";

    while (!container.empty()) {
        auto front_val = container.front();
        std::string curr_config = front_val.first;
        bool is_curr_player = front_val.second;
        container.pop();

        if (curr_config == board) {
            answer = "yes";
            break;
        }

        if (is_win(curr_config)) {
            continue;
        }

        for (int i = 0; i < 9; i++) {
            if (curr_config[i] != '.') {
                continue;
            }

            curr_config[i] = is_curr_player ? 'X' : 'O';

            if (curr_config[i] == board[i]) {
                container.emplace(curr_config, !is_curr_player);
            }

            curr_config[i] = '.';
        }
    }

    std::cout << answer << '\n';
}

bool is_win(const std::string &board) {
    bool row0 =
        board[0] != '.' && (board[0] == board[1] && board[0] == board[2]);
    bool row1 =
        board[3] != '.' && (board[3] == board[4] && board[3] == board[5]);
    bool row2 =
        board[6] != '.' && (board[6] == board[7] && board[6] == board[8]);

    bool row = row0 || row1 || row2;

    bool col0 =
        board[0] != '.' && (board[0] == board[3] && board[0] == board[6]);
    bool col1 =
        board[1] != '.' && (board[1] == board[4] && board[1] == board[7]);
    bool col2 =
        board[2] != '.' && (board[2] == board[5] && board[2] == board[8]);

    bool col = col0 || col1 || col2;

    bool diag0 =
        board[0] != '.' && (board[0] == board[4] && board[0] == board[8]);
    bool diag1 =
        board[2] != '.' && (board[2] == board[4] && board[2] == board[6]);

    bool diag = diag0 || diag1;

    return row || col || diag;
}
