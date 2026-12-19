# HW5 Starter Repo State (Initial commit 12fe289)

The GitHub Classroom starter repository for Homework 5 contained **no starter .py file** — only:
1. README.md (the prompt instructions)
2. MarketData.db (the 5-table SQLite database from Lab 1)

Students built hw5.py by combining and adapting two code examples from **Lecture Part 6**:
- **Slides 41–42 (yfinance single-ticker snippet):**
  `python
  data = yf.download("AAPL", start="2026-10-01", end="2026-10-31", interval="1d", auto_adjust=False)
  data = data.stack(level=1, future_stack=True).rename_axis(['Date', 'Ticker']).reset_index(level=1)
  `
- **Slides 59–66 (EODMarketData.py EODHD + SQLite script):** included insert_or_ignore, get_daily_data, and get_intraday_data for ['AAPL.US', 'MSFT.US', 'GOOGL.US'].

See [../BEFORE_AND_AFTER.md](../BEFORE_AND_AFTER.md) for every exact adaptation made to build [../hw5.py](../hw5.py).