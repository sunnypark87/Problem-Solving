#include <string>
#include <vector>

using namespace std;

// 풀이 리뷰 및 개선
/*
- brown = 2 * (가로 + 세로) - 4로 두 변의 합을 구하고 세로 후보를 검사한다.
  세로 <= 합 / 2로 제한하면 가로 >= 세로를 만족한다.
- 시간/공간복잡도: B를 brown이라 하면 시간 O(B), 보조 공간 O(1).
- 알고리즘 효율성 평가: B <= 5,000이므로 후보는 최대 1,249개로 충분히 작다.
- 다른 알고리즘 / 풀이 방법: 전체 넓이 A의 약수를 sqrt(A)까지만 탐색할 수도 있다.
  시간 O(sqrt(A)), 공간 O(1)이지만 현재 둘레 기반 탐색도 충분해서 유지한다.
- 오류 발생 가능성 / 핵심 수정: 노란 영역이 있으므로 두 변은 3 이상이어야 한다.
  합이 고정일 때 세로 <= 합/2에서 내부 넓이는 증가하므로 정답 중복은 없다.
- 코드 구조/간결성: 정답을 찾으면 즉시 return {가로, 세로}로 종료할 수도 있다.
  현재 구현에 정답 오류는 확인되지 않아 원래 코드를 유지한다.
*/

vector<int> solution(int brown, int yellow) {
    vector<int> answer;
    
    int sum_height_width = (brown + 4) / 2;
    
    for (int i=3; i<=sum_height_width/2; i++) {
        if ((sum_height_width - i - 2) * (i - 2) == yellow) {
            answer.push_back(sum_height_width - i);
            answer.push_back(i);
        }
    }
    
    return answer;
}
