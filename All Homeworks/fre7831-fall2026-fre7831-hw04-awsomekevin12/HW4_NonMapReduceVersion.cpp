
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string.h>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <thread>
#include <utility>
#include <time.h>

using namespace std;
// output:
// num of days for qty calculation = 14
// 09:30:00       10696640 130.16
// 09:45:00        8907871 130.48
// 10:00:00       10631856 130.35
// 10:15:00        7968852 130.50
// 10:30:00        7116972 130.93
// 10:45:00        6311327 131.12
// 11:00:00        6817398 131.35
// 11:15:00        5733615 131.20
// 11:30:00        6172092 131.14
// 11:45:00        7280017 131.08
// 12:00:00        5795266 131.05
// 12:15:00        3544394 131.23
// 12:30:00        3961362 131.53
// 12:45:00        3392003 131.43
// 13:00:00        3617895 131.34
// 13:15:00        4137806 131.29
// 13:30:00        4369025 131.42
// 13:45:00        4208543 131.49
// 14:00:00        4040228 131.49
// 14:15:00        3944704 131.39
// 14:30:00        4466707 131.36
// 14:45:00        4763369 131.45
// 15:00:00        6645228 131.66
// 15:15:00        6033030 131.73
// 15:30:00        7969087 131.86
// 15:45:00       13533707 131.83
// 16:00:00       10564643 131.98

// Time taken to fetch all the data: 4 seconds

const int NUM_THREADS = 26;

const string FILE_NAME = "SPY_May_2012.csv";
const string SYMBOL = "SPY";
const char DELIMITER = ',';

const int BUF_SIZE = 2048;
const int DATE_SIZE = 12;
const int TIME_SIZE = 13;
const int LEN_TIME_POINTS = 15;

typedef pair<string, string> TimePointPair;

// Time offset is -4
const string TIME_MKT_START = "13:30:00";
const string TIME_MKT_END = "20:15:00";

const string TRADING_DATE = "21-MAY-2012";

TimePointPair sTimePoints[] = {
	TimePointPair(string("09:30:00"), string("13:30:00")),
	TimePointPair(string("09:45:00"), string("13:45:00")),
	TimePointPair(string("10:00:00"), string("14:00:00")),
	TimePointPair(string("10:15:00"), string("14:15:00")),
	TimePointPair(string("10:30:00"), string("14:30:00")),
	TimePointPair(string("10:45:00"), string("14:45:00")),
	TimePointPair(string("11:00:00"), string("15:00:00")),
	TimePointPair(string("11:15:00"), string("15:15:00")),
	TimePointPair(string("11:30:00"), string("15:30:00")),
	TimePointPair(string("11:45:00"), string("15:45:00")),
	TimePointPair(string("12:00:00"), string("16:00:00")),
	TimePointPair(string("12:15:00"), string("16:15:00")),
	TimePointPair(string("12:30:00"), string("16:30:00")),
	TimePointPair(string("12:45:00"), string("16:45:00")),
	TimePointPair(string("13:00:00"), string("17:00:00")),
	TimePointPair(string("13:15:00"), string("17:15:00")),
	TimePointPair(string("13:30:00"), string("17:30:00")),
	TimePointPair(string("13:45:00"), string("17:45:00")),
	TimePointPair(string("14:00:00"), string("18:00:00")),
	TimePointPair(string("14:15:00"), string("18:15:00")),
	TimePointPair(string("14:30:00"), string("18:30:00")),
	TimePointPair(string("14:45:00"), string("18:45:00")),
	TimePointPair(string("15:00:00"), string("19:00:00")),
	TimePointPair(string("15:15:00"), string("19:15:00")),
	TimePointPair(string("15:30:00"), string("19:30:00")),
	TimePointPair(string("15:45:00"), string("19:45:00")),
	TimePointPair(string("16:00:00"), string("20:00:00")),
	TimePointPair(string("16:00:00"), string("20:15:00"))
};

int iExtractTimeIntervalQtyPrice(long long start, long long end, map< string, pair<long, double> > & QtyPriceMap, set<string> & days);
string sConvertToKey(char *pTime);

