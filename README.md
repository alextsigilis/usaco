# USACO Training — Solutions

My solutions to problems from the [USACO Training Program](https://train.usaco.org/), written in **C**, **C++** and **Python 3**.

Each problem has its own folder, and several have solutions in more than one language. The repo also has a couple of small scripts for starting a new problem and jumping into its folder.

---

## Repository layout

```
.
├── chapter-1/
│   ├── section-3/
│   │   └── namenum/
│   │       └── namenum.py
│   └── ...
├── chapter-2/
│   └── ...
├── templates/
│   └── c          # starting template used by create.py
├── create.py      # create a new problem folder from the template
└── workon         # fzf + tmux helper to jump into a problem folder
```

Problems are organised as `chapter-<N>/section-<M>/<task>/`, matching the training pages. Every solution follows the USACO rules:

- It starts with the required `ID` / `LANG` / `TASK` header comment.
- It reads its input from `<task>.in` and writes its answer to `<task>.out` in the current directory.

The `.in` and `.out` files are in `.gitignore`, so you have to create your own test input.

---

## Solved problems

### Chapter 1

| Section | Problem | Language | Approach |
|:-------:|---------|----------|----------|
| 1.3 | `namenum` | [Python](chapter-1/section-3/namenum/namenum.py) | Cartesian product of keypad letters, intersected with the dictionary (needs `dict.txt`) |
| 1.4 | `barn1` | [C++](chapter-1/section-4/barn1/barn1.cpp) | Greedy: start with one board per run of cows, then close the smallest gaps until at most *M* boards are left |
| 1.4 | `combo` | [C](chapter-1/section-4/combo/combo.c) | Counting: 2·5³ combinations minus the overlap between the two dial windows |
| 1.4 | `crypt1` | [C](chapter-1/section-4/crypt1/crypt1.c) | Brute force over every 3-digit × 2-digit multiplication |
| 1.4 | `milk` | [C](chapter-1/section-4/milk/milk.c) | Greedy: sort farmers by price and buy from the cheapest first |
| 1.4 | `skidesign` | [C++](chapter-1/section-4/skidesign/skidesign.cpp) | Try every elevation window of width 17 and keep the cheapest |
| 1.4 | `wormhole` | [C](chapter-1/section-4/wormhole/wormhole.c) · [Python](chapter-1/section-4/wormhole/wormhole.py) | Recursively list every pairing and check each one for a cycle |
| 1.5 | `ariprog` | [C++](chapter-1/section-5/ariprog/ariprog.cc) | Lookup table of bisquares; try each pair of bisquares as the first two terms |
| 1.5 | `milk3` | [Python](chapter-1/section-5/milk3/milk3.py) | Depth-first search over bucket states |
| 1.6 | `numtri` | [C++](chapter-1/section-6/numtri/numtri.cpp) · [Python](chapter-1/section-6/numtri/numtri.py) | Dynamic programming: bottom-up in C++, memoised recursion in Python |
| 1.6 | `pprime` | [C++](chapter-1/section-6/pprime/pprime.cpp) | Build palindromes from their first half, then test each for primality |
| 1.6 | `sprime` | [C++](chapter-1/section-6/sprime/sprime.cpp) | Grow superprimes one digit at a time, keeping only the prime prefixes |

### Chapter 2

| Section | Problem | Language | Approach |
|:-------:|---------|----------|----------|
| 2.1 | `castle` | [Python](chapter-2/section-1/castle/castle.py) | Flood fill to find the rooms, then test removing each wall between two different rooms. [`print-castle.py`](chapter-2/section-1/castle/print-castle.py) draws the castle as ASCII art for debugging |
| 2.1 | `frac1` | [Python](chapter-2/section-1/frac1/frac1.py) | Generate every fraction with `fractions.Fraction`, remove duplicates, then sort |
| 2.1 | `hamming` | [Python](chapter-2/section-1/hamming/hamming.py) | Greedy search for the smallest valid set of codewords |
| 2.1 | `holstein` | [Python](chapter-2/section-1/holstein/holstein.py) | Bitmask over every subset of feeds; keep the smallest one that meets the requirements |
| 2.1 | `sort3` | [Python](chapter-2/section-1/sort3/sort3.py) | Split the array into target zones; fix two-way swaps first, then three-way cycles |
| 2.2 | `preface` | [C](chapter-2/section-2/preface/preface.c) | Convert every page number to Roman numerals and count the letters |
| 2.2 | `subset` | [C](chapter-2/section-2/subset/subset.c) | Memoised count of the subsets that sum to N(N+1)/4 |
| 2.2 | `runround` | [C](chapter-2/section-2/runround/runround.c) | Try each number above *N* in turn until one is a runaround number |
| 2.2 | `lamps` | [Python](chapter-2/section-2/lamps/lamps.py) | Only whether each button is pressed an odd or even number of times matters, so test the 16 combinations |

> **Drafts:** `milk3.cc`, `runround.py` and `subset.py` are unfinished experiments. Use the solutions linked above instead.

---

## Workflow

### 1. Start a new problem

```bash
python3 create.py <task> <chapter> <section>
```

For example, `python3 create.py zerosum 2 3` creates:

```
chapter-2/section-3/zerosum/
├── zerosum.c     # from templates/c, with {task} replaced by the task name
├── zerosum.in    # empty
└── zerosum.out   # empty
```

Run it from the repository root, because it reads `templates/c` using a relative path.

### 2. Jump into a problem folder

```bash
./workon
```

`workon` lists every leaf directory (each problem folder) in an [`fzf`](https://github.com/junegunn/fzf) picker. It then opens or reuses a [`tmux`](https://github.com/tmux/tmux) session named after the problem and started in that folder. You can pass a root directory to search from: `./workon chapter-2`.

It needs `fzf` and `tmux` to be installed.

### 3. Build and run

Run the solution from inside the problem folder, so that it can find `<task>.in`:

**C**

```bash
cc -O2 -o subset subset.c && ./subset && cat subset.out
```

**C++** (some solutions use C++20 features)

```bash
c++ -std=c++20 -O2 -o sprime sprime.cpp && ./sprime && cat sprime.out
```

**Python** (needs Python 3.10+ for `match` statements)

```bash
python3 lamps.py && cat lamps.out
```

---

## Progress

- [x] **Chapter 1**: done
- [ ] **Chapter 2**
  - [x] Section 2.1: `castle`, `frac1`, `sort3`, `holstein`, `hamming`
  - [x] Section 2.2: `preface`, `subset`, `runround`, `lamps`
  - [ ] Section 2.3
  - [ ] Section 2.4
- [ ] **Chapters 3–6**
