#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <exception>

#include <jsoncpp/json/json.h>
#include <curl/curl.h>
#include <sqlite3.h>

#include "Stock.h"
#include "Util.h"
#include "MarketData.h"

int main()
{
    try {
        const std::string sConfigFile = "config.csv";
        const std::map<std::string, std::string> configMap = ProcessConfigData(sConfigFile);

        // Check for required config keys
        const std::vector<std::string> requiredKeys = {
            "url_common", "url_intraday", "start_date", "end_date", "api_token", "symbol"
        };
        for (const auto& key : requiredKeys) {
            if (configMap.find(key) == configMap.end()) {
                throw std::runtime_error("Missing config key: " + key);
            }
        }

        const std::string& url_common = configMap.at("url_common");
        const std::string& url_intraday = configMap.at("url_intraday");
        const std::string& start_date = configMap.at("start_date");
        const std::string& end_date = configMap.at("end_date");
        const std::string& api_token = configMap.at("api_token");
        const std::string& symbol = configMap.at("symbol");

        const std::string urlRequest = url_common + symbol + ".US?from=" + start_date +
            "&to=" + end_date + "&api_token=" + api_token + "&period=d&fmt=json";
        std::cerr << "Requesting URL: " << urlRequest << std::endl;

        std::string readBuffer;
        RetrieveMarketData(urlRequest, readBuffer);

        Stock myStock(symbol);
        PopulateDailyTrades(readBuffer, myStock);

        // No from/to: pull all available intraday data
        const std::string urlIntraday = url_intraday + symbol + ".US?api_token=" + api_token + "&interval=5m&fmt=json";
        std::cerr << "Requesting URL: " << urlIntraday << std::endl;

        std::string intradayBuffer;
        RetrieveMarketData(urlIntraday, intradayBuffer);
        PopulateIntradayTrades(intradayBuffer, myStock);

        std::cout << myStock << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "Exception occurred: " << ex.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "Unknown error occurred." << std::endl;
        return 2;
    }

    return 0;
}