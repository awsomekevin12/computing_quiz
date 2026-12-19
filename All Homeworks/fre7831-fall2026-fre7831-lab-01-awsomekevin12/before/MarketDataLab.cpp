#include "Stock.h"
#include "MarketData.h"
#include "Database.h"
#include "Util.h"
#include <map>
#include <stdio.h>
#include <string.h>
#include <stdexcept>

using namespace std;

int main(void)
{
    try
    {
        string database_name = "MarketData.db";
        cout << "Opening MarketData.db ..." << endl;
        sqlite3* db = NULL;
        OpenDatabase(database_name.c_str(), db);

        bool bCompleted = false;
        char selection;

        map<string, Stock> stockMap;

        while (!bCompleted)
        {
            cout << endl;
            cout << "Menu" << endl;
            cout << "========" << endl;
            cout << "A - Create DailyTrades and Intraday Trades Tables" << endl;
            cout << "B - Retrieve Daily Trade and Intraday Trade Data" << endl;
            cout << "C - Populate DailyTrades and IntradayTrades Table" << endl;
            cout << "D - Retrieve Data from DailyTrades Table" << endl;
            cout << "E - Retrieve Data from IntradayTrades Table" << endl;

            cout << "X - Exit" << endl << endl;

            cout << "Enter selection: ";
            std::cin >> selection;

            switch (selection)
            {
            case 'A':
            case 'a':
            {
                // Drop the table if exists
                cout << "Drop DailyTrades table if exists" << endl;
                string sql_DropaTable = "DROP TABLE IF EXISTS DailyTrades";
                DropTable(db, sql_DropaTable.c_str());

                cout << "Drop IntradayTrades table if exists" << endl;
                sql_DropaTable = "DROP TABLE IF EXISTS IntradayTrades";
                DropTable(db, sql_DropaTable.c_str());

                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                break;
            }
            case 'B':
            case 'b':
            {
                string sConfigFile = "config.csv";
                map<string, string> config_map = ProcessConfigData(sConfigFile);

                string daily_url_common = config_map["daily_url_common"];
                string intraday_url_common = config_map["intraday_url_common"];
                string start_date = config_map["start_date"];
                string end_date = config_map["end_date"];
                string api_token = config_map["api_token"];
                vector<string> symbols = split(config_map["symbol"], ',');
            
               
                
            
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
           
                break;
            }
            case 'C':
            case 'c':
            {
              
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                break;
            }
            case 'D':
            case 'd':
            {
                           
                
                
                
                
                
                
                
                
                
                
                break;
            }
            case 'E':
            case 'e':
            {
                
                
                
                
                
                
                
                
                
                
                
                
                
                break;
            }
            case 'X':
            case 'x':
                bCompleted = true;
                break;

            default:
                std::cout << "\n Invalid selection";
                break;
            }
        }

        cout << "Closing MarketDataDB.db ..." << endl;
        CloseDatabase(db);

    }
    catch (const std::exception& ex)
    {
        std::cerr << "Exception occurred: " << ex.what() << std::endl;
        return 1;
    }
    catch (...)
    {
        std::cerr << "Unknown error occurred." << std::endl;
        return 2;
    }

    return 0;
}