int main(int argc, char* argv[])
{
	auto start = time(NULL);
	pair<long, double> Zero(0, 0.0);
	std::map< string, pair<long, double> > TimeIntervalQtyPrice;

	for (unsigned int i = 0; i < sizeof(sTimePoints)/sizeof(sTimePoints[1])-1; i++)
	{
		TimeIntervalQtyPrice[sTimePoints[i].first] = Zero;
	}

	std::map< string, pair<long, double> >::iterator mapIt = TimeIntervalQtyPrice.begin();

	FILE * inputFile = fopen(FILE_NAME.c_str(), "r");

	if ( inputFile == NULL )
	{
		cout << "Open file failed" << endl;
		return -1;
	}

	fseek(inputFile, 0, SEEK_END);
	long long fileSize = ftell(inputFile);
	fclose(inputFile);

	map< string, pair<long, double> > MapResults[NUM_THREADS];
	set<string> MapDays[NUM_THREADS];
	int MapRC[NUM_THREADS];
	vector<thread> mappers;
	long long chunk = fileSize / NUM_THREADS;
	for (int i = 0; i < NUM_THREADS; i++)
	{
		long long chunkStart = i * chunk;
		long long chunkEnd = (i == NUM_THREADS - 1) ? fileSize : (i + 1) * chunk;
		mappers.emplace_back([&, i, chunkStart, chunkEnd]() {
			MapRC[i] = iExtractTimeIntervalQtyPrice(chunkStart, chunkEnd, MapResults[i], MapDays[i]);
		});
	}
	for (unsigned int i = 0; i < mappers.size(); i++)
		mappers[i].join();

	set<string> days;
	for (int i = 0; i < NUM_THREADS; i++)
	{
		if (MapRC[i] != 0)
		{
			cerr << "Fail in extract data from the input file" << endl;
			return -1;
		}
		days.insert(MapDays[i].begin(), MapDays[i].end());
	}

	int numDays = days.size();
	if (numDays == 0)
	{
		cerr << "No trading days found" << endl;
		return -1;
	}
	cout << "num of days for qty calculation = " << numDays << endl;

	vector<thread> reducers;
	for (; mapIt != TimeIntervalQtyPrice.end(); mapIt++)
	{
		string key = mapIt->first;
		pair<long, double> & result = mapIt->second;
		reducers.emplace_back([&MapResults, key, &result, numDays]() {
			for (int i = 0; i < NUM_THREADS; i++)
			{
				auto it = MapResults[i].find(key);
				if (it == MapResults[i].end())
					continue;
				result.first += it->second.first;
				if ( (int)result.second == 0 )
					result.second = it->second.second;
			}
			result.first = (long)(result.first/numDays);
		});
	}
	for (unsigned int i = 0; i < reducers.size(); i++)
		reducers[i].join();

	ofstream fout;
	fout.open ("outputs.csv");
	fout << "Time,Quantity,Price" << endl;

	for (unsigned int i = 0; i < sizeof(sTimePoints)/sizeof(sTimePoints[1])-1; i++)
	{
		cout << sTimePoints[i].first 
			 << setiosflags(ios::fixed) << setprecision(2)
			 << setw(15) << TimeIntervalQtyPrice[sTimePoints[i].first].first << "	"
			 << TimeIntervalQtyPrice[sTimePoints[i].first].second << endl;
		fout << sTimePoints[i].first
			 << setiosflags(ios::fixed) << setprecision(2)
			 << "," << TimeIntervalQtyPrice[sTimePoints[i].first].first << ","
			 << TimeIntervalQtyPrice[sTimePoints[i].first].second << endl;
	}
	cout << endl;
	fout.close();

	auto end = time(NULL);
	cout << "Time taken to fetch all the data: " << (end - start) << " seconds" << endl;

	return 0;
}

int iExtractTimeIntervalQtyPrice(long long start, long long end, map< string, pair<long, double> >& QtyPriceMap, set<string> &days)
{
	FILE * f = fopen(FILE_NAME.c_str(), "r");
	if ( f == NULL )
		return -1;

	char buffer[BUF_SIZE];
	char date1[DATE_SIZE+1];
	char time[TIME_SIZE+1];
	double price = 0;
	int qty = 0;

	char *p = NULL, *p1 = NULL, *p2 = NULL, *p3 = NULL;
	memset(date1, '\0', DATE_SIZE+1);
	memset(time, '\0', TIME_SIZE+1);

	if ( start > 0 )
	{
		fseek(f, start - 1, SEEK_SET);
		fgets(buffer, BUF_SIZE, f);
	}
	long long pos = ftell(f);

	while ( pos < end && fgets(buffer, BUF_SIZE, f) )
	{
		pos += strlen(buffer);
		p = strstr(buffer, "Trade");
		if ( p != NULL )
		{
			p1 = strstr(buffer, SYMBOL.c_str());
			if ( p1 == 0 )
			{
				cout << "Invalid line in the file "<< buffer << endl;
				continue;
			}
			p2 = strchr(p1, DELIMITER);
			p2++;
			p1 = p2;
			p2 = strchr(p1, DELIMITER);
			*p2 = '\0';
			strncpy(date1, p1, DATE_SIZE);
			date1[DATE_SIZE] = '\0';
			p2++;
			p1 = p2;
			p2 = strchr(p1, DELIMITER);
			*p2 = '\0';
			strncpy(time, p1, TIME_SIZE);
			time[TIME_SIZE] = '\0';
			p2++;
			p1 = p2;
			p2 = strchr(p1, DELIMITER);
			p2++;
			p1 = p2;
			p2 = strchr(p1, DELIMITER);
			p2++;
			p1 = p2;
			p2 = strchr(p1, DELIMITER);
			*p2 = '\0';
			price = (double)atof(p1);
			p2++;
			p1 = p2;
			p2 = strchr(p1, DELIMITER);
			*p2 = '\0';
			qty = atoi(p1);

			p3 = strchr(time, '.');
			*p3 = '\0';

			if ( string(time).compare(TIME_MKT_START) < 0 || string(time).compare(TIME_MKT_END) >= 0 )
				continue;

			if (string(date1).compare(TRADING_DATE) < 0)
			{
				QtyPriceMap[sConvertToKey(time)].first += qty;
				days.insert(date1);
			}
			else if (string(date1).compare(TRADING_DATE) == 0)
			{
				if ( (int)QtyPriceMap[sConvertToKey(time)].second == 0 )
					QtyPriceMap[sConvertToKey(time)].second = price;
			}
		}
	}

	fclose(f);
	return 0;
}

string sConvertToKey(char *pTime)
{
	string sTime = string(pTime);
	for (unsigned int i = 0; i< sizeof(sTimePoints); i++)
	{
		if ( sTime.compare(sTimePoints[i].second) == 0 )
			return sTimePoints[i].first;
		else if ( sTime.compare(sTimePoints[i].second) < 0 )
			return sTimePoints[--i].first;
	}
	cout << "Wrong sTime = " << sTime << endl;
	return sTime;
}
