# Homework 1 — Before & After (Starter vs. Final Solution)

- **Original untouched starter code:** [./before/](./before/) (Initial commit a22ec17)
- **Final solved code:** files in this folder (Finished HW ec58be5)

## Summary of Changes Made to Solve HW1

1. **Stock.h — Added IntradayTrade class & storage in Stock:**
   - Created class IntradayTrade (	imestamp, datetime, open, high, low, close, olume) with operator<<.
   - Added ector<IntradayTrade> intraday_trades; and ddIntradayTrade(...) to Stock, plus intraday printing in Stock's operator<<.
2. **MarketData.h & MarketData.cpp — Implemented PopulateIntradayTrades(...) with UTC-to-NY timezone conversion:**
   - Declared and implemented PopulateIntradayTrades(const string& read_buffer, Stock& stock).
   - Parsed EODHD intraday JSON with Json::Reader / Json::Value, set setenv("TZ", "America/New_York", 1); tzset();, converted each Unix 	imestamp via localtime(&t) + strftime(..., "%Y-%m-%d %H:%M:%S", ny_tm), and pushed IntradayTrade objects into stock.
   - Removed noisy debug cout << read_buffer / cout << root prints from the starter functions.
3. **MarketDataJson.cpp — Added intraday config & EODHD intraday fetch:**
   - Added "url_intraday" to equiredKeys, built urlIntraday = url_intraday + symbol + ".US?api_token=" + api_token + "&interval=5m&fmt=json", called RetrieveMarketData + PopulateIntradayTrades, and printed myStock.

## Exact Code Diff (efore → fter)

``diff
diff --git a/MarketData.cpp b/MarketData.cpp
index ad2df06..5ebd3bf 100644
--- a/MarketData.cpp
+++ b/MarketData.cpp
@@ -2,6 +2,8 @@
 #include <curl/curl.h>
 #include <stdexcept>
 #include <iostream>
+#include <ctime>
+#include <cstdlib>
 
 #include "Stock.h"
 #include "MarketData.h"
@@ -40,9 +42,6 @@ void RetrieveMarketData(const string& url_request, string& read_buffer)
         throw std::runtime_error(std::string("curl_easy_perform() failed: ") + curl_easy_strerror(status));
     }
 
-    // Output the received data for debugging
-    std::cout << read_buffer << std::endl;
-
     // Clean up CURL handle
     curl_easy_cleanup(handle);
 }
@@ -61,8 +60,6 @@ void PopulateDailyTrades(const string& read_buffer, Stock& stock)
         throw std::runtime_error("Failed to parse JSON: " + reader.getFormattedErrorMessages());
     }
 
-    std::cout << "\nSucceed in parsing json\n" << root << std::endl;
-
     // Extract daily trade data from JSON and add to Stock
     string date;
     float open, high, low, close, adjusted_close;
@@ -80,3 +77,42 @@ void PopulateDailyTrades(const string& read_buffer, Stock& stock)
         stock.addDailyTrade(aTrade);
     }
 }
+
+// Parse the JSON buffer and populate the Stock object with intraday trades.
+// Throws std::runtime_error on JSON parsing failure.
+void PopulateIntradayTrades(const string& read_buffer, Stock& stock)
+{
+    // Parse JSON data
+    Json::Reader reader;
+    Json::Value root;
+    bool parsingSuccessful = reader.parse(read_buffer.c_str(), read_buffer.c_str() + read_buffer.size(), root);
+    if (!parsingSuccessful)
+    {
+        // Report parsing errors
+        throw std::runtime_error("Failed to parse JSON: " + reader.getFormattedErrorMessages());
+    }
+
+    // Convert timestamps to NY local time
+    setenv("TZ", "America/New_York", 1);
+    tzset();
+
+    // Extract intraday trade data from JSON and add to Stock
+    long timestamp;
+    float open, high, low, close;
+    int volume;
+    for (Json::Value::const_iterator itr = root.begin(); itr != root.end(); itr++)
+    {
+        timestamp = (*itr)["timestamp"].asInt64();
+        time_t t = timestamp;
+        struct tm* ny_tm = localtime(&t);
+        char datetime[128] = {0};
+        strftime(datetime, sizeof(datetime), "%Y-%m-%d %H:%M:%S", ny_tm);
+        open = (*itr)["open"].asFloat();
+        high = (*itr)["high"].asFloat();
+        low = (*itr)["low"].asFloat();
+        close = (*itr)["close"].asFloat();
+        volume = (*itr)["volume"].asInt();
+        IntradayTrade aTrade(timestamp, datetime, open, high, low, close, volume);
+        stock.addIntradayTrade(aTrade);
+    }
+}
diff --git a/MarketData.h b/MarketData.h
index 2b1024c..30c1c05 100644
--- a/MarketData.h
+++ b/MarketData.h
@@ -6,3 +6,4 @@ class Stock;
 
 void RetrieveMarketData(const std::string& url_request, std::string& read_buffer);  // Libcurl related
 void PopulateDailyTrades(const std::string& read_buffer, Stock& stock);		// Parse JSON messages to populate daily trade vector for stock
