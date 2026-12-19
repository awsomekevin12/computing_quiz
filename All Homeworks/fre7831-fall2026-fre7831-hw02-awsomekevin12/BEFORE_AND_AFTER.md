# Homework 2 — Before & After (Starter vs. Final Solution)

- **Original untouched starter code:** [./before/](./before/) (Initial commit 671c323)
- **Final solved code:** files in this folder (Finished Hw 8f1dfd2)

## Summary of Changes Made to Solve HW2

1. **Database.cpp — Safe NULL printing in ShowTable:**
   - Guarded esults[cellPosition] with (results[cellPosition] ? results[cellPosition] : "NULL") so market orders with a NULL Price don't crash std::cout << (const char*)nullptr!
2. **HW2.cpp — Implemented Menu Options A, B, C, and D for normalized 4-table SQLite schema:**
   - **Case A (Create Tables):** Executed CREATE TABLE IF NOT EXISTS for Symbols, Traders, Orders (with nullable Price real and FOREIGN KEY(Symbol) REFERENCES Symbols(Symbol)), and Executions (with composite PRIMARY KEY(ExecutionID, TraderID) and foreign keys to Orders and Traders).
   - **Case B (Populate Tables):** Looped over sSymbols, sTraders, sOrders (inserting SQL NULL when [1] price string is empty), and sExecutions using ExecuteSQL.
   - **Case C (Display Tables):** Called ShowTable(db, "SELECT * FROM ...;") on all 4 tables.
   - **Case D (Reconstruct Flat Table via 4-Table JOIN):** Joined Executions e, Orders o, Symbols s, and Traders t on OrderID, Symbol, and TraderID.

## Exact Code Diff (efore → fter)

``diff
diff --git a/Database.cpp b/Database.cpp
index bebe13e..6d6ce5c 100644
--- a/Database.cpp
+++ b/Database.cpp
@@ -52,7 +52,7 @@ void ShowTable(sqlite3* db, const char* sql_stmt)
             int cellPosition = (rowCtr * columns) + colCtr;
             std::cout.width(12);
             std::cout.setf(std::ios::left);
