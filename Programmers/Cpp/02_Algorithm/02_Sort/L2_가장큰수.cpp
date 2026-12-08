#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

// 개선 후 코드 
// 처음부터 스트링으로 계산
// C++ 람다 표현식


// 풀이 리뷰 및 개선
/*
- 두 수의 연결 결과 a+b와 b+a를 비교해 큰 연결이 앞에 오도록 정렬한다.
- 시간/공간복잡도: 원소 수 N, 최대 자릿수 D에 대해 시간 O(N log N * D),
  문자열 저장 및 결과 공간 O(ND), 입력 벡터 값 전달 복사 O(N).
- 알고리즘 효율성 평가: 문자열 변환을 원소당 한 번만 수행해 비교 함수의 반복 변환을 줄인다.
- 다른 알고리즘 / 풀이 방법: 기존 정수 연결 비교도 가능하지만 자릿수와 pow 관리가 필요하다.
  문자열 방식은 비교 기준이 직접 드러나므로 유지한다.
- 오류 발생 가능성 / 핵심 수정: 동일한 solution 정의 두 개는 컴파일 오류를 일으킨다.
  이전 풀이를 파일 하단 블록 주석으로 보관하고 실행 함수는 하나만 남긴다.
  입력이 비어 있지 않다는 문제 조건에서 front()를 사용할 수 있다.
- 코드 구조/간결성: 기존 로컬 테스트를 유지한다. 모두 0이면 한 개의 0만 반환한다.
*/

string solution(vector<int> numbers) {
    vector<string> nums;
    string answer = "";
    
    for (int i=0; i<numbers.size(); i++) {
        nums.push_back(to_string(numbers[i]));
    }

    sort(nums.begin(), nums.end(), 
        [](const string& a, const string& b) {
            return a + b > b + a;
        }
    );

    if (nums.front() == "0") return "0";
    
    for (string num : nums) {
        answer += num;
    }
    
    return answer;
}

int main(void) {
    string answer;
    vector<vector<int>> numbers = {
        { 6, 10, 2 },
        { 3, 30, 34, 5, 9 }  
    };

    for (int i=0; i<numbers.size(); i++) {
        answer = solution(numbers[i]);
        cout << answer << '\n';
    }

    return 0;
}

/*
// 개선 전 코드 

bool comp(int a, int b) {
    int digit_a = 1, digit_b = 1;
    int comp_a, comp_b;
    int dividend = 10;
    bool result;
    while (true) {
        if (a / dividend == 0) break;
        digit_a++;
        dividend *= 10;
    }
    dividend = 10;
    while (true) {
        if (b / dividend == 0) break;
        digit_b++;
        dividend *= 10;
    }
    comp_a = a * (int)(pow(10, digit_b)) + b;
    comp_b = b * (int)(pow(10, digit_a)) + a;

    return comp_a > comp_b;
}

string solution(vector<int> numbers) {
    string answer = "";
    
    sort(numbers.begin(), numbers.end(), comp);
    
    for (int i=0; i<numbers.size(); i++) {
        answer += to_string(numbers[i]);
    }
    
    return answer;
}
*/
