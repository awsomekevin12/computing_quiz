#include <iostream>
#include <string>
#include "Database.h"
#include <cstring>

using namespace std;

int main()
{
    string sSymbols[3][3] = {
        {"GOOG", "38259P508", "Alphabet Inc."},
        {"IBM", "459200101", "International Business Machines Corporation."},
        {"C", "312072001", "Citigroup."}
    };

    string sTraders[3][5] = {
        {"1234", "ABC", "Joe", "JA123@gs.com", "212-111-1234"},
        {"1245", "BCD", "Andy", "AB123@jp.com", "212-222-1234"},
        {"2345", "ABC", "Smith", "SA234@citi.com", "212-333-1234"}
    };

    string sOrders[6][6] = {
        {"GSJA000111122015", "717.01", "200", "B", "Limit", "GOOG"},
        { "JPAB000111132015", "", "125", "S", "Market", "GOOG" },
        {"CTSA000111132015", "131.75", "1000", "B", "Limit", "IBM"},
        {"GSJA000211122015", "53.17", "10000", "B", "Limit", "C"},
        {"JPAB000211132015", "131.70", "2000", "S", "Limit", "IBM"},
        {"CTSA000211132015", "", "200", "B", "Market", "C"}
    };

    string sExecutions[6][6] = {
        {"123", "6", "P", "Partial Filled", "GSJA000111122015", "1234"},
        {"124", "8", "P", "Filled", "JPAB000111132015", "1245"},
        {"125", "0", "N", "Pending", "CTSA000111132015", "2345"},
        {"126", "4", "P", "Cancelled", "GSJA000211122015", "1234"},
        {"127", "0", "N", "Pending", "JPAB000211132015", "1245"},
        {"128", "8", "N", "Filled", "CTSA000211132015", "2345"}
    };

    bool bCompleted = false;
    char selection;

    string database_name = "HW2.db";
    cout << "Opening HW2.db ..." << endl;
    sqlite3* db = NULL;
    try {
        OpenDatabase(database_name.c_str(), db);

        while (!bCompleted)
        {
            cout << endl;
            cout << "Menu" << endl;
            cout << "========" << endl;
            cout << "A - Create 4 Tables (Symbols, Traders, Orders and Executions)" << endl;
            cout << "B - Populate Data in 4 Tables" << endl;
            cout << "C - Display Data from 4 Tables" << endl;
            cout << "D - Create a Flat Table from Data from 4 Tables" << endl;
            cout << "X - Exit" << endl << endl;

            cout << "Enter selection: ";
            std::cin >> selection;

            switch (selection)
            {
            case 'A':
            case 'a':
            {
                cout << "Drop Executions table if exists" << endl;
                string sql_DropaTable = "Drop table if exists Executions;";
                DropTable(db, sql_DropaTable.c_str());
                
                cout << "Drop Orders table if exists" << endl;
                sql_DropaTable = "Drop table if exists Orders;";
                DropTable(db, sql_DropaTable.c_str());

                cout << "Drop Symbols table if exists" << endl;
                sql_DropaTable = "Drop table if exists Symbols;";
                DropTable(db, sql_DropaTable.c_str());

                cout << "Drop Traders table if exists" << endl;
                sql_DropaTable = "Drop table if exists Traders;";
                DropTable(db, sql_DropaTable.c_str());
                
                /*
                Create Table if not exists Symbols (
                    Symbol 		text 			Primary Key Not Null,
                    CUSIP 		text 			Not Null,
                    CompanyName	text			Not Null
                );

                Create Table if not exists Traders (
                    TraderID 	text 		Primary Key Not Null,
                    LastName	text 		Not Null,
                    FirstName	text		Not Null,
                    Email		text		Not Null,
                    Phone		text		Not Null
                );
                
                Create Table if not exists Orders (
                    OrderID		text				Primary Key	Not Null,
                    Price		real				,
                    Quantity	integer			    Not Null,
                    Side		char(1)			    Not Null,
                    OrderType	text				Not Null,
                    Symbol		text				Not Null,
                    Foreign Key(Symbol) references Symbols(Symbol)
                );

                Create Table if not exists Executions (
                    ExecutionID	    text	            Not Null,
                    Status			char(1)			    Not Null,
                    Exchange		char(1)			    Not Null,
                    FreeText		text				,
                    OrderID			text				Not Null,
                    TraderID		text                Not Null,
                    PRIMARY KEY(ExecutionID, TraderID),
                    Foreign Key(OrderID) references Orders(OrderID),
                    Foreign Key(TraderID) references Traders(TraderID)
                );
                */
                
                cout << "Creating Symbols table ..." << endl;
                string sql_CreateTable = string("Create table if not exists Symbols ")
                    + "(Symbol text Primary Key Not Null,"
                    + "CUSIP text Not Null,"
                    + "CompanyName text	Not Null"
                    + ");";
                
                ExecuteSQL(db, sql_CreateTable.c_str());

                cout << "Creating Traders table ..." << endl;
                sql_CreateTable = string("Create table if not exists Traders ")
                    + "(TraderID text Primary Key Not Null,"
                    + "LastName text Not Null,"
                    + "FirstName text	Not Null,"
                    + "Email text Not Null,"
                    + "Phone text	Not Null"
                    + ");";


                ExecuteSQL(db, sql_CreateTable.c_str());

                cout << "Creating Orders table ..." << endl;
                sql_CreateTable = string("Create table if not exists Orders ")
                    + "(OrderID text Primary Key Not Null,"
                    + "Price real,"
                    + "Quantity integer	Not Null,"
                    + "Side char(1) Not Null,"
                    + "OrderType text	Not Null,"
                    + "Symbol text Not Null,"
                    + "Foreign Key(Symbol) references Symbols(Symbol)"
                    + ");";
                
                ExecuteSQL(db, sql_CreateTable.c_str());
                
                cout << "Creating Executions table ..." << endl;
                sql_CreateTable =
                    string("Create table if not exists Executions ") +
                    "(ExecutionID text Not Null," +
                    "Status char(1) Not Null," + "Exchange char(1)	Not Null," 
                    + "FreeText text, OrderID text Not Null, TraderID text Not Null, PRIMARY KEY(ExecutionID, TraderID), Foreign Key(OrderID) references Orders(OrderID), Foreign Key(TraderID) references Traders(TraderID)) ";

                    ExecuteSQL(db, sql_CreateTable.c_str());

                break;
            }
            case 'B':
            case 'b':
            {
                // INSERT INTO Symbols(Symbol, CUSIP, CompanyName) VALUES(\"%s\", \"%s\", \"%s\")

                // INSERT INTO Traders(TraderID, LastName, FirstName, Email, Phone) 
                //    VALUES(\"%s\", \"%s\", \"%s\", \"%s\", \"%s\")

                // INSERT INTO Orders(OrderID, Price, Quantity, Side, OrderType, Symbol) 
                //       VALUES(\"%s\", %.2f, %d, \"%s\", \"%s\", \"%s\")

                // INSERT INTO Executions(ExecutionID, Status, Exchange, FreeText, OrderID, TraderID) 
                //        VALUES(\"%s\", \"%s\", \"%s\", \"%s\", \"%s\", \"%s\")

   
                // cout << "Inserting into table ..." << endl;
                // string sql_InsertTable =
                //     string("INSERT INTO Symbols(Symbol, CUSIP, CompanyName) "
                //            "VALUES(\"%s\", \"%s\", \"%s\")");

                // ExecuteSQL(db, sql_InsertTable.c_str());

                // sql_InsertTable = string(
                //     "INSERT INTO Traders(TraderID, LastName, FirstName, Email, "
                //     "Phone) VALUES(\"%s\", \"%s\", \"%s\", \"%s\", \"%s\")");

                // ExecuteSQL(db, sql_InsertTable.c_str());

                // sql_InsertTable =
                //     string("INSERT INTO Orders(OrderID, Price, Quantity, Side, "
                //            "OrderType, Symbol) VALUES(\"%s\", %.2f, %d, "
                //            "\"%s\", \"%s\", \"%s\")");

                // ExecuteSQL(db, sql_InsertTable.c_str());

                // sql_InsertTable = string(
                //     "INSERT INTO Executions(ExecutionID, Status, Exchange, "
                //     "FreeText, OrderID, TraderID) VALUES(\"%s\", \"%s\", "
                //     "\"%s\", \"%s\", \"%s\", \"%s\")");

                // ExecuteSQL(db, sql_InsertTable.c_str());
                char sql_Insert[512];
                for (int i = 0; i < 6; i++) {
                    double Price = sOrders[i][1].empty() ? 0.0 :
                    stod(sOrders[i][1]);
                    int quantity  = stoi(sOrders[i][2]);


                    snprintf(sql_Insert, sizeof(sql_Insert),
                        "INSERT INTO Orders(OrderID, Price, Quantity, Side, 
                        OrderType, Symbol) VALUES(\"%s\", %.2f, %d, 
                        \"%s\", \"%s\", \"%s\")",
                        sOrders[i][0].c_str(),
                        Price,
                        quantity,
                        sOrders[i][3].c_str(),
                        sOrders[i][4].c_str(),
                        sOrders[i][5].c_str(),
                        );

                    ExecuteSQL(db, sql_Insert);
                }

                break;
            }
            case 'C':
            case 'c':
            {
                // SELECT * FROM Symbols;
                // SELECT * FROM Traders;
                // SELECT * FROM Orders;
                // SELECT * FROM Executions;

                string sql_selectTable = string("SELECT * FROM Symbols");

                ShowTable(db, sql_selectTable.c_str());
                sql_selectTable = string("SELECT * FROM Traders");
                
                ShowTable(db, sql_selectTable.c_str());
                sql_selectTable = string("SELECT * FROM Orders");
                
                ShowTable(db, sql_selectTable.c_str());
                sql_selectTable = string("SELECT * FROM Executions");
                
                ShowTable(db, sql_selectTable.c_str());

                break;
            }
            case 'D':
            case 'd':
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
        // Close Database
        cout << "Closing MarketDataDB.db ..." << endl;
        CloseDatabase(db);
    }
    catch (const std::exception& ex) {
        std::cerr << "Exception occurred: " << ex.what() << std::endl;
        return -1;
    }
    catch (...) {
        std::cerr << "Unknown error occurred." << std::endl;
        return -2;
    }

    return 0;
}
