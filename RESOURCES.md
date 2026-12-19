# FRE 7831 Network Computing & Financial Data Resources

## Knowledge

### Primary Course Lecture Decks (Ground-Truth Exam Scope)
- [Lecture Part 1: _Market Data & JSON_](./All%20lectures/Part%201-Market%20Data%20&%20JSON%20(4).pdf)
  78-slide deck covering Capital Markets Data taxonomy (Reference, Business, Static data), identifier systems (CUSIP, CUSIP6, ISIN, SEDOL, QUICK, RIC, DUNS, MIC), JSON syntax/data types, EODHD REST endpoints, and HW1 intraday timestamp conversion. Use for: T/F market-data & JSON traps, Sample Final Q1 diagram explanation, and HW1 C++ patterns.
- [Lecture Part 2: _Relational Database & SQLite3_](./All%20lectures/Part%202-Relational%20Database%20&%20Sqlite3%20(2).pdf)
  42-slide deck covering RDBMS theory, keys, E-R relationships, normalization from flat tables, SQLite3 storage classes/affinity, SQL DDL/DML/joins/aggregations, and SQLite3 C/C++ API (`sqlite3_open`, `sqlite3_exec`, `sqlite3_get_table`). Use for: E-R normalization (Sample Final Q3), SQL query interpretation/writing (Q2–Q3), and C++ SQLite inserts (Q4).
- [Lecture Part 3: _Curl-Json-Sqlite Lab_](./All%20lectures/Part%203-Curl-Json-Sqlite-Lab%20(1).pdf)
  40-slide deck walking through the 5-table `MarketData.db` schema (`Markets`, `Issuers`, `Stocks`, `DailyTrades`, `IntradayTrades`), composite keys, `ON DELETE CASCADE ON UPDATE CASCADE`, OOP `Trade`/`DailyTrade`/`IntradayTrade`/`Stock` inheritance, and C++ ETL pipeline. Use for: Quiz 1 & Final SQL queries on `MarketData.db` and C++ OOP/STL iterator patterns.
- [Lecture Part 4: _Big Data and Hadoop_](./All%20lectures/Part%204-Big%20Data%20and%20Hadoop.pdf)
  43-slide deck covering Big Data Vs, schema-on-read vs. schema-on-write, HDFS (NameNode/DataNode/blocks/replication), MapReduce phases (Input, Splitting, Mapping, Shuffling, Reducing, Final Result), and C++ multithreaded `WordCounter` MapReduce. Use for: Big Data T/F questions and Sample Final Q5, Q6, Q9.
- [Lecture Part 5: _Lab 2 — Hadoop, Hive & DBeaver_](./All%20lectures/Part5_Lab2_Hadoop_Hive_DBeaver%20(2).pdf)
  99-slide deck covering Hive tables/HiveQL (`ROW FORMAT DELIMITED`, `INSERT OVERWRITE`, `LEFT OUTER JOIN`) and querying Hive/Hadoop tables via DBeaver and Python DB-API cursor scripts. Use for: Sample Final Q8 (HiveQL DDL/DML) and Python cursor extraction patterns (skip legacy cluster-admin boilerplate).
- [Lecture Part 6: _Python for Financial Data Analysis_](./All%20lectures/Part%206-Python%20for%20Financial%20Data%20Analysis%20(1).pdf)
  68-slide deck covering Python internals (`dict` hash tables vs. `list`/`tuple`/`set`, mutability), OOP (`Stack`/`Queue` subclassing `list`), Python `sqlite3` DB-API (`connect`, `cursor`, `execute`, `executemany`, `commit`), `numpy`, `pandas`, `yfinance`, and EODHD Python API. Use for: Python T/F traps, Sample Final Q10 bug-spotting, Quiz 2 stack/queue patterns, and HW5.
- [Lecture Part 7: _DuckDB and Multi-Agent Equity Research_](./All%20lectures/Part%207%20DuckDB%20and%20Multi-Agent%20Equity%20Research.pdf)
  81-slide final lecture (confirmed testable!) covering DuckDB in-process OLAP architecture (columnar storage, vectorized execution, autocommit, direct CSV/Parquet querying vs. SQLite row-oriented OLTP) and LangGraph Multi-Agent Equity Research workflows (nodes, state reducers, point-in-time cutoffs, structured risk-judge rules). Use for: new Final Exam T/F, short-answer, and SQL/Python questions.

