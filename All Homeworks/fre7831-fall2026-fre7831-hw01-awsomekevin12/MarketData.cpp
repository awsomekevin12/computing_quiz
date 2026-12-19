#include <jsoncpp/json/json.h>
#include <curl/curl.h>
#include <stdexcept>
#include <iostream>
#include <ctime>
#include <cstdlib>

#include "Stock.h"
#include "MarketData.h"
#include "Util.h"

// Retrieve market data from the given URL and store the response in read_buffer.
// Throws std::runtime_error on failure.
void RetrieveMarketData(const string& url_request, string& read_buffer)
{
    // Global initialization of CURL before making any requests
    curl_global_init(CURL_GLOBAL_ALL);

    // Create a CURL session handle
    CURL* handle = curl_easy_init();
    if (!handle)
    {
        throw std::runtime_error("curl_easy_init failed");
    }

    // Set CURL options for the request
    curl_easy_setopt(handle, CURLOPT_URL, url_request.c_str());
    // Set a user agent to mimic a browser
    curl_easy_setopt(handle, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:74.0) Gecko/20100101 Firefox/74.0");
    // Disable SSL peer and host verification (not recommended for production)
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYPEER, 0);
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYHOST, 0);
    // Set callback function to write received data into read_buffer
    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, &read_buffer);

    // Perform the HTTP request
    CURLcode status = curl_easy_perform(handle);
    if (status != CURLE_OK) {
        // Clean up CURL handle before throwing
        curl_easy_cleanup(handle);
        throw std::runtime_error(std::string("curl_easy_perform() failed: ") + curl_easy_strerror(status));
    }

    // Clean up CURL handle
    curl_easy_cleanup(handle);
}

// Parse the JSON buffer and populate the Stock object with daily trades.
// Throws std::runtime_error on JSON parsing failure.
void PopulateDailyTrades(const string& read_buffer, Stock& stock)
{
    // Parse JSON data
    Json::Reader reader;
    Json::Value root;
    bool parsingSuccessful = reader.parse(read_buffer.c_str(), read_buffer.c_str() + read_buffer.size(), root);
    if (!parsingSuccessful)
    {
        // Report parsing errors
        throw std::runtime_error("Failed to parse JSON: " + reader.getFormattedErrorMessages());
    }

    // Extract daily trade data from JSON and add to Stock
    string date;
    float open, high, low, close, adjusted_close;
    long int volume;
    for (Json::Value::const_iterator itr = root.begin(); itr != root.end(); itr++)
    {
        date = (*itr)["date"].asString();    
        open = (*itr)["open"].asFloat();
        high = (*itr)["high"].asFloat();
        low = (*itr)["low"].asFloat();
        close = (*itr)["close"].asFloat();
        adjusted_close = (*itr)["adjusted_close"].asFloat();
        volume = (*itr)["volume"].asInt64();
        DailyTrade aTrade(date, open, high, low, close, adjusted_close, volume);
        stock.addDailyTrade(aTrade);
    }
}

// Parse the JSON buffer and populate the Stock object with intraday trades.
// Throws std::runtime_error on JSON parsing failure.
void PopulateIntradayTrades(const string& read_buffer, Stock& stock)
{
    // Parse JSON data
    Json::Reader reader;
    Json::Value root;
    bool parsingSuccessful = reader.parse(read_buffer.c_str(), read_buffer.c_str() + read_buffer.size(), root);
    if (!parsingSuccessful)
    {
        // Report parsing errors
        throw std::runtime_error("Failed to parse JSON: " + reader.getFormattedErrorMessages());
    }

    // Convert timestamps to NY local time
    setenv("TZ", "America/New_York", 1);
    tzset();

    // Extract intraday trade data from JSON and add to Stock
    long timestamp;
    float open, high, low, close;
    int volume;
    for (Json::Value::const_iterator itr = root.begin(); itr != root.end(); itr++)
    {
        timestamp = (*itr)["timestamp"].asInt64();
        time_t t = timestamp;
        struct tm* ny_tm = localtime(&t);
        char datetime[128] = {0};
        strftime(datetime, sizeof(datetime), "%Y-%m-%d %H:%M:%S", ny_tm);
        open = (*itr)["open"].asFloat();
        high = (*itr)["high"].asFloat();
        low = (*itr)["low"].asFloat();
        close = (*itr)["close"].asFloat();
        volume = (*itr)["volume"].asInt();
        IntradayTrade aTrade(timestamp, datetime, open, high, low, close, volume);
        stock.addIntradayTrade(aTrade);
    }
}
