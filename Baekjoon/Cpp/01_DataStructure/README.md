# Data Structure (자료구조)

[⬅️ 메인으로 돌아가기](../README.md)

문제 해결을 위해 데이터를 효율적으로 저장하고 관리하는 자료구조와 관련된 문제들을 모아둔 폴더입니다.

## 📂 하위 분류
- **Linear**: 선형 자료구조 (Stack, Queue, Deque, Linked List)
- **Tree_Heap**: 트리 및 힙-우선순위 큐 (Priority Queue)
- **Map_Set**: 키-값(Key-Value) 매핑 및 집합 관리 (Hash/Tree based)
- **DisjointSet**: 유니온 파인드 (Union-Find)

## 문제 맵

| 하위 분류 |
| --- |
| [01_Linear](./01_Linear/README.md) |
| [02_Tree_Heap](./02_Tree_Heap/README.md) |
| [03_Map_Set](./03_Map_Set/README.md) |
| [04_DisjointSet](./04_DisjointSet/README.md) |
| [ETC](./ETC/README.md) |

## 주요 개념 요약

- 존재 여부와 정렬 순서를 함께 관리하려면 정렬 집합을 활용한다. [맵·집합 노트](./03_Map_Set/README.md)
- 순서 없이 첫 등장만 판별하면 해시 집합의 `insert().second`를 쓰고, 구간이 바뀔 때 `clear()`한다. [맵·집합 노트](./03_Map_Set/README.md)
