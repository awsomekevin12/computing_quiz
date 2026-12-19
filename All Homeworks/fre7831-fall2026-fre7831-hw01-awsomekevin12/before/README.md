# Homework_Assignment_1
Modify our class example, FRE7831_MarketData_JSON, to pull and parse all the available intraday trading data. Then populate the data into an object of the class IntradayTrade.
Convert the timestamp to NY local time:

	time_t t = timestamp;
    setenv("TZ", "America/New_York", 1);
    tzset();
    struct tm* ny_tm = localtime(&t);
    char datetime[128] = {0};
    strftime(datetime, sizeof(datetime), "%Y-%m-%d %H:%M:%S", ny_tm);

Redirect the output of your program to Results.txt.

Submit your project source cpp and header files and Results.txt.

