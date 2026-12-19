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
using namespace std; 
int main()
{
    try {
        const string sConfigFile = "config.csv";
        const map<string, string> configMap = ProcessConfigData(sConfigFile);

        // Check for required config keys
        const vector<string> requiredKeys = {
            "url_common", "start_date", "end_date", "api_token", "symbol"
        };
        for (const auto& key : requiredKeys) {
            if (configMap.find(key) == configMap.end()) {
                throw runtime_error("Missing config key: " + key);
            }
        }

        const string& url_common = configMap.at("url_common");
        const string& start_date = configMap.at("start_date");
        const string& end_date = configMap.at("end_date");
        const string& api_token = configMap.at("api_token");
        const string& symbol = configMap.at("symbol");

        const string urlRequest = url_common +"eod/"+ symbol + ".US?from=" + start_date +
            "&to=" + end_date + "&api_token=" + api_token + "&period=d&fmt=json";
        cout << "Requesting URL: " << urlRequest << endl;

        const string urlIntra = url_common + "intraday/"+symbol + ".US?" +
                                "api_token=" + api_token +
                                "&interval=5m&fmt=json";
        cout << "Intra URL:" << urlIntra << endl;
        string readBuffer;
        RetrieveMarketData(urlRequest, readBuffer);

        Stock myStock(symbol);
        PopulateDailyTrades(readBuffer, myStock);


        cout << myStock << endl;

        string readIntra;
        RetrieveMarketData(urlIntra, readIntra);
        IntraStock intraStock(symbol);
        PopulateIntraTrades(readIntra, intraStock);
        cout << intraStock << endl;
    }
    catch (const exception& ex) {
        cerr << "Exception occurred: " << ex.what() << endl;
        return 1;
    }
    catch (...) {
        cerr << "Unknown error occurred." << endl;
        return 2;
    }

    return 0;
}