-            std::cout << results[cellPosition] << " ";
+            std::cout << (results[cellPosition] ? results[cellPosition] : "NULL") << " ";
         }
         std::cout << std::endl;
         if (rowCtr == 0) {
diff --git a/HW2.cpp b/HW2.cpp
index b42eaee..4358a13 100644
--- a/HW2.cpp
+++ b/HW2.cpp
@@ -81,121 +81,43 @@ int main()
                 sql_DropaTable = "Drop table if exists Traders;";
                 DropTable(db, sql_DropaTable.c_str());
             
-                /*
-                Create Table if not exists Symbols (
-                    Symbol 		text 			Primary Key Not Null,
-                    CUSIP 		text 			Not Null,
-                    CompanyName	text			Not Null
-                );
-
-                Create Table if not exists Traders (
-                    TraderID 	text 		Primary Key Not Null,
-                    LastName	text 		Not Null,
-                    FirstName	text		Not Null,
-                    Email		text		Not Null,
-                    Phone		text		Not Null
-                );
-
-                Create Table if not exists Orders (
-                    OrderID		text				Primary Key	Not Null,
-                    Price		real				,
-                    Quantity	integer			    Not Null,
-                    Side		char(1)			    Not Null,
-                    OrderType	text				Not Null,
-                    Symbol		text				Not Null,
-                    Foreign Key(Symbol) references Symbols(Symbol)
-                );
-
-                Create Table if not exists Executions (
-                    ExecutionID	    text	            Not Null,
-                    Status			char(1)			    Not Null,
-                    Exchange		char(1)			    Not Null,
-                    FreeText		text				,
-                    OrderID			text				Not Null,
-                    TraderID		text                Not Null,
-                    PRIMARY KEY(ExecutionID, TraderID),
-                    Foreign Key(OrderID) references Orders(OrderID),
-                    Foreign Key(TraderID) references Traders(TraderID)
-                );
-                */
-
-                cout << "Creating Symbols table ..." << endl;
-                string sql_CreateTable = string("Create table if not exists Symbols ")
-                    + "(Symbol text Primary Key Not Null,"
-                    + "CUSIP text Not Null,"
-                    + "CompanyName text	Not Null"
-                    + ");";
-
-                ExecuteSQL(db, sql_CreateTable.c_str());
-
-  
-                
-                
-                
-                
+                cout << "Creating 4 tables ..." << endl;
+                ExecuteSQL(db, "Create table if not exists Symbols (Symbol text Primary Key Not Null, CUSIP text Not Null, CompanyName text Not Null);");
+                ExecuteSQL(db, "Create table if not exists Traders (TraderID text Primary Key Not Null, LastName text Not Null, FirstName text Not Null, Email text Not Null, Phone text Not Null);");
+                ExecuteSQL(db, "Create table if not exists Orders (OrderID text Primary Key Not Null, Price real, Quantity integer Not Null, Side char(1) Not Null, OrderType text Not Null, Symbol text Not Null, Foreign Key(Symbol) references Symbols(Symbol));");
+                ExecuteSQL(db, "Create table if not exists Executions (ExecutionID text Not Null, Status char(1) Not Null, Exchange char(1) Not Null, FreeText text, OrderID text Not Null, TraderID text Not Null, Primary Key(ExecutionID, TraderID), Foreign Key(OrderID) references Orders(OrderID), Foreign Key(TraderID) references Traders(TraderID));");
                 break;
             }
             case 'B':
             case 'b':
             {
-                // INSERT INTO Symbols(Symbol, CUSIP, CompanyName) VALUES(\"%s\", \"%s\", \"%s\")
-
-                // INSERT INTO Traders(TraderID, LastName, FirstName, Email, Phone) 
-                //    VALUES(\"%s\", \"%s\", \"%s\", \"%s\", \"%s\")
-
-                // INSERT INTO Orders(OrderID, Price, Quantity, Side, OrderType, Symbol) 
-                //       VALUES(\"%s\", %.2f, %d, \"%s\", \"%s\", \"%s\")
-
-                // INSERT INTO Executions(ExecutionID, Status, Exchange, FreeText, OrderID, TraderID) 
-                //        VALUES(\"%s\", \"%s\", \"%s\", \"%s\", \"%s\", \"%s\")
-
-   
-                
-                
-                
-                
-                
-                
-                
+                cout << "Populating 4 tables ..." << endl;
+                for (auto& r : sSymbols)
+                    ExecuteSQL(db, ("INSERT INTO Symbols VALUES('" + r[0] + "', '" + r[1] + "', '" + r[2] + "');").c_str());
+                for (auto& r : sTraders)
+                    ExecuteSQL(db, ("INSERT INTO Traders VALUES('" + r[0] + "', '" + r[1] + "', '" + r[2] + "', '" + r[3] + "', '" + r[4] + "');").c_str());
+                for (auto& r : sOrders)
+                    ExecuteSQL(db, ("INSERT INTO Orders VALUES('" + r[0] + "', " + (r[1].empty() ? "NULL" : r[1]) + ", " + r[2] + ", '" + r[3] + "', '" + r[4] + "', '" + r[5] + "');").c_str());
+                for (auto& r : sExecutions)
+                    ExecuteSQL(db, ("INSERT INTO Executions VALUES('" + r[0] + "', '" + r[1] + "', '" + r[2] + "', '" + r[3] + "', '" + r[4] + "', '" + r[5] + "');").c_str());
+                break;
             }
             case 'C':
             case 'c':
             {
-                // SELECT * FROM Symbols;
-                // SELECT * FROM Traders;
-                // SELECT * FROM Orders;
-                // SELECT * FROM Executions;
-
-    
-                
-                
-                
-                
-                
-                
-                
-                
-                
-                
-                
-
+                ShowTable(db, "SELECT * FROM Symbols;");
+                cout << endl;
+                ShowTable(db, "SELECT * FROM Traders;");
+                cout << endl;
+                ShowTable(db, "SELECT * FROM Orders;");
+                cout << endl;
+                ShowTable(db, "SELECT * FROM Executions;");
                 break;
             }
             case 'D':
             case 'd':
             {
-        
-                
-                
-                
-                
-                
-                
-                
-                
-                
-                
-
+                ShowTable(db, "SELECT e.ExecutionID, e.Status, e.Exchange, e.FreeText, o.OrderID, o.Price, o.Quantity, o.Side, o.OrderType, s.Symbol, s.CUSIP, s.CompanyName, t.TraderID, t.LastName, t.FirstName, t.Email, t.Phone FROM Executions e JOIN Orders o ON e.OrderID = o.OrderID JOIN Symbols s ON o.Symbol = s.Symbol JOIN Traders t ON e.TraderID = t.TraderID;");
                 break;
             }
             case 'X':

``