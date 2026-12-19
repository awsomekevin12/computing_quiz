# FRE 7831 Final Exam Study Workspace

Closed-book final exam prep workspace (`/teach` layout) turning 7 course lectures, homeworks, and quizzes into interactive HTML lessons and printable reference sheets.

## Where things live

| Path | What it holds |
|---|---|
| [MISSION.md](MISSION.md) | Exam goal, success criteria, and out-of-scope boundaries |
| [NOTES.md](NOTES.md) | Exam format, scope rules, and strict one-lesson-at-a-time workflow |
| [RESOURCES.md](RESOURCES.md) | Index of all 7 lecture PDFs, quizzes, homeworks, and external docs |
| `All lectures/` | Primary source slide decks (`Part 1` through `Part 7`) |
| `All Homeworks/` | Course C++/Python homework and lab repos (`HW1`–`HW5`, `Lab 1`) |
| `All quizzes/` | Sample finals, Quiz 1 samples, Quiz 2 repo and PDF |
| `assets/` | Shared CSS (`tufte-course.css`) and JS (`exam-widgets.js`) reused by all lessons |
| `lessons/` | Completed interactive HTML lessons (`000N-<topic>.html`) |
| `reference/` | Printable Tufte-style cheat sheets (`0N-<topic>.html`) |

## Route by task

| If | Go to | Then stop at |
|---|---|---|
| starting a session or checking scope | [MISSION.md](MISSION.md) and [NOTES.md](NOTES.md) | confirm which lesson `N` is next |
| checking progress / status | scan `lessons/` and `reference/` | report which parts are built vs. remaining |
| building lesson `N` | [RESOURCES.md](RESOURCES.md) -> only `Part N` PDF + paired HW/Quiz + `assets/` | write `lessons/000N-*.html` and `reference/0N-*.html`, then wait for learner review |

## Hard rule: do not bulk-read lecture slides

The PDFs in `All lectures/` are very large (1.4–6.3 MB, 40–99 slides each). **Never read or scan lecture decks that do not apply to your current lesson or task.** Load only the single `Part N` lecture PDF (and its paired homework/quiz files) needed for the active request.
