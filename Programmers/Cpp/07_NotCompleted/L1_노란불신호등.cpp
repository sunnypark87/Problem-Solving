#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 리뷰
// 1. 다른 풀이 방법
// 2. limit를 계산하는 방법

// 풀이 리뷰 및 개선
/*
- 미완성: 색 상태를 시간마다 갱신하는 시뮬레이션이며 원본을 보존한다.
- 시간/공간복잡도: 신호 수 N, 임의 상한 T에 대해 시간 O(NT), 보조 공간 O(N).
  값 전달한 signals의 복사 공간도 O(N)이다. 매 단계 출력으로 실행 비용이 커진다.
- 알고리즘 효율성 평가: 10,000,000이라는 상한의 근거가 없어 정답 탐색 범위를 보장하지 못한다.
- 다른 알고리즘 / 풀이 방법: 각 주기의 나머지로 노란 구간을 직접 판정할 수 있다.
  전체 상태는 주기들의 최소공배수마다 반복하지만 그 값과 오버플로를 먼저 확인해야 한다.
- 오류 발생 가능성 / 핵심 수정: while 조건의 answer++ 후 이전 색을 검사하므로
  반환 시간이 어떤 시점의 상태인지 문제의 시간 정의와 대조해야 한다.
  공식 조건과 탐색 상한을 확정하기 전에는 완료로 처리하지 않는다.
- 코드 구조/간결성: 다음 재도전에서 디버그 출력 제거와 상태 검사 시점 통일이 필요하다.
*/

int solution(vector<vector<int>> signals) {
    int answer = 0;
    int limit = 10000000; 
    int check = 0;

    vector<int> light_color(signals.size(), 0);

    for (int i=0; i<signals.size(); i++) {
        signals[i][1] += signals[i][0];
        signals[i][2] += signals[i][1];
    }
    
    while (answer++ < limit) {
        check = 1; 
        for (int i=0; i<signals.size(); i++) {
            if (light_color[i] != 1) check = 0;
        }
        if (check == 1) break;
        for (int i=0; i<signals.size(); i++) {
            if (light_color[i] == 0) {
                if ((answer % signals[i][2]) == signals[i][0]) {
                    light_color[i] = 1;
                }
            }
            else if (light_color[i] == 1) {
                if ((answer % signals[i][2]) == signals[i][1] ) {
                    light_color[i] = 2;
                } 
            } 
            else {
                if ((answer % signals[i][2]) == 0) light_color[i] = 0;
            } 
            cout << light_color[i] << ' ';
        }
        cout << '\n';
    }
    
    if (answer > limit) answer = -1;
    
    return answer;
}

int main(void) {

    int answer;
    vector<vector<vector<int>>> testcase = {
        //{{2, 1, 2}, {5, 1, 1}},
        //{{2, 3, 2}, {3, 1, 3}, {2, 1, 1}},
        //{{3, 3, 3}, {5, 4, 2}, {2, 1, 2}},
        //{{1, 1, 4}, {2, 1, 3}, {3, 1, 2}, {4, 1, 1}},
        {{1, 1, 1}, {1, 1, 1}}
    };
    
    for (int i=0; i<testcase.size(); i++) {
        answer = solution(testcase[i]);
        cout << "answer : " << answer << '\n';
    }

    return 0;
}
