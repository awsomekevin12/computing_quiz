#pragma once

#include <string>

class Stock;
class IntraStock;
void RetrieveMarketData(const std::string& url_request, std::string& read_buffer);  // Libcurl related
void PopulateDailyTrades(const std::string& read_buffer, Stock& stock);		// Parse JSON messages to populate daily trade vector for stock
void PopulateIntraTrades(const std::string& read_buffer, IntraStock& stock);
