#include <iostream>
#include <vector>

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


using namespace std;

// 풀이 리뷰 및 개선
/*
- 층과 실제 열을 계산하고 최상층에 같은 열의 상자가 있는지 확인한다.
  최상층 아래의 층 차이에 최상층 포함 여부를 더하므로 대상 상자도 함께 센다.
- 시간/공간복잡도: 시간 O(1), 보조 공간 O(1).
- 알고리즘 효율성 평가: n <= 100, w <= 10에서 반복 없이 계산하므로 충분하다.
- 다른 알고리즘 / 풀이 방법: 배열에 지그재그로 쌓고 같은 열을 세면 시간/공간 O(n).
  시각화에는 편하지만 현재 산술 풀이가 더 간결하므로 유지한다.
- 오류 발생 가능성 / 핵심 수정: w의 배수와 짝수 층의 열 반전을 처리하고 있다.
  최상층이 꽉 찼거나 대상이 최상층인 경우에도 같은 비교가 성립한다.
- 코드 구조/간결성: (num - 1) / w와 (num - 1) % w를 쓰면 배수 분기를 줄일 수 있다.
  현재 1 기반 층/열 계산도 올바르므로 실행 코드와 로컬 테스트는 유지한다.
*/

int solution(int n, int w, int num) {
    int answer = 0;
    
    int floor, x, top_floor, top_x;
    if (num % w == 0) {
        floor = num / w;
        x = w;
    } 
    else {
        floor = (num / w) + 1;
        x = num % w;
    }

    if (floor % 2 == 0) {
        x = w - x + 1;
    }

    if (n % w == 0) {
        top_floor = n / w;
        top_x = w;
    }
    else {
        top_floor = n / w + 1;
        top_x = n % w;
    }

    answer = top_floor - floor;
    if (top_floor % 2 == 0) {
        top_x = w - top_x + 1;
        if (top_x <= x) answer = top_floor - floor + 1;
    }
    else {
        if (top_x >= x) answer = top_floor - floor + 1;
    }
    
    return answer;
}

int main(void) {

    vector<int> n_testcase = { 22, 13, 100 };
    vector<int> w_testcase = { 6, 3, 10 };
    vector<int> num_testcase = { 8, 6, 92 };

    for (int i=0; i<n_testcase.size(); i++) {
        cout << solution(n_testcase[i], w_testcase[i], num_testcase[i]);
    }

    cout << '\n';

    return 0;
}
