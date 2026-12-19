# Lab 1 — Before & After (Starter vs. Final Solution)

- **Original untouched starter code:** [./before/](./before/) (Initial commit a957026)
- **Final solved code:** files in this folder (Finished lab 7ea4af2)

## Summary of Changes Made to Solve Lab 1

All changes were in **MarketDataLab.cpp** (filling in Menu Options A, B, C, D, and E while keeping Database.cpp, MarketData.cpp, Stock.h, and Util.cpp unchanged):

1. **Case A — Created DailyTrades & IntradayTrades tables with composite PKs and ON DELETE CASCADE ON UPDATE CASCADE:**
   - DailyTrades: PRIMARY KEY(Symbol, Date) + FOREIGN KEY(Symbol) REFERENCES Stocks(Symbol) ON DELETE CASCADE ON UPDATE CASCADE.
   - IntradayTrades: PRIMARY KEY(Symbol, Date, Timestamp) + FOREIGN KEY(Symbol, Date) REFERENCES DailyTrades(Symbol, Date) ON DELETE CASCADE ON UPDATE CASCADE.
2. **Case B — Fetched Daily & 5-Minute Intraday JSON for every symbol in config.csv:**
   - Converted start_date and end_date strings to 	ime_t epoch seconds via DateStringToDateStruct + DateToSeconds for EODHD's intraday rom=/	o= parameters.
   - Looped over symbols, fetched daily & intraday JSON via RetrieveMarketData, populated Stock with PopulateDailyTrades and PopulateIntradayTrades, and stored stockMap[symbol] = myStock.
3. **Case C — Inserted stockMap trades into DailyTrades and IntradayTrades:**
   - Iterated through stockMap, formatted INSERT INTO DailyTrades(...) and INSERT INTO IntradayTrades(...) via sprintf, and executed via ExecuteSQL.
4. **Cases D & E — Displayed DailyTrades and IntradayTrades:**
   - Executed ShowTable(db, "SELECT * from DailyTrades;") and ShowTable(db, "SELECT * from IntradayTrades;").

## Exact Code Diff (efore → fter)

``diff
diff --git a/MarketDataLab.cpp b/MarketDataLab.cpp
index 1b13b94..31eafc2 100644
--- a/MarketDataLab.cpp
+++ b/MarketDataLab.cpp
@@ -37,7 +37,7 @@ int main(void)
             cout << "X - Exit" << endl << endl;
 
             cout << "Enter selection: ";
