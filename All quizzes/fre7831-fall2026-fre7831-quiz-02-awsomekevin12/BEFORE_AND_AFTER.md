# Quiz 2 — Before & After (Starter vs. Final Solution)

- **Original untouched starter code:** [./before/](./before/) (Initial commit de4c0d0)
- **Final solved code:** files in this folder (Finished quiz 7095311)

## Summary of Changes Made to Solve Quiz 2

re_queue.py (Queue(list) with enqueue / dequeue via self.pop(0)) and re_stack.py (Stack(list) with push / pop via super().pop()) were provided complete in the starter repo; all changes were in **quiz2.py**:

1. **Filled assigned parameters & queried MarketData.db:**
   - Set SYMBOL = "TGT", START_DATE = "2026-11-02", END_DATE = "2026-12-02" (WINDOW_SIZE = 3).
   - Queried SELECT Date, Close, Volume FROM DailyTrades WHERE Symbol = 'TGT' AND Date >= '2026-11-02' AND Date <= '2026-12-02' ORDER BY Date ASC via sqlite3.
2. **Sliding 3-session window classification with Queue (FIFO):**
   - Enqueued each session's close; whenever len(win) == 4 (> WINDOW_SIZE), called win.dequeue() to evict the oldest close.
   - Once len(win) == WINDOW_SIZE (3), incremented ull_win, computed mean = sum(win) / WINDOW_SIZE, and classified state as "ABOVE", "BELOW", or "AT".
   - Recorded regime changes (prev_state is not None and state != prev_state) onto 	ransitions.push((trade_date, prev_state, state, close, mean, volume)).
3. **Reverse-chronological transition reporting with Stack (LIFO):**
   - Saved 	ransition_count = len(transitions) **before** popping empties the stack!
   - Popped while not transitions.is_empty(): to print transitions from latest date (2026-12-02) back to earliest (2026-11-05), followed by the summary counts (Rows: 22 | Full windows: 20 | Transitions: 8).

## Exact Code Diff (efore → fter)

``diff
diff --git a/quiz2.py b/quiz2.py
index ab6d494..681c727 100644
--- a/quiz2.py
+++ b/quiz2.py
@@ -1,3 +1,4 @@
+import sqlite3
 from pathlib import Path
 
 from fre_queue import Queue
@@ -5,17 +6,93 @@ from fre_stack import Stack
 
 
 DB_PATH = Path(__file__).with_name("MarketData.db")
-SYMBOL = ""  # Enter your assigned ticker.
-START_DATE = ""  # Enter your assigned start date (YYYY-MM-DD).
-END_DATE = ""  # Enter your assigned end date (YYYY-MM-DD).
+SYMBOL = "TGT"
+START_DATE = "2026-11-02"
+END_DATE = "2026-12-02"
 WINDOW_SIZE = 3
 
+# SELECT Date, Close, Volume FROM DailyTrades WHERE Symbol=SYMBOL AND Date BETWEEN
+# START_DATE and END_DATE ORDER-BY DATE ASC
 
 def main():
-    # Query DailyTrades for the assigned symbol and date window.
-    # Classify three-session windows with Queue and report changes with Stack.
-    pass
+    
+    conn = sqlite3.connect(DB_PATH)
+    
+        
+    cursor = conn.cursor()
+    
+    cursor.execute("SELECT Date, Close, Volume FROM DailyTrades WHERE Symbol = 'TGT' AND Date >= '2026-11-02' AND Date <= '2026-12-02' ORDER BY Date ASC")
+    
+    rows = cursor.fetchall()
+        
+        
+
+    win = Queue()
+    
+    transitions = Stack()
+    
+    full_win = 0
+    prev_state = None
+
+
+    for trade_date, close, volume in rows:
+        
+        win.enqueue(close)
+        
+        if len(win) == 4:
+            
+            win.dequeue()
+
+        if len(win) == WINDOW_SIZE:
+            
+            full_win += 1
+            
+            mean = sum(win) / WINDOW_SIZE
+
+            # state above below or at moving average, what is this ind? 
+            if close > mean:
+                state = "ABOVE"
+                
+            elif close < mean:
+                state = "BELOW"
+            else:
+                state = "AT"
+
+            if prev_state is not None and state != prev_state:
+                
+                transitions.push((trade_date, prev_state, state, close, mean, volume))
+            prev_state = state
+
+    transition_count = len(transitions)
+
+    print("Kevin Zhang, TGT | From 11-02-2026 to 12-02-2026 ")
+    
+    
+    print("Date        From     To     Close    Mean      Volume")
+
+    while not transitions.is_empty():
+        
+        trade_date, from_state, to_state, close, mean, volume = transitions.pop()
+        print(
+            f"{trade_date}  {from_state}  {to_state}   {close}   {mean:.4f}    {int(volume)}"
+        )
+
+    print(
+        f"Rows: {len(rows)} | Full windows: {full_win} | Transitions: {transition_count}"
+    )
 
 
 if __name__ == "__main__":
     main()
+
+# Kevin Zhang, TGT | From 11-02-2026 to 12-02-2026 
+# Date        From     To     Close    Mean      Volume
+# 2026-12-02  BELOW  ABOVE   176.26   172.8433    5790400
+# 2026-11-27  ABOVE  BELOW   171.97   173.4167    1665600
+# 2026-11-23  BELOW  ABOVE   168.19   167.1600    4407300
+# 2026-11-20  ABOVE  BELOW   165.83   166.4067    6952300
+# 2026-11-18  BELOW  ABOVE   165.93   161.9267    12213100
+# 2026-11-10  ABOVE  BELOW   161.78   162.0300    4170700
+# 2026-11-09  BELOW  ABOVE   165.9   160.7533    4873300
+# 2026-11-05  ABOVE  BELOW   157.95   158.4833    4195000
+# Rows: 22 | Full windows: 20 | Transitions: 8

``