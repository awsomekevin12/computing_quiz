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
            cin >> selection;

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

                cout <<"Create DailyTrades Table\n";
                // sql_CreateDailyTrades="Create table if not exists "

                string sql_CreateTableDaily = string("CREATE TABLE IF NOT EXISTS DailyTrades ")
                    + "(Symbol CHAR(20) NOT NULL,"
                    + "Date CHAR(20) NOT NULL,"
                    + "Open REAL NOT NULL,"
                    + "High REAL NOT NULL,"
                    + "Low REAL NOT NULL,"
                    + "Close REAL NOT NULL,"
                    + "Adjusted_close REAL NOT NULL,"
                    + "Volume INT NOT NULL,"
                    + "PRIMARY KEY(Symbol, Date),"
                    + "Foreign Key(Symbol) references Stocks(Symbol)\n"
                    + "ON DELETE CASCADE\n"
                    + "ON UPDATE CASCADE"
                    + ");";
                ExecuteSQL(db, sql_CreateTableDaily.c_str());
                
                cout<<"Create IntradayTrades table \n";
                string sql_CreateTableIntra = string("CREATE TABLE IF NOT EXISTS IntradayTrades ")
                    + "(Symbol CHAR(20) NOT NULL,"
                    + "Date CHAR(20) NOT NULL,"
                    + "Timestamp CHAR(20) NOT NULL,"
                    + "Open REAL NOT NULL,"
                    + "High REAL NOT NULL,"
                    + "Low REAL NOT NULL,"
                    + "Close REAL NOT NULL,"
                    + "Volume INT NOT NULL,"
                    + "PRIMARY KEY(Symbol, Date, Timestamp),"
                    + "Foreign Key(Symbol, Date) references DailyTrades(Symbol, Date)\n"
                    + "ON DELETE CASCADE\n"
                    + "ON UPDATE CASCADE\n"
                    + ");";
                ExecuteSQL(db, sql_CreateTableIntra.c_str());
                
                
                
                
                
                
                
                
                
                
                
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

                // convert into start date seconds

                // time_t DateToSeconds(int year, int month, int day, int hour, int min, int sec)

                DateStruct sds = DateStringToDateStruct(start_date);
                time_t start_date_seconds = DateToSeconds(stoi(sds.year), stoi(sds.month),stoi(sds.day),0,0,0);
                // DateStruct start_date_seconds = SecondsToDateStruct(sdss);
                
                DateStruct eds = DateStringToDateStruct(end_date);
                time_t end_date_seconds= DateToSeconds(stoi(eds.year),stoi(eds.month),stoi(eds.day));
                // DateStruct end_date_seconds = SecondsToDateStruct(edss);
                
                
                for (auto& symbol: symbols){
                    string urlRequest = daily_url_common + symbol + ".US?from=" + start_date +
                    "&to=" + end_date + "&api_token=" + api_token + "&period=d&fmt=json";
                    cerr << "Requesting URL: " << urlRequest << endl;

                    string intraday_data_url_request = intraday_url_common + symbol + ".US?"
                        + "from=" + to_string(start_date_seconds) + "&to=" + to_string(end_date_seconds)
                        + "&api_token=" + api_token + "&interval=5m&fmt=json";
                    
                    string readBuffer;
                    RetrieveMarketData(urlRequest, readBuffer);

                    string intradayBuffer;
                    RetrieveMarketData(intraday_data_url_request, intradayBuffer);

                    Stock myStock(symbol);
                    PopulateIntradayTrades(intradayBuffer, myStock);
                    
                    PopulateDailyTrades(readBuffer,myStock);
                    stockMap[symbol] = myStock;
                }


                

                // Stock myStock(symbol);
                // PopulateDailyTrades(readBuffer, myStock);
                
            
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
           
                break;
            }
            case 'C':
            case 'c':
            {
              
                
                
                
                for (const auto& pair: stockMap ){
                    const vector<DailyTrade>& daily_trades = pair.second.GetDailyTrades();
                    for (vector<DailyTrade>::const_iterator itr = daily_trades.begin(); itr != daily_trades.end(); itr++)
                    {   
                        char sql_Insert[250]; 
                        memset(sql_Insert, '\0', sizeof(sql_Insert));
                        sprintf(sql_Insert, "INSERT INTO DailyTrades(symbol, date, open, high, low, close, adjusted_close, volume) VALUES(\"%s\", \"%s\", %.4f, %.4f, %.4f, %.4f, %.4f, %d)",
                                            pair.first.c_str(),itr->GetDate().c_str(), itr->GetOpen(), itr->GetHigh(), itr->GetLow(),
                                            itr->GetClose(), itr->GetAdjustedClose(), itr->GetVolume());

                        ExecuteSQL(db, sql_Insert);}
                
                    
                    const vector<IntradayTrade>& intraday_trades = pair.second.GetIntradayTrades();
                    for (vector<IntradayTrade>::const_iterator itr = intraday_trades.begin(); itr != intraday_trades.end(); itr++)
                    {   
                        char sql_Insert[250]; 
                        memset(sql_Insert, '\0', sizeof(sql_Insert));
                        sprintf(sql_Insert, "INSERT INTO IntradayTrades(symbol, date, timestamp, open, high, low, close, volume) VALUES(\"%s\", \"%s\",\"%s\",%.4f, %.4f, %.4f, %.4f, %d)",
                                            pair.first.c_str(),itr->GetDate().c_str(), itr->GetTimestamp().c_str(), itr->GetOpen(), itr->GetHigh(), itr->GetLow(),
                                            itr->GetClose(), itr->GetVolume());

                        ExecuteSQL(db, sql_Insert);}
                
                    }
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                break;
            }
            case 'D':
            case 'd':
            {
                           
                
                
                
                string sql_Select = string("SELECT * from DailyTrades;");
                ShowTable(db, sql_Select.c_str());

                
                
                
                
                
                
                break;
            }
            case 'E':
            case 'e':
            {
                
                string sql_Select = string("SELECT * from IntradayTrades;");
                ShowTable(db, sql_Select.c_str());

                
                
                
                
                
                
                
                
                
                
                
                break;
            }
            case 'X':
            case 'x':
                bCompleted = true;
                break;

            default:
                cout << "\n Invalid selection";
                break;
            }
        }

        cout << "Closing MarketDataDB.db ..." << endl;
        CloseDatabase(db);

    }
    catch (const exception& ex)
    {
        cerr << "Exception occurred: " << ex.what() << endl;
        return 1;
    }
    catch (...)
    {
        cerr << "Unknown error occurred." << endl;
        return 2;
    }

    return 0;
}