+void PopulateIntradayTrades(const std::string& read_buffer, Stock& stock);	// Parse JSON messages to populate intraday trade vector for stock
diff --git a/MarketDataJson.cpp b/MarketDataJson.cpp
index 3871162..463ea1a 100644
--- a/MarketDataJson.cpp
+++ b/MarketDataJson.cpp
@@ -20,7 +20,7 @@ int main()
 
         // Check for required config keys
         const std::vector<std::string> requiredKeys = {
-            "url_common", "start_date", "end_date", "api_token", "symbol"
+            "url_common", "url_intraday", "start_date", "end_date", "api_token", "symbol"
         };
         for (const auto& key : requiredKeys) {
             if (configMap.find(key) == configMap.end()) {
@@ -29,6 +29,7 @@ int main()
         }
 
         const std::string& url_common = configMap.at("url_common");
+        const std::string& url_intraday = configMap.at("url_intraday");
         const std::string& start_date = configMap.at("start_date");
         const std::string& end_date = configMap.at("end_date");
         const std::string& api_token = configMap.at("api_token");
@@ -36,7 +37,7 @@ int main()
 
         const std::string urlRequest = url_common + symbol + ".US?from=" + start_date +
             "&to=" + end_date + "&api_token=" + api_token + "&period=d&fmt=json";
-        std::cout << "Requesting URL: " << urlRequest << std::endl;
+        std::cerr << "Requesting URL: " << urlRequest << std::endl;
 
         std::string readBuffer;
         RetrieveMarketData(urlRequest, readBuffer);
@@ -44,6 +45,14 @@ int main()
         Stock myStock(symbol);
         PopulateDailyTrades(readBuffer, myStock);
 
+        // No from/to: pull all available intraday data
+        const std::string urlIntraday = url_intraday + symbol + ".US?api_token=" + api_token + "&interval=5m&fmt=json";
+        std::cerr << "Requesting URL: " << urlIntraday << std::endl;
+
+        std::string intradayBuffer;
+        RetrieveMarketData(urlIntraday, intradayBuffer);
+        PopulateIntradayTrades(intradayBuffer, myStock);
+
         std::cout << myStock << std::endl;
     }
     catch (const std::exception& ex) {
diff --git a/Stock.h b/Stock.h
index 0e2eb4c..568db10 100644
--- a/Stock.h
+++ b/Stock.h
@@ -26,11 +26,34 @@ public:
 	}
 };
 
+class IntradayTrade
+{
+private:
+	long timestamp;
+	string datetime;
+	float open;
+	float high;
+	float low;
+	float close;
+	int volume;
+public:
+	IntradayTrade(long timestamp_, string datetime_, float open_, float high_, float low_, float close_, int volume_) :
+		timestamp(timestamp_), datetime(datetime_), open(open_), high(high_), low(low_), close(close_), volume(volume_)
+	{}
+	~IntradayTrade() {}
+	friend ostream& operator << (ostream& out, const IntradayTrade& t)
+	{
+		out << " Datetime: " << t.datetime << " Open: " << t.open << " High: " << t.high << " Low: " << t.low << " Close: " << t.close << " Volume: " << t.volume << endl;
+		return out;
+	}
+};
+
 class Stock
 {
 private:
 	string symbol;
 	vector<DailyTrade> trades;
+	vector<IntradayTrade> intraday_trades;
 
 public:
 	Stock(string symbol_) :symbol(symbol_)
@@ -40,11 +63,17 @@ public:
 	{
 		trades.push_back(aTrade);
 	}
+	void addIntradayTrade(IntradayTrade aTrade)
+	{
+		intraday_trades.push_back(aTrade);
+	}
 	friend ostream& operator << (ostream& out, const Stock& s)
 	{
 		out << "Symbol: " << s.symbol << endl;
 		for (vector<DailyTrade>::const_iterator itr = s.trades.begin(); itr != s.trades.end(); itr++)
 			out << *itr;
+		for (vector<IntradayTrade>::const_iterator itr = s.intraday_trades.begin(); itr != s.intraday_trades.end(); itr++)
+			out << *itr;
 		return out;
 	}
 };

``