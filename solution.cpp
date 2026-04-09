#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m, n;
    if (!(cin >> m >> n)) return 0;

    vector<vector<int>> P(m, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> P[i][j];
        }
    }

    vector<vector<int>> N(3 * m, vector<int>(3 * n));

    for (int r = 0; r < 3 * m; ++r) {
        for (int c = 0; c < 3 * n; ++c) {
            if (r % 3 == 1 && c % 3 == 1) {
                N[r][c] = P[r / 3][c / 3];
            } else {
                int valA = -1;
                int valB = -1;

                // Check nearby centers
                int start_i = max(0, r / 3 - 1);
                int end_i = min(m - 1, r / 3 + 1);
                int start_j = max(0, c / 3 - 1);
                int end_j = min(n - 1, c / 3 + 1);

                for (int i = start_i; i <= end_i; ++i) {
                    for (int j = start_j; j <= end_j; ++j) {
                        int cr = 3 * i + 1;
                        int cc = 3 * j + 1;
                        int dist = abs(r - cr) + abs(c - cc);
                        if (dist == 1) {
                            valA = P[i][j];
                        } else if (dist == 2) {
                            valB = P[i][j];
                        }
                    }
                }

                if (valA != -1 && valB != -1) {
                    N[r][c] = floor(valA * 0.8 + valB * 0.2);
                } else if (valA != -1) {
                    N[r][c] = valA;
                } else if (valB != -1) {
                    N[r][c] = valB;
                }
            }
        }
    }

    for (int r = 0; r < 3 * m; ++r) {
        for (int c = 0; c < 3 * n; ++c) {
            cout << N[r][c] << (c == 3 * n - 1 ? "" : " ");
        }
        cout << "\n";
    }

    return 0;
}
