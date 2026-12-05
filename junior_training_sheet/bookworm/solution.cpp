#include <bits/stdc++.h>

typedef long long ll;

void init_io();
int solve(int, int, int, int);

int main() {
    init_io();

    int a, b, c, d;
    std::cin >> a >> b >> c >> d;

    int result = solve(a, b, c, d);

    std::cout << result << '\n';

    return 0;
}

void init_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

int solve(int a, int b, int c, int d) {
    if (c == d) {
        return a;
    }

    if (c < d) {
        return (d - c - 1) * (a + 2 * b) + 2 * b;
    } else {
        return (c - d + 1) * (a + 2 * b) - 2 * b;
    }
}
