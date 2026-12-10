#include <iostream>

using namespace std;

// 풀이 리뷰 및 개선
/*
- 인접한 두 사람의 악수 선택 여부를 두 상태로 세는 DP 풀이.
  오른쪽 끝부터 사람을 추가한다고 보면 true는 현재 경계의 사람이 오른쪽과
  악수한 경우, false는 오른쪽과 악수하지 않은 경우의 수(각각 mod 10)이다.
  새 사람과 악수하려면 기존 경계가 false여야 하므로 nextTrue = false,
  악수하지 않으면 두 상태 모두 가능하므로 nextFalse = true + false가 된다.

- 시간/공간복잡도
  n은 사람 수. n-1번 전이하며 이전 두 상태만 저장한다.
  -> 원본과 개선 모두 시간 : O(n) / 보조 공간 : O(1), 입력 저장 공간도 O(1)

- 알고리즘 효율성 평가
  공식 제한: 1 <= n <= 10,000,000, 시간 1초 / 메모리 256 MB.
  최대 약 1천만 번의 상수 연산이며 큰 배열이나 재귀가 없어 적절한 접근이다.
  false는 항상 0~9이므로 복사하는 nextTrue의 % 10은 불필요하다.
  이를 제거하는 것은 상수 비용 정리이며 점근적 복잡도는 바뀌지 않는다.
  실제 채점 시간은 실행 환경에 따라 달라진다.

- 다른 알고리즘 / 풀이 방법
  끝 사람이 악수하지 않으면 D(n-1), 옆 사람과 악수하면 D(n-2).
  -> D(n) = D(n-1) + D(n-2), D(0) = D(1) = 1로도 표현 가능하다.
  두 항만 저장하면 현재 풀이와 같은 O(n) 시간 / O(1) 공간이다.
  전이 행렬의 반복 이진 거듭제곱은 O(log n) 시간 / O(1) 공간이지만,
  현재 제한에서는 구현이 간단하고 선택 조건이 드러나는 두 상태 DP를 유지한다.

- 오류 발생 가능성 / 핵심 수정
  확인한 문제 조건에서 뚜렷한 정답 오류는 없다. n=1도 초기 합 1을 출력한다.
  덧셈마다 mod 10을 적용해도 마지막 자리는 같고, 합은 최대 18이라 int로 충분하다.
  다음 두 상태를 먼저 계산한 뒤 대입하는 순서는 이전 값 훼손을 막는다.

- 코드 구조/간결성
  상태 변수는 참/거짓 자체가 아니라 해당 조건을 만족하는 경우의 수이다.
  기존 상태 전이를 유지하고 복사할 때의 중복 나머지 연산만 제거한다.
  BOJ용 빠른 I/O를 추가한다. 입출력이 한 번씩이므로 핵심 성능 개선은 아니다.
  문제 조건: https://acmicpc.net/problem/8394
*/

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int right_greet_true = 0;
    int right_greet_false = 1;

    for (int i=1; i<n; i++) {
        int next_greet_true = right_greet_false;
        int next_greet_false = right_greet_true + right_greet_false;
        right_greet_true = next_greet_true;
        right_greet_false = next_greet_false % 10;
    }

    cout << (right_greet_true + right_greet_false) % 10 << '\n';

    return 0;
}

/* 원본 풀이
#include <iostream>

using namespace std;

int main(void) {

    int n;
    cin >> n;

    int right_greet_true = 0;
    int right_greet_false = 1;

    for (int i=1; i<n; i++) {
        int next_greet_true = right_greet_false;
        int next_greet_false = right_greet_true + right_greet_false;
        right_greet_true = next_greet_true % 10;
        right_greet_false = next_greet_false % 10;
    }

    cout << (right_greet_true + right_greet_false) % 10 << '\n';

    return 0;
}
*/
