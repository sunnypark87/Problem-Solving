#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, K; 
    string map;
    cin >> N >> K >> map;
    vector<int> steps(N, 0);
    queue<int> bfs;

    bfs.push(0);

    while(!bfs.empty()) {
        int cur_pos = bfs.front();
        bfs.pop();
        if (cur_pos+1 < N && map[cur_pos+1] == '_') {
            bfs.push(cur_pos+1);
            steps[cur_pos+1] = steps[cur_pos] + 1;
        }
        if (cur_pos+K < N && map[cur_pos+K] == '_') {
            bfs.push(cur_pos+K);
            steps[cur_pos+K] = steps[cur_pos] + K;
        }
    }

    if (steps[N-1] == 0) cout << "NO\n";
    else cout << "YES\n";

    return 0;
}