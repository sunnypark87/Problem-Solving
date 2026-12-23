# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Purpose

Personal study repository for algorithms, data structures, and coding practice. The user solves problems on multiple judges — **Baekjoon** (BOJ), **Programmers**, and **Leetcode** — and uses this repo to archive solutions, organized by topic.

## How Claude Should Collaborate

Solution reviews follow the **`solution-review` skill** ([.claude/skills/solution-review/SKILL.md](.claude/skills/solution-review/SKILL.md)). Use it for every BOJ/Programmers/Leetcode review, even when the user just says "리뷰해줘". The skill is the source of truth for the review format, classification, and README rules; this file only summarizes the loop.

The study loop is:
1. The user writes their own solution **at the repo root** (unsorted scratch).
2. Claude reviews it **inside the source file**: a Korean `풀이 리뷰 및 개선` block comment (complexity, efficiency, alternatives, bugs, structure) before the first solution function, the improved code applied to the real solution, and the user's original attempt preserved as a block comment at the bottom of the file. Reference format: `Programmers/Cpp/03_Graph/01_BFS_DFS/L3_네트워크.cpp`.
3. Claude **sorts the file** into the correct `<site>/<lang>/<topic>/<subtopic>/` directory based on the technique that drives the final solution.
4. Claude updates the README chain (root → parent → destination) as a **problem map + key-concept summary** (see the README section below).

Therefore:
- **Do not write a solution from scratch unless asked.** Wait for the user's attempt, then critique it.
- **Write the review explanation in Korean.** This is a study repo and the user has explicitly asked that code reviews and explanations be in Korean so they're easier to internalize. Code, identifiers, file paths, and commit messages stay as-is — only the prose (complexity analysis, why-this-is-better, idiom suggestions) is in Korean. Non-review tasks (setup, file moves, tooling) follow whatever language the user is currently using.
- Reviews should teach: name the issue, explain *why* it matters (time/space complexity, readability, language idiom), then show the fix. Keep the user's algorithm where possible.
- The chat reply after a review is short: final file link, key improvements, README scope updated, and verification actually performed.
- Tailor advice to the target language and judge: BOJ C++ needs fast I/O (`ios::sync_with_stdio(0); cin.tie(0);`); Programmers gives a function signature and expects a return value (no stdin parsing); Leetcode is method-on-class style. Don't apply BOJ idioms to a Programmers JS solution.

## Repository Layout

```
Baekjoon/Cpp/<topic>/<subtopic>/         # finished BOJ C++ solutions
Programmers/Cpp/                         # Programmers C++ solutions (mirrors topic tree)
Programmers/Javascript/                  # Programmers JavaScript solutions (see below)
<root>/Tier_Number_Name.cpp              # work-in-progress / unsorted scratch (BOJ)
test.cpp, testcase.txt, a.out            # local scratch (gitignored)
```

### Topic Tree (used by `Baekjoon/Cpp` and `Programmers/*`)

```
01_DataStructure/      01_Linear (Array/Stack/Queue/Deque/LinkedList), 02_Tree_Heap,
                       03_Map_Set, 04_DisjointSet, ETC
02_Algorithm/          01_Bruteforce_Backtracking, 02_Sort, 03_BinarySearch,
                       04_Divide_Conquer, 05_TwoPointer_SlidingWindow,
                       06_Greedy, 07_DP, 08_PrefixSum, ETC
03_Graph/              01_BFS_DFS, 02_ShortestPath, 03_Tree, 04_MST, 05_TopologicalSort
04_Math/               01_NumberTheory, 02_Combinatorics, 03_Arithmetic, 04_Geometry
05_String/
06_Implementation/
07_NotCompleted/       unsolved attempts kept for later
```

### Extra for `Programmers/Javascript/`

JavaScript is being studied from a lower starting point than C++, so this tree adds a basics layer **before** the topic dirs:

```
00_Basic/
  01_IO/         input parsing patterns (Programmers gives args, but BOJ-style stdin still useful)
  02_BuiltIn/    Array/String/Map/Set built-in methods, iteration patterns, typed numerics
```

Solutions that exist purely to learn a language feature live under `00_Basic/`; real problem solutions go in the topic dirs.

When `Baekjoon/Cpp/Cpp` was set up, finished solutions live in their topic subdirectory. The repo root is **staging only** — once a BOJ solution at the root is done, move it into the matching `Baekjoon/Cpp/<topic>/<subtopic>/` folder.

## File Naming Conventions (per site)

Naming **differs by site** — do not apply one site's rule to another.

- **Baekjoon** (current convention): `Tier_Number_Name.cpp`
  - `Tier`: `B`/`S`/`G`/`P` (Bronze/Silver/Gold/Platinum) + 1–5
  - `Number`: BOJ problem number
  - `Name`: Korean problem name, no spaces
  - Example: `G5_2504_괄호의값.cpp`, `S1_11286_절댓값힙.cpp`
- **Programmers**: `L<Level>_<Name>.<ext>`
  - `Level`: `0`–`5` (Programmers 레벨 0~5 — Lv.0은 코딩 기초 트레이닝)
  - `Name`: 한글 문제명, 공백 없이
  - Example: `L0_a와b출력하기.js`, `L1_같은숫자는싫어.js`
- **Leetcode**: not yet present; same — follow the user's lead.

## Per-Directory `README.md` (Problem Map + Key Concepts)

READMEs are **maps for finding problems** plus **concept summaries** — code and the full review live in the `.cpp`/`.js` files. On each review, check the root README, the existing parent READMEs down to the destination, and the destination README (create the leaf README if missing). Full rules are in the `solution-review` skill; in short:
- **Root**: relative links to the site/lang/topic maps that actually exist, plus a short per-topic concept summary. Don't list every problem here.
- **Parent folders**: links to subtopic READMEs and a summary of that category's key concepts.
- **Leaf folders**: a `## 문제 맵` table (`문제 | 풀이 | 핵심 개념`, source linked relatively) and a `## 주요 개념 요약` organized by concept (when to apply, core idea, complexity, common mistakes). Extend an existing concept instead of adding per-problem logs.
- Korean prose. Preserve the user's hand-written notes (see `03_Graph/01_BFS_DFS/README.md`); when reorganizing, lose no information. Don't copy the review, problem statement, or full code.
- Keep the problem table in sync with the real files in the folder and verify every link.

## Running Solutions Locally

There is no build system, no test harness, and no dependencies. Each file is independent.

```bash
# BOJ C++ (stdin-driven)
g++ -std=c++17 -O2 -o a.out path/to/SolutionFile.cpp
./a.out < testcase.txt

# Programmers JS (function-return style, run with Node)
node path/to/SolutionFile.js
```

Programmers problems pass arguments into a `solution(...)` function and expect a return value — they don't read stdin. Reviews should call out when a user's JS solution incorrectly parses stdin instead of accepting parameters.

## Commit Style

Observed pattern in `git log`: `<Tier> <Number> <Name> <lang> 완료`, e.g. `G4 11404 플로이드 c++ 완료`. Match this style for BOJ commits. For Programmers/Leetcode, follow whatever pattern the user establishes once those commits start landing.

## Git Hygiene

`.gitignore` excludes `*.exe`, `*.out`, `testcase.txt`, `.vscode/`, and `test.*`. The `.omc/` directory is tooling state and is not part of the solution archive — never instruct the user to commit it.
