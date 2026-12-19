from pathlib import Path

from fre_queue import Queue
from fre_stack import Stack


DB_PATH = Path(__file__).with_name("MarketData.db")
SYMBOL = ""  # Enter your assigned ticker.
START_DATE = ""  # Enter your assigned start date (YYYY-MM-DD).
END_DATE = ""  # Enter your assigned end date (YYYY-MM-DD).
WINDOW_SIZE = 3


def main():
    # Query DailyTrades for the assigned symbol and date window.
    # Classify three-session windows with Queue and report changes with Stack.
    pass


if __name__ == "__main__":
    main()
