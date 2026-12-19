#pragma once

#include <string>

class Stock;

void RetrieveMarketData(const std::string& url_request, std::string& read_buffer);  // Libcurl related
void PopulateDailyTrades(const std::string& read_buffer, Stock& stock);		// Parse JSON messages to populate daily trade vector for stock
void PopulateIntradayTrades(const std::string& read_buffer, Stock& stock);	// Parse JSON messages to populate intraday trade vector for stock
