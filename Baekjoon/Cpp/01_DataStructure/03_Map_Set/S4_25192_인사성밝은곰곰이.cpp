#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

// 풀이 리뷰 및 개선
/*
- ENTER마다 집합을 비우고, 집합에 처음 들어오는 닉네임만 세는 풀이
  "새 사람 입장 이후 각 사용자의 첫 채팅만 곰곰티콘" 조건과 그대로 대응하므로 정답 논리는 적절하다.

- 시간/공간복잡도
  N = 입력 줄 수(≤ 100,000), L = 닉네임 길이(≤ 20), M = 한 구간의 서로 다른 닉네임 수
  count()로 확인 후 insert() -> 새 닉네임마다 해시 계산·탐색 2번
  -> 시간 : 평균 O(N·L) / 공간 : O(M·L)
  insert(input).second로 삽입 성공 여부를 바로 확인 -> 탐색 1번으로 줄어드는 상수 개선
  -> 시간 : 평균 O(N·L) / 공간 : O(M·L)

- 알고리즘 효율성 평가
  입력 문자열을 한 번씩 읽는 비용 O(N·L)이 하한이므로 점근적으로 더 줄일 여지는 없다.
  clear()는 원소 수뿐 아니라 버킷 배열 크기에도 비례한다 (버킷 수는 clear 후에도 줄지 않음)
  -> 큰 구간 뒤 ENTER가 반복되면 비용이 커질 수 있으나, N ≤ 100,000에서 불리한 입력으로 재 보니 0.14초로 충분하다.

- 다른 알고리즘 / 풀이 방법
  unordered_map<string, int>에 닉네임별 마지막 인사 구간 번호 저장 -> ENTER는 구간 번호만 증가
  -> clear가 없어 비용이 엄격히 O(N·L)이지만, 모든 닉네임을 계속 보관해 공간이 O(N·L)로 늘고 코드도 덜 직관적이다.
  set<string> -> 정렬 순서가 필요 없으므로 O(N·L·log M)으로 손해만 있다.
  -> 구간마다 집합을 비우는 현재 방식이 조건과 가장 직접적으로 대응하므로 유지한다.

- 오류 발생 가능성 / 핵심 수정
  예제와 N ≤ 100,000 조건에서 뚜렷한 오류를 찾지 못했다.
  답의 최댓값이 N - 1이므로 int로 충분하다.

- 코드 구조/간결성
  insert().second로 확인과 삽입을 한 번에 처리 -> if 중첩 제거
  count는 선언과 동시에 0으로 초기화, 루프 안에서만 쓰는 input은 루프 안에서 선언
  else { if } 구조를 continue로 평탄화
*/

int main(void) {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    int count = 0;
    unordered_set<string> members;

    for (int i = 0; i < N; i++) {
        string input;
        cin >> input;

        if (input == "ENTER") {
            members.clear();
            continue;
        }
        if (members.insert(input).second) count++;
    }

    cout << count << '\n';

    return 0;
}

/*
int main(void) {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, count;
    string input;
    unordered_set<string> members;

    count = 0;
    cin >> N;
    for (int i=0; i<N; i++) {
        cin >> input;
        if (input == "ENTER") {
            members.clear();
        }
        else {
            if (members.count(input) == 0) {
                members.insert(input);
                count ++;
            }
        }
    }

    cout << count << '\n';

    return 0;
}
*/
