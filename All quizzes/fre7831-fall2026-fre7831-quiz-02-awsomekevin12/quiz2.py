import sqlite3
from pathlib import Path

from fre_queue import Queue
from fre_stack import Stack


DB_PATH = Path(__file__).with_name("MarketData.db")
SYMBOL = "TGT"
START_DATE = "2026-11-02"
END_DATE = "2026-12-02"
WINDOW_SIZE = 3

# SELECT Date, Close, Volume FROM DailyTrades WHERE Symbol=SYMBOL AND Date BETWEEN
# START_DATE and END_DATE ORDER-BY DATE ASC

def main():
    
    conn = sqlite3.connect(DB_PATH)
    
        
    cursor = conn.cursor()
    
    cursor.execute("SELECT Date, Close, Volume FROM DailyTrades WHERE Symbol = 'TGT' AND Date >= '2026-11-02' AND Date <= '2026-12-02' ORDER BY Date ASC")
    
    rows = cursor.fetchall()
        
        

    win = Queue()
    
    transitions = Stack()
    
    full_win = 0
    prev_state = None


    for trade_date, close, volume in rows:
        
        win.enqueue(close)
        
        if len(win) == 4:
            
            win.dequeue()

        if len(win) == WINDOW_SIZE:
            
            full_win += 1
            
            mean = sum(win) / WINDOW_SIZE

            # state above below or at moving average, what is this ind? 
            if close > mean:
                state = "ABOVE"
                
            elif close < mean:
                state = "BELOW"
            else:
                state = "AT"

            if prev_state is not None and state != prev_state:
                
                transitions.push((trade_date, prev_state, state, close, mean, volume))
            prev_state = state

    transition_count = len(transitions)

    print("Kevin Zhang, TGT | From 11-02-2026 to 12-02-2026 ")
    
    
    print("Date        From     To     Close    Mean      Volume")

    while not transitions.is_empty():
        
        trade_date, from_state, to_state, close, mean, volume = transitions.pop()
        print(
            f"{trade_date}  {from_state}  {to_state}   {close}   {mean:.4f}    {int(volume)}"
        )

    print(
        f"Rows: {len(rows)} | Full windows: {full_win} | Transitions: {transition_count}"
    )


if __name__ == "__main__":
    main()

# Kevin Zhang, TGT | From 11-02-2026 to 12-02-2026 
# Date        From     To     Close    Mean      Volume
# 2026-12-02  BELOW  ABOVE   176.26   172.8433    5790400
# 2026-11-27  ABOVE  BELOW   171.97   173.4167    1665600
# 2026-11-23  BELOW  ABOVE   168.19   167.1600    4407300
# 2026-11-20  ABOVE  BELOW   165.83   166.4067    6952300
# 2026-11-18  BELOW  ABOVE   165.93   161.9267    12213100
# 2026-11-10  ABOVE  BELOW   161.78   162.0300    4170700
# 2026-11-09  BELOW  ABOVE   165.9   160.7533    4873300
# 2026-11-05  ABOVE  BELOW   157.95   158.4833    4195000
# Rows: 22 | Full windows: 20 | Transitions: 8
