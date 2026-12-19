# Homework 5 — Before & After (Starter State & Lecture Part 6 Templates vs. Final hw5.py)

- **Original starter repo (Initial commit 12fe289):** [./before/](./before/) — contained **only README.md and MarketData.db (no .py starter file)**!
- **Final solved code:** [./hw5.py](./hw5.py) (Finish hw 5 again 71a692b)

## What Was Built / Changed From Lecture Part 6's Slide Examples to Solve HW5

Because HW5 shipped without a starter Python file, [hw5.py](./hw5.py) was constructed by combining and modifying **two separate Lecture Part 6 examples** (the Slide 41–42 single-ticker yfinance snippet and the Slide 59–66 EODMarketData.py script) so both feeds persist cleanly into Lab 1's DailyTrades table in MarketData.db:

1. **Built get_yahoo_data(symbols, begdate, enddate) for ['TSLA', 'GS'] (adapting Part 6 Slides 41–42):**
   - Looped over multiple tickers (['TSLA', 'GS']) from 2026-11-01 to 	oday instead of a single hardcoded ticker.
   - Kept **uto_adjust=False** in yf.download(...) so Yahoo preserves the 'Adj Close' column alongside raw 'Close'.
   - Flattened Yahoo's 2-level MultiIndex column header via .stack(level=1, future_stack=True).rename_axis(['Date', 'Ticker']).reset_index(level=1) and concatenated all tickers with pd.concat(all_data).reset_index().
   - **Schema alignment changes for SQLite DailyTrades:** Renamed {'Ticker': 'Symbol', 'Adj Close': 'Adjusted_close'}, converted timestamps to ISO strings (df['Date'] = df['Date'].dt.strftime('%Y-%m-%d')), and ordered the exact 8 DailyTrades columns ['Symbol', 'Date', 'Open', 'High', 'Low', 'Close', 'Adjusted_close', 'Volume'].
2. **Adapted get_daily_data(api, symbols, start_date, end_date) for ['IBM.US', 'MSFT.US', 'GOOGL.US'] (from Part 6 Slides 62–63):**
   - Removed get_intraday_data (HW5 only persists daily data into DailyTrades).
   - Changed EODHD symbol list to ['IBM.US', 'MSFT.US', 'GOOGL.US'] and start date to 2026-11-01.
   - Stripped the .US exchange suffix when injecting the missing symbol key into each returned dict (ecord['symbol'] = symbol.split('.')[0]) so 'IBM.US' matches 'IBM' in MarketData.db, flattened across tickers with ll_eod_data.extend(eod_data), normalized 'date' to '%Y-%m-%d', and placed ['symbol', 'date'] first.
3. **Used insert_or_ignore(table, conn, keys, data_iter) + 	o_sql(..., if_exists='append', index=False, method=insert_or_ignore) in main():**
   - Built parameterized INSERT OR IGNORE INTO DailyTrades (...) VALUES (?,?,?,?,?,?,?,?) executed via conn.executemany(sql, data_iter) so existing (Symbol, Date) primary keys are skipped instead of raising sqlite3.IntegrityError.
   - Persisted **both** df_yahoo and df_daily into 'DailyTrades' inside a with sqlite3.connect('MarketData.db') as conn: context manager (auto-commits on clean exit) with if_exists='append' (preserving Lab 1's schema/keys) and index=False (preventing pandas from inserting a nonexistent index column).

## Complete Added Solution (hw5.py)

``python
import env
from eodhd import APIClient
import yfinance as yf
import datetime as dt
import pandas as pd
import sqlite3

pd.set_option('display.max_rows', 500)
pd.set_option('display.max_columns', 500)
pd.set_option('display.width', 1000)

def insert_or_ignore(table, conn, keys, data_iter):
    # Build placeholders matching the number of columns, e.g. "?, ?, ?"
    placeholders = ",".join(["?"] * len(keys))

    # Join the column names into a comma-separated list, e.g. "col1, col2, col3"
    cols = ", ".join(keys)

    # INSERT OR IGNORE skips rows that violate UNIQUE/PK constraints
    # (duplicates are ignored instead of raising IntegrityError)
    sql = f'INSERT OR IGNORE INTO {table.name} ({cols}) VALUES ({placeholders})'

    # Execute the parameterized insert for all rows from the iterator
    conn.executemany(sql, data_iter)


def get_yahoo_data(symbols, begdate, enddate):
    all_data = []
    for ticker in symbols:
        data = yf.download(ticker, start=begdate, end=enddate, interval="1d", auto_adjust=False)
        data = data.stack(level=1, future_stack=True).rename_axis(['Date', 'Ticker']).reset_index(level=1)
        all_data.append(data)

    df = pd.concat(all_data).reset_index()
    df = df.rename(columns={'Ticker': 'Symbol', 'Adj Close': 'Adjusted_close'})
    df['Date'] = df['Date'].dt.strftime('%Y-%m-%d')
    df = df[['Symbol', 'Date', 'Open', 'High', 'Low', 'Close', 'Adjusted_close', 'Volume']]
    return df


def get_daily_data(api: APIClient, symbols: list, start_date: str, end_date: str) -> pd.DataFrame:
    try:
        all_eod_data = []
        for symbol in symbols:
            try:
                eod_data = api.get_eod_historical_stock_market_data(
                    symbol=symbol,
                    period='d',
                    from_date=start_date,
                    to_date=end_date,
                    order='a'
                )
                # Add symbol column to each record
                for record in eod_data:
                    record['symbol'] = symbol.split('.')[0]
                all_eod_data.extend(eod_data)
                print(f"Fetched {len(eod_data)} EOD records for {symbol}")
            except Exception as e:
                print(f"Error fetching EOD data for {symbol}: {e}")

        if not all_eod_data:
            raise ValueError("No EOD data retrieved for any symbol")

        print(f"Total EOD records: {len(all_eod_data)} for {len(symbols)} symbols")
        # Convert to DataFrame
        df = pd.DataFrame(all_eod_data)
        # Convert 'date' to datetime and sort
        df['date'] = pd.to_datetime(df['date'])
        df.sort_values(['symbol', 'date'], inplace=True)
        # Normalize to ISO date string for consistent DB storage
        df['date'] = df['date'].dt.strftime('%Y-%m-%d')

        # Reorder columns to put symbol first
        cols = ['symbol', 'date'] + [col for col in df.columns if col not in ['symbol', 'date']]
        df = df[cols]
        return df
    except Exception as e:
        print(f"Error in get_daily_data: {e}")
        raise


def main() -> None:
    yahoo_symbols = ['TSLA', 'GS']
    eodhd_symbols = ['IBM.US', 'MSFT.US', 'GOOGL.US']
    begdate = dt.date(2026, 11, 1)
    enddate = dt.datetime.today().strftime('%Y-%m-%d')
    db_path = 'MarketData.db'
    try:
        df_yahoo = get_yahoo_data(yahoo_symbols, begdate, enddate)
        print(df_yahoo)

        api = APIClient(env.API_KEY)
        # Fetch daily data and save
        df_daily = get_daily_data(api, eodhd_symbols, begdate.strftime('%Y-%m-%d'), enddate)
        print(df_daily)

        # Append directly to existing table; rely on DB integrity for duplicates
        with sqlite3.connect(db_path) as conn:
            df_yahoo.to_sql('DailyTrades', conn, if_exists='append',
                            index=False, method=insert_or_ignore)
            df_daily.to_sql('DailyTrades', conn, if_exists='append',
                            index=False, method=insert_or_ignore)

    except Exception as e:
        print(f"Error: {e}")


if __name__ == '__main__':
    main()

``