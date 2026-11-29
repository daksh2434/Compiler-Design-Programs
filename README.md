# Compiler Design Lab Programs in C++

Ten stand-alone C++ programs for the Compiler Design assignment: a lexical analyzer, a FIRST/FOLLOW calculator, and eight parsers covering top-down and bottom-up techniques. The parsers read a string from the keyboard and report whether it is accepted, along with the working they went through (derivation steps, stack trace, or parsing table).

## Programs

| # | File | Method / task | Grammar used | Sample input |
|---|------|---------------|--------------|--------------|
| 1 | `recursive_descent.cpp` | Recursive descent | `E→TE′`, `E′→+TE′\|ε`, `T→FT′`, `T′→*FT′\|ε`, `F→(E)\|id` | `a+b*c` |
| 2 | `predictive_ll1.cpp` | Table-driven LL(1) | same as above | `(a+b)*c` |
| 3 | `backtracking.cpp` | Top-down with backtracking | `S→cAd`, `A→ab\|a` | `cad` |
| 4 | `shift_reduce.cpp` | Shift-reduce | `E→E+E\|E*E\|(E)\|id` | `i+i*i` |
| 5 | `operator_precedence.cpp` | Operator precedence | same as above | `(a+b)*c` |
| 6 | `SLR.cpp` | SLR(1) | augmented `E`/`T`/`F` expression grammar | `a+b*(c+d)` |
| 7 | `CLR.cpp` | CLR (canonical LR(1)) | `S→CC`, `C→cC\|d` | `cdcd` |
| 8 | `LALR.cpp` | LALR(1) | `S→CC`, `C→cC\|d` | `cdd` |
| 9 | `FIRST&FOLLOW.cpp` | FIRST and FOLLOW sets | `S→Aa\|a\|ε`, `A→Aa\|b\|ε` | none (grammar is set in the code) |
| 10 | `lexical_analyzer.cpp` | Lexical analyzer (tokenizer) | C-like source code | `int x = 10;` |

## Build and run

Any C++17 compiler works (tested with g++).

```bash
g++ -std=c++17 SLR.cpp -o slr
./slr
```

On Windows, run `slr.exe` instead of `./slr`. Replace `SLR.cpp` with whichever program you want.

The lexical analyzer reads several lines of code until end of input: press `Ctrl+Z` then `Enter` on Windows, or `Ctrl+D` on Linux/macOS.

## What each program prints

- **Recursive descent:** the production used at every call.
- **Predictive LL(1):** FIRST and FOLLOW sets, the parsing table, then a Stack / Input / Action trace.
- **Backtracking:** every alternative tried, every backtrack, and the final leftmost derivation.
- **Shift-reduce and operator precedence:** a Stack / Input / Action trace (the operator precedence program also prints its relation table).
- **SLR, CLR, LALR:** the item sets, the ACTION/GOTO table, then a Stack / Input / Action trace. The LALR program also lists which canonical LR(1) states were merged.
- **FIRST and FOLLOW:** the FIRST set and FOLLOW set of every non-terminal (`#` stands for ε, `$` for end of input).
- **Lexical analyzer:** each token on its own line, labelled Keyword, Identifier, Constant, Operator, Delimiter, String/Character Literal or Unknown Symbol. Comments are skipped.

Example, `LALR.cpp` with input `cdd`:

```
Stack                     Input           Action
0                         cdd$            Shift 3
0c3                       dd$             Shift 4
0c3d4                     d$              Reduce by C -> d
0c3C6                     d$              Reduce by C -> cC
0C1                       d$              Shift 4
0C1d4                     $               Reduce by C -> d
0C1C5                     $               Reduce by S -> CC
0S2                       $               Accept

String ACCEPTED
```

Example, `FIRST&FOLLOW.cpp`:

```
FIRST:
A = {#,b,}
S = {#,a,b,}

FOLLOW:
A = {a,}
S = {$,}
```

Example, `lexical_analyzer.cpp` with input `int x = 10; // note`:

```
int : Keyword
x : Identifier
= : Operator
10 : Constant
; : Delimiter
```

## Input notes

- Programs 1, 2, 4, 5 and 6 (the expression grammars) treat every identifier or number as the single token `i`, so `a+b*c`, `x1 + 42` and `i+i` are all valid. Spaces are ignored.
- Programs 3, 7 and 8 read the characters of the string directly (`a`, `b`, `c`, `d`).
- The grammar in programs 2, 6, 7 and 8 is stored in a table named `G` near the top of the file. Edit it to try a different grammar: uppercase letters are non-terminals, an empty string is ε, and in the LR programs production 0 must be the augmented start rule.
- `FIRST&FOLLOW.cpp` keeps its grammar in the `prod` vector inside `main`. Write each rule as `A->x/y/#`: `/` separates alternatives, `#` is ε, non-terminals are single uppercase letters, terminals are lowercase letters, and the left side of the first rule is the start symbol.

## Author

Daksh (Roll No. 2472146), B.Tech Computer Science, Doon University
