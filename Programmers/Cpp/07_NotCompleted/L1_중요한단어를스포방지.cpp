#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>

using namespace std;

vector<string> split(const string& str, char delim) {
    vector<string> tokens;
    stringstream ss(str);
    string token;

    while (getline(ss, token, delim)) {
        tokens.push_back(token);
    }
    return tokens;
}

// 풀이 리뷰 및 개선
/*
- 미완성: 단어 분리만 구현되어 있고 spoiler_ranges 처리 본문이 비어 있다.
  현재는 입력에 관계없이 0을 반환하므로 완료 풀이가 아니다.
- 시간/공간복잡도: 메시지 길이 M, 구간 수 R에 대해 현재 시간 O(M + R), 공간 O(M + R).
  문자열/구간의 값 전달 복사와 분리한 단어 저장을 포함한다.
- 알고리즘 효율성 평가: 핵심 판정이 없어 현재 비용으로 완성 풀이의 효율을 평가할 수 없다.
- 다른 알고리즘 / 풀이 방법: 단어의 원문 시작/끝 위치를 유지하며 구간과 비교할 수 있다.
  정렬된 구간이면 투 포인터를 고려할 수 있으나 공식 조건을 먼저 확인해야 한다.
- 오류 발생 가능성 / 핵심 수정: split 결과만으로는 원문의 문자 위치를 직접 알 수 없다.
  위치와 단어 중복 처리 규칙을 확인한 뒤 이어서 구현해야 한다.
- 코드 구조/간결성: 사용자 시도와 로컬 테스트를 유지하고 재도전 목록에 기록한다.
*/

int solution(string message, vector<vector<int>> spoiler_ranges) {
    int answer = 0;
    vector<string> words = split(message, ' ');

    for (auto &spoiler : spoiler_ranges) {
        

    }
        
    return answer;
}

int main(void) {
    vector<string> messages_testcase = {
        "here is muzi here is a secret message",
        "my phone number is 01012345678 and may i have your phone number"
    };
    vector<vector<vector<int>>> spoiler_ranges = {
        {{0, 3}, {23, 28}},
        {{5, 5}, {25, 28}, {34, 40}, {53, 59}}
    };

    for (int i=0; i<messages_testcase.size(); i++) {
        cout << solution(messages_testcase[i], spoiler_ranges[i]);
    }
    
    return 0;
}