### Course Quizzes, Sample Exams & Homework Repositories
- [Final Exam Sample Questions](./All%20quizzes/FinalExam_Sample_Questions.pdf) & [Official Answer Key](./All%20quizzes/FinalExam_Sample_Questions_Answer_Keys.pdf)
  10 canonical exam problems showing exact grading style, brevity expectations, SQL formatting, C++ STL/multithreading completions, and Python "false-positives penalized" bug hunting.
- [Quiz 1 Sample 1](./All%20quizzes/Sample_Quiz1_Question_AnswerKey.pdf) & [Quiz 1 Sample 2](./All%20quizzes/Sample_Quiz1_Question_Additional_AnswerKey.pdf)
  Multi-table `MarketData.db` SQL join and aggregation queries (`round()`, `printf("%.3f", ...)`, intraday returns, `GROUP BY Symbol, Date`).
- [Fall 2026 Quiz 2 Repo (`quiz2.py`, `fre_queue.py`, `fre_stack.py`)](./All%20quizzes/fre7831-fall2026-fre7831-quiz-02-awsomekevin12/quiz2.py) & [Fall 2025 Quiz 2 PDF](./All%20quizzes/FRE7831_Fall2025_Quiz2%20(1).pdf)
  Python `sqlite3` cursor queries paired with `Queue` (sliding window moving average) and `Stack` (EOD-to-SOD reverse chronological trend/transition reporting).
- [Homeworks 1–5 & Lab 1 (`./All Homeworks/`)](./All%20Homeworks/)
  Working C++ (`HW1`, `HW2`, `Lab 1`, `HW3`, `HW4`) and Python (`HW5`) implementations used across the semester.

### Authoritative External References (Cited in Lecture Slides)
- [Book: _Market Data Explained: A Practical Guide to Global Capital Markets Information_ — Mark Alvarez (Butterworth-Heinemann)](https://www.elsevier.com/books/market-data-explained/alvarez/978-0-7506-8055-4)
  Primary textbook behind Part 1's diagrams and definitions of Reference, Business, and Static data.
- [RFC 8259: _The JavaScript Object Notation (JSON) Data Interchange Format_](https://datatracker.ietf.org/doc/html/rfc8259)
  Official specification for JSON objects, arrays, strings, numbers (no octal/hex/NaN/Infinity), booleans, and `null`.
- [libcurl C API Documentation (`curl_easy_setopt`)](https://curl.se/libcurl/c/curl_easy_setopt.html) & [JsonCpp Documentation](https://github.com/open-source-parsers/jsoncpp)
  Official references for `CURLOPT_WRITEFUNCTION`, `CURLOPT_WRITEDATA`, `Json::Reader`, and `Json::Value`.
- [SQLite SQL & C/Python API Docs](https://www.sqlite.org/docs.html) & [Python `sqlite3` Standard Library Docs](https://docs.python.org/3/library/sqlite3.html)
  Authoritative specs for SQLite type affinity, `INSERT OR IGNORE`, C `sqlite3_exec`/`sqlite3_get_table`, and Python DB-API 2.0 transactions.
- [DuckDB Documentation](https://duckdb.org/docs/)
  Official reference for DuckDB's in-process columnar OLAP engine, vectorized query execution, and SQL extensions.

## Wisdom (Communities)

> Note: With 2–3 days until a closed-book final exam, 95% of your time belongs in active retrieval against the primary course materials above; reach for communities only after the exam or for sanity-checking conceptual "why" questions with classmates.

- **NYU Tandon FRE 7831 Course Forum (Brightspace / Ed Discussion) & Classmate Study Group**
  Highest-signal peer community for instructor announcements, last-minute exam logistics, and testing each other orally on the 40 True/False traps.
- [Quantitative Finance Stack Exchange](https://quant.stackexchange.com/)
  High-moderation Q&A for real-world market data conventions (corporate actions, adjusted close calculations, dual listings/ADRs, point-in-time fundamental data).
- [DuckDB Discord & GitHub Discussions](https://duckdb.org/community/)
  Practitioner community for modern financial analytics engineering with DuckDB, Parquet, and Python pipelines.
