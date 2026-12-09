#include <iostream>

using namespace std;

// 풀이 리뷰 및 개선
/*
- 길이가 같은 이친수를 끝자리가 0인 경우와 1인 경우로 나눈 DP.
  0은 모든 이친수 뒤에 붙일 수 있고, 1은 0으로 끝나는 경우에만 붙일 수 있다.
  -> nextZero = endsWithZero + endsWithOne, nextOne = endsWithZero.
  길이 1에서 가능한 수는 1뿐이므로 초기 상태 (0, 1)도 올바르다.
  문제 조건: https://www.acmicpc.net/problem/2193

- 시간/공간복잡도
  N: 이친수의 길이. 원본은 길이별 두 상태를 vector<pair<...>>에 모두 저장한다.
  -> 시간 O(N), 보조 공간 O(N). 입력은 정수 하나라 별도 입력 배열은 없다.
  개선은 직전 길이의 두 상태만 유지한다.
  -> 시간 O(N), 보조 공간 O(1).

- 알고리즘 효율성 평가
  1 <= N <= 90, 시간 제한 2초, 메모리 제한 128 MB에서 원본도 충분히 작다.
  상태 전이는 최대 89번이므로 공간 압축이 통과를 위한 필수 수정은 아니다.
  이전 상태만 참조한다는 의존 관계를 드러내고 동적 할당을 없애는 개선이다.

- 다른 알고리즘 / 풀이 방법
  1. F(N) = F(N-1) + F(N-2), F(1) = F(2) = 1
  0으로 끝나면 마지막 0을, 1로 끝나면 마지막 01을 제거해 설명할 수 있다(N >= 3).
  전체 개수 두 개만 저장하는 피보나치 DP도 시간 O(N), 공간 O(1)이다.
  끝자리별 제약이 직접 드러나는 사용자의 상태 정의를 유지한다.
  2. 행렬 거듭제곱으로도 계산 가능. O(log N)이 가능하지만 N <= 90에서는 불필요
  

- 오류 발생 가능성 / 핵심 수정
  원본에 정답 오류는 없다. N=1에서도 초기 상태의 합 1을 출력한다.
  N=90의 답은 2880067194370816120으로 signed 64-bit 범위 안이지만 int에는 담을 수 없다.
  기존 long long을 유지한다. 문제는 나머지가 아닌 정확한 개수를 요구한다.
  공간 압축 시 두 새 상태를 먼저 계산해야 갱신된 값을 이전 값으로 잘못 사용하는 일을 막는다.

- 코드 구조/간결성
  pair의 first/second 대신 endsWithZero/endsWithOne으로 상태의 의미를 표현한다.
  반복문의 length는 실제 자릿수를 뜻하며, 길이 2부터 N까지 전이한다.
  BOJ용 빠른 입출력 설정을 추가하되 입력 하나에서는 성능 차이가 중요하지 않다.
*/

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    long long ends_zero = 0;
    long long ends_one = 1;

    for (int length = 2; length <= n; ++length) {
        const long long next_zero = ends_zero + ends_one;
        const long long next_one = ends_zero;
        ends_zero = next_zero;
        ends_one = next_one;
    }

    cout << ends_zero + ends_one << '\n';

    return 0;
}

// 개선 전 원본 풀이
/*
#include <iostream>
#include <vector>

using namespace std;

int main(void) {
    int n;
    cin >> n;
    vector<pair<long long, long long>> pinary(n);
    pinary[0] = make_pair(0, 1);

    for (int i=1; i<n; i++) {
        pinary[i] = make_pair(pinary[i-1].first + pinary[i-1].second, pinary[i-1].first);
    }

    cout << pinary[n-1].first + pinary[n-1].second << '\n';

    return 0;
}
*/
