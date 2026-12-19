# Teaching Notes & Learner Preferences

## Exam Blueprint & Scope Rules
- **Course**: NYU Tandon FRE 7831 (Financial Computing / Network Computing in Finance, Fall 2026).
- **Exam Format**: Closed-book, on paper, in 2–3 days.
  1. **~40 True/False questions**: Crystallized factual knowledge directly from lecture slides & quizzes (e.g., "Is Big Data schema-on-read or schema-on-write?", "Is a Python `dict` implemented as a list of tuples?").
  2. **Short Answer & Diagram questions**: Explaining concepts concisely (e.g., identifying Map vs. Reduce operations and why, capital markets data relationships, normalizing a flat table into an E-R relational schema, DuckDB / multi-agent concepts from Lecture 7).
  3. **SQL query writing & interpretation**: Writing and explaining SQL queries modeled on class/homework/lab queries (`JOIN`, `LEFT OUTER JOIN`, `GROUP BY`, `ORDER BY`, aggregates, self-joins for pairs trading).
  4. **Python & C++ coding / debugging**: Writing short snippets and circling/fixing bugs without marking valid code wrong (Python `sqlite3`/cursor scripts, dicts/lists/tuples/stacks/queues/pandas; C++ STL `map`/`vector` iterators, $O(1)$ direct indexing, multithreaded MapReduce, `sqlite3_exec`).
- **Scope Rule**:
  - Ground everything strictly in `All lectures/Part 1..Part 7`, `All quizzes/`, and `All Homeworks/`.
  - **Lab 2 note**: Lab 2 changed this year — students used a Python cursor script to query a SQL/Hive table in Hadoop and extract cleaned data; skip deep Hadoop/Hue admin setup steps while preserving lecture-slide concepts from Part 4 & Part 5 plus Python DB-API cursor querying.
  - **Lecture 7 (`Part 7 DuckDB and Multi-Agent Equity Research.pdf`)**: Explicitly confirmed to be on the final exam even though it is missing from older practice exams.

## Study Workflow Preference (Updated User Directive)
- **Teaching Style & UI Preference (CRITICAL — Direct User Feedback)**:
  - **Full-screen dark-themed layout**: Lessons must be **dark-themed** (including dark-harmonized SVG illustrations) and fill the full browser screen (`max-width: 100%`, generous fluid width — NEVER cram content into a narrow `68ch` / `1120px` centered strip with huge empty side margins).
  - **Deeply intuitive flowing prose over bullet-point dumps**: Do NOT write choppy bullet lists, cramped summary tables, or over-styled UI chrome. The learner explicitly prefers **lots of clear, intuitive, conversational text** that explains the *why* and builds real intuition from scratch.
  - **Split theory, quizzes, and homeworks into separate unhurried lessons with complete line-by-line code walkthroughs**: Never cram lecture theory + a quiz + a homework into one dense mega-file where later chapters rush through code. Give each coding assignment or quiz its own dedicated supplemental lesson (like `0004b`, `0006b`, `0006c`) that walks through **every single line of code** simply and intuitively in plain English.
  - **Native HTML math only (NO raw `$...$` LaTeX or raw Markdown in HTML)**: Lessons run offline without MathJax/KaTeX; always write math using native HTML (`<em>O</em>(<em>n</em><sup>2</sup>)`, `<sub>`, `<sup>`) rather than `$...$`.
  - **Rich visual illustrations**: Include large, clear inline SVG illustrations/diagrams throughout the prose to make every architecture, data flow, memory layout, and algorithm visually obvious.
  - **Time-crunch direct worked solutions & starter-to-solution diffs**: Under final-hour time pressure, show **all complete answers upfront** with side-by-side Before/After file diffs (what exact lines change vs. intuitive explanations of the rest of the file) rather than withholding answers as DIY coding exercises.
- **INTERACTIVE HTML LESSONS & DRILLS**: For each lecture $N$:
  1. Load **only** that lecture's PDF (`Part N`) and its directly paired Homework / Quiz files (never bulk-read other decks).
  2. Build a zero-fluff interactive HTML drill page (`./lessons/000N-...-drill.html`) reusing `./assets/tufte-course.css` and `./assets/exam-widgets.js` with:
     - Heavy True/False trap gauntlet (with "Drill Missed" & slide citations)
     - Closed-book short-answer recall prompts
     - SQL / C++ / Python code writing prompts
     - Bug Hunter (false-positives penalized)
  3. Open the drill page for the learner, review any HW code they want checked (giving analogous examples rather than direct spoilers), and discuss anything they missed before moving to Lecture $N+1$.
- **SQL JOIN Style Preference**: Always write canonical SQL answers using explicit `JOIN ... ON ...` syntax (not implicit comma-separated `FROM A, B WHERE A.id = B.id` joins).

## Pedagogical Design Notes
- Because the exam is **closed-book on paper in 2–3 days**, prioritize **desirable difficulty & retrieval practice**:
  - True/False trap gauntlets with immediate explanations and exact slide citations.
  - Equal-length multiple-choice options (same word count, near-identical character count, zero formatting tells) per `/teach` rules.
  - Fill-in-the-blank / handwritten-simulation code & SQL prompts + "spot only the real bugs" exercises (penalizing false positives just like Q10 on the sample final).
  - Printable Tufte-style `./reference/*.html` cheat sheets for rapid offline review between sessions.

## Homework Repos State (Important for Future Agents)
- All 6 repos inside `All Homeworks/` (`hw01`, `hw02`, `hw-03`, `hw04`, `hw05`, and `lab-01`) have been **intentionally `git reset --hard` to their initial starter commit** so the learner can redo every assignment from scratch as exam practice.
- Do **not** assume the working directories contain finished solutions; the learner's original finished commits remain safely on `origin/main` in each repo for comparison/review when requested.
- The learner's local EODHD API key has been pre-populated in `hw01/config.csv`, `lab-01/config.csv`, and `hw05/env.py` (untracked/local edits — do not overwrite or commit/push secrets).
