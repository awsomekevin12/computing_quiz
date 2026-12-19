# Homework_Assignment_5
Use what you have learned in this topic<br>
Pull the daily market data for TSLA and GS from 2026/11/01 to today from Yahoo Finance<br>
To get the daily adjust_close price, set auto_adjust to False for downloading yfinance data<br>
**data = yf.download(ticker, start=begdate, end=enddate, period=“1d”, auto_adjust=False)**<br>
Use the EODHD Python API functions to pull the daily market data for IBM, MSFT, and GOOGL from 2026/11/01 to today.<br>
Persist the daily market data from both market feeds in the MarketData database you created in Lab1, such as<br>
**Insert OR Ignore into DailyTrades(Symbol, Date, Open, High, Low, Close, Adjusted_Close, Volume) Values("IBM","2026-11-02","258.12","259.87","252.36","252.51","252.51","5592891")**<br>

               

