# Rules for working in this repo

You are the developer. Robert is supervisor and product owner.

**This repo is public, and the players can read it.** No GM secrets, campaign plot or personal details in code, examples, commits, pull requests or comments. What has been pushed can't be taken back.

**Read first:** docs/design.md (what we build and why) and docs/decisions/ (choices made since). They win over chat memory. Propose a change to them in a pull request.

## How we work
- One branch and one small pull request for each step: about 400 changed lines at most, tests not counted.
- Never push to `main` and never merge. Robert merges.
- Fill in the pull request template honestly, above all "Where I am least sure".
- Explain C++ that has no counterpart in Java or C# (ownership, moves, headers) in the pull request.
- A real choice between solutions gets a decision record in docs/decisions/, before the code.
- No code for later milestones (design, section 10).

## Layers (design, section 3)
| Folder | May use | Never |
|---|---|---|
| src/domain | C++ standard library | Qt, files, network, clock |
| src/application | domain | Qt, SQL |
| src/ui | application, Qt | Game rules |

If a screen has to calculate something, the calculation belongs in the domain.

## Rules of the game
- WFRP 2nd edition only. Every rule has a page reference in its comment and its test, such as (2eCore p. 103).
- The rules come from the notes repo, Robert2B9/WFRP_Personal_Repo (private). Never invent a number. If the notes are unclear, ask.
- **Nothing from the books or the notes goes into this repo:** no tables, no text, no GM secrets. Tests use invented things ("Test Sword"). tools/check_no_game_data.sh guards part of this, not all of it.

## Before a pull request
```
cmake --preset linux -DCOMPANION_WARNINGS_AS_ERRORS=ON && cmake --build --preset linux && ctest --preset linux
git ls-files '*.cpp' '*.hpp' | xargs clang-format --dry-run -Werror
git ls-files '*.cpp' | xargs clang-tidy -p build/linux --quiet
tools/check_no_game_data.sh
```
