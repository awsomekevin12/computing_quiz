#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;


class DailyTrade
{
private:
	string date;
	float open;
	float high;
	float low;
	float close;
	float adjusted_close;
	long volume;
public:
	DailyTrade(string date_, float open_, float high_, float low_, float close_, float adjusted_close_, long volume_) :
		date(date_), open(open_), high(high_), low(low_), close(close_), adjusted_close(adjusted_close_), volume(volume_)
	{}
	~DailyTrade() {}
	friend ostream& operator << (ostream& out, const DailyTrade& t)
	{
		out << "Date: " << t.date << " Open: " << t.open << " High: " << t.high << " Low: " << t.low << " Close: " << t.close << " Adjusted_Close: " << t.adjusted_close << " Volume: " << t.volume << endl;
		return out;
	}
};

class IntraTrade
{
private:
	string time_stamp;
	float open;
	float high;
	float low;
	float close;
	
	long volume;
public:
	IntraTrade(string time_stamp_, float open_, float high_, float low_, float close_, long volume_) :
		time_stamp(time_stamp_), open(open_), high(high_), low(low_), close(close_), volume(volume_)
	{}
	~IntraTrade() {}
	friend ostream& operator << (ostream& out, const IntraTrade& t)
	{
		out << "Time Stamp: " << t.time_stamp << " Open: " << t.open << " High: " << t.high << " Low: " << t.low << " Close: " << t.close << " Volume: " << t.volume << endl;
		return out;
	}
};

class IntraStock
{
private:
	string symbol;
	vector<IntraTrade> trades;

public:
	IntraStock(string symbol_) :symbol(symbol_)
	{}
	~IntraStock() {}
	void addIntraTrade(IntraTrade aTrade)
	{
		trades.push_back(aTrade);
	}
	friend ostream& operator << (ostream& out, const IntraStock& s)
	{
		out << "Symbol: " << s.symbol << endl;
		for (vector<IntraTrade>::const_iterator itr = s.trades.begin(); itr != s.trades.end(); itr++)
			out << *itr;
		return out;
	}
};
class Stock
{
private:
	string symbol;
	vector<DailyTrade> trades;

public:
	Stock(string symbol_) :symbol(symbol_)
	{}
	~Stock() {}
	void addDailyTrade(DailyTrade aTrade)
	{
		trades.push_back(aTrade);
	}
	friend ostream& operator << (ostream& out, const Stock& s)
	{
		out << "Symbol: " << s.symbol << endl;
		for (vector<DailyTrade>::const_iterator itr = s.trades.begin(); itr != s.trades.end(); itr++)
			out << *itr;
		return out;
	}
};