-            std::cin >> selection;
+            cin >> selection;
 
             switch (selection)
             {
@@ -53,10 +53,41 @@ int main(void)
                 sql_DropaTable = "DROP TABLE IF EXISTS IntradayTrades";
                 DropTable(db, sql_DropaTable.c_str());
 
+                cout <<"Create DailyTrades Table\n";
+                // sql_CreateDailyTrades="Create table if not exists "
+
+                string sql_CreateTableDaily = string("CREATE TABLE IF NOT EXISTS DailyTrades ")
+                    + "(Symbol CHAR(20) NOT NULL,"
+                    + "Date CHAR(20) NOT NULL,"
+                    + "Open REAL NOT NULL,"
+                    + "High REAL NOT NULL,"
+                    + "Low REAL NOT NULL,"
+                    + "Close REAL NOT NULL,"
+                    + "Adjusted_close REAL NOT NULL,"
+                    + "Volume INT NOT NULL,"
+                    + "PRIMARY KEY(Symbol, Date),"
+                    + "Foreign Key(Symbol) references Stocks(Symbol)\n"
+                    + "ON DELETE CASCADE\n"
+                    + "ON UPDATE CASCADE"
+                    + ");";
+                ExecuteSQL(db, sql_CreateTableDaily.c_str());
                 
-                
-                
-                
+                cout<<"Create IntradayTrades table \n";
+                string sql_CreateTableIntra = string("CREATE TABLE IF NOT EXISTS IntradayTrades ")
+                    + "(Symbol CHAR(20) NOT NULL,"
+                    + "Date CHAR(20) NOT NULL,"
+                    + "Timestamp CHAR(20) NOT NULL,"
+                    + "Open REAL NOT NULL,"
+                    + "High REAL NOT NULL,"
+                    + "Low REAL NOT NULL,"
+                    + "Close REAL NOT NULL,"
+                    + "Volume INT NOT NULL,"
+                    + "PRIMARY KEY(Symbol, Date, Timestamp),"
+                    + "Foreign Key(Symbol, Date) references DailyTrades(Symbol, Date)\n"
+                    + "ON DELETE CASCADE\n"
+                    + "ON UPDATE CASCADE\n"
+                    + ");";
+                ExecuteSQL(db, sql_CreateTableIntra.c_str());
                 
                 
                 
@@ -82,8 +113,47 @@ int main(void)
                 string end_date = config_map["end_date"];
                 string api_token = config_map["api_token"];
                 vector<string> symbols = split(config_map["symbol"], ',');
-            
-               
+
+                // convert into start date seconds
+
+                // time_t DateToSeconds(int year, int month, int day, int hour, int min, int sec)
+
+                DateStruct sds = DateStringToDateStruct(start_date);
+                time_t start_date_seconds = DateToSeconds(stoi(sds.year), stoi(sds.month),stoi(sds.day),0,0,0);
+                // DateStruct start_date_seconds = SecondsToDateStruct(sdss);
+                
+                DateStruct eds = DateStringToDateStruct(end_date);
+                time_t end_date_seconds= DateToSeconds(stoi(eds.year),stoi(eds.month),stoi(eds.day));
+                // DateStruct end_date_seconds = SecondsToDateStruct(edss);
+                
+                
+                for (auto& symbol: symbols){
+                    string urlRequest = daily_url_common + symbol + ".US?from=" + start_date +
+                    "&to=" + end_date + "&api_token=" + api_token + "&period=d&fmt=json";
+                    cerr << "Requesting URL: " << urlRequest << endl;
+
+                    string intraday_data_url_request = intraday_url_common + symbol + ".US?"
+                        + "from=" + to_string(start_date_seconds) + "&to=" + to_string(end_date_seconds)
+                        + "&api_token=" + api_token + "&interval=5m&fmt=json";
+                    
+                    string readBuffer;
+                    RetrieveMarketData(urlRequest, readBuffer);
+
+                    string intradayBuffer;
+                    RetrieveMarketData(intraday_data_url_request, intradayBuffer);
+
+                    Stock myStock(symbol);
+                    PopulateIntradayTrades(intradayBuffer, myStock);
+                    
+                    PopulateDailyTrades(readBuffer,myStock);
+                    stockMap[symbol] = myStock;
+                }
+
+
+                
+
+                // Stock myStock(symbol);
+                // PopulateDailyTrades(readBuffer, myStock);
                 
             
                 
@@ -114,8 +184,31 @@ int main(void)
                 
                 
                 
+                for (const auto& pair: stockMap ){
+                    const vector<DailyTrade>& daily_trades = pair.second.GetDailyTrades();
+                    for (vector<DailyTrade>::const_iterator itr = daily_trades.begin(); itr != daily_trades.end(); itr++)
+                    {   
+                        char sql_Insert[250]; 
+                        memset(sql_Insert, '\0', sizeof(sql_Insert));
+                        sprintf(sql_Insert, "INSERT INTO DailyTrades(symbol, date, open, high, low, close, adjusted_close, volume) VALUES(\"%s\", \"%s\", %.4f, %.4f, %.4f, %.4f, %.4f, %d)",
+                                            pair.first.c_str(),itr->GetDate().c_str(), itr->GetOpen(), itr->GetHigh(), itr->GetLow(),
+                                            itr->GetClose(), itr->GetAdjustedClose(), itr->GetVolume());
+
+                        ExecuteSQL(db, sql_Insert);}
+                
+                    
+                    const vector<IntradayTrade>& intraday_trades = pair.second.GetIntradayTrades();
+                    for (vector<IntradayTrade>::const_iterator itr = intraday_trades.begin(); itr != intraday_trades.end(); itr++)
+                    {   
+                        char sql_Insert[250]; 
+                        memset(sql_Insert, '\0', sizeof(sql_Insert));
+                        sprintf(sql_Insert, "INSERT INTO IntradayTrades(symbol, date, timestamp, open, high, low, close, volume) VALUES(\"%s\", \"%s\",\"%s\",%.4f, %.4f, %.4f, %.4f, %d)",
+                                            pair.first.c_str(),itr->GetDate().c_str(), itr->GetTimestamp().c_str(), itr->GetOpen(), itr->GetHigh(), itr->GetLow(),
+                                            itr->GetClose(), itr->GetVolume());
+
+                        ExecuteSQL(db, sql_Insert);}
                 
-                
+                    }
                 
                 
                 
@@ -143,7 +236,9 @@ int main(void)
                 
                 
                 
-                
+                string sql_Select = string("SELECT * from DailyTrades;");
+                ShowTable(db, sql_Select.c_str());
+
                 
                 
                 
@@ -156,7 +251,9 @@ int main(void)
             case 'e':
             {
                 
-                
+                string sql_Select = string("SELECT * from IntradayTrades;");
+                ShowTable(db, sql_Select.c_str());
+
                 
                 
                 
@@ -176,7 +273,7 @@ int main(void)
                 break;
 
             default:
-                std::cout << "\n Invalid selection";
+                cout << "\n Invalid selection";
                 break;
             }
         }
@@ -185,14 +282,14 @@ int main(void)
         CloseDatabase(db);
 
     }
-    catch (const std::exception& ex)
+    catch (const exception& ex)
     {
-        std::cerr << "Exception occurred: " << ex.what() << std::endl;
+        cerr << "Exception occurred: " << ex.what() << endl;
         return 1;
     }
     catch (...)
     {
-        std::cerr << "Unknown error occurred." << std::endl;
+        cerr << "Unknown error occurred." << endl;
         return 2;
     }
 

``