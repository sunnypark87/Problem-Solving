#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main(void) {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> city(M, vector<int>(N, 0));
    queue<pair<int, int>> bfs;

    vector<int> row_pos = { 1, 0 };
    vector<int> col_pos = { 0, 1 };

    for (int i=0; i<M; i++) {
        for (int j=0; j<N; j++) {
            cin >> city[i][j];
        }
    }

    bfs.push(make_pair(0, 0));
    city[0][0] = 0;
    while (!bfs.empty()) {
        int row = bfs.front().first;
        int col = bfs.front().second;
        bfs.pop();
        
        for (int i=0; i<2; i++) {
            int next_row = row + row_pos[i];
            int next_col = col + col_pos[i];
            if (next_row < 0 || next_row >= M || next_col < 0 || next_col >= N) continue;
            if (city[next_row][next_col] == 0) continue;
            city[next_row][next_col] = 0;
            bfs.push(make_pair(next_row, next_col));
        }
    }

    if (city[M-1][N-1] == 0) {
        cout << "Yes\n";
    }
    else {
        cout << "No\n";
    }

    return 0;
}