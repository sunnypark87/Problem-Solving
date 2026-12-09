#include <iostream>
#include <string>
#include <set>
#include <functional>

using namespace std;

// 풀이 리뷰 및 개선
/*
- 출근 시 삽입, 퇴근 시 삭제 -> 각 로그 처리 후 집합에는 재실자만 남는다.
  greater<string>으로 정렬을 유지하므로 순회만 해도 사전 역순으로 출력된다.
  문제 조건: https://www.acmicpc.net/problem/7785

- 시간/공간복잡도
  N: 로그 수, M: 최대 동시 재실자 수, K: 최종 재실자 수, L: 최대 이름 길이.
  문자열 비교 O(L), set 삽입/삭제 O(log(M + 1))회 비교
  -> 시간 O(NL log(M + 1) + KL), 보조 공간 O(M(L + 1) + L).
  입력 로그 전체는 저장하지 않는다. L <= 5이므로 시간 O(N log(M + 1) + K), 공간 O(M + 1).
  출력 시 const 참조로 문자열 복사를 제거하지만 전체 점근적 복잡도는 같다.

- 알고리즘 효율성 평가
  N <= 1,000,000, 시간 제한 1초, 메모리 제한 256 MB.
  짧은 이름을 로그 시간에 갱신하며 최종 정렬이 필요 없는 적절한 방식이다.
  노드 할당과 문자열 비교의 상수 비용은 있으며 제한 내 실행 시간은 환경에 따라 달라진다.
  기존 빠른 입출력 설정과 '\n' 출력을 유지한다.

- 다른 알고리즘 / 풀이 방법
  unordered_set으로 재실자를 관리한 뒤 남은 이름만 벡터에 담아 정렬할 수도 있다.
  평균 시간 O(NL + KL log(K + 1)), 보조 공간 O(M(L + 1) + K(L + 1) + L).
  갱신이 많고 최종 인원이 적으면 유리할 수 있으나 해시 충돌 시 최악 성능은 보장되지 않는다.
  정렬과 별도 벡터가 필요 없는 현재 set 풀이를 유지한다.

- 오류 발생 가능성 / 핵심 수정
  공식 입력 조건에서 뚜렷한 정답 오류는 없다. 대소문자도 별도 이름으로 처리한다.
  compare는 같을 때 0을 반환하므로 command == "enter"도 올바르다.
  동등 비교 의도를 바로 드러내도록 command == "enter"로 바꾼다.

- 코드 구조/간결성
  출력 반복문을 const string&로 바꿔 읽기 전용 순회에서 복사를 피한다.
  greater를 선언하는 <functional>을 직접 포함해 간접 include에 의존하지 않는다.
*/

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    string name, command;
    set<string, greater<string>> company;

    cin >> n;
    for (int i=0; i<n; i++) {
        cin >> name >> command;

        if (command == "enter") {
            company.insert(name);
        }
        else {
            company.erase(name);
        }
    }

    for (const string& e : company) {
        cout << e << '\n';
    }

    return 0;
}

// 개선 전 원본 풀이
/*
#include <iostream>
#include <string>
#include <set>

using namespace std;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    string name, command;
    set<string, greater<string>> company;

    cin >> n;
    for (int i=0; i<n; i++) {
        cin >> name >> command;

        if (!command.compare("enter")) {
            company.insert(name);
        }
        else {
            company.erase(name);
        }
    }

    for (string e : company) {
        cout << e << '\n';
    }

    return 0;
}
*/
