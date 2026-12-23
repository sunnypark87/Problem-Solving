#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main(void) {

    int N, T, P;

    cin >> N;

    vector<pair<int, int>> consult(N);
    vector<int> earning(N, 0);
    queue<pair<int, int>> bfs;
    
    for (int i=0; i<N; i++) {
        cin >> T >> P;
        consult.push_back(make_pair(T, P));
    }

    bfs.push(make_pair(consult[0].first, consult[0].second));
    while (!bfs.empty()) {
        int day = bfs.front().first;
        int cost = bfs.front().second;
        bfs.pop();
        
        
    }

    return 0;
}