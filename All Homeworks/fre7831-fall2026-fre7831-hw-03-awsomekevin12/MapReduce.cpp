#include <iostream>
#include <thread>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <cctype>
#include <fstream>
using namespace std;
// const string DataCollection="4727.txt";
// const string DataCollection = "web,wed,green,sun,moon,land,part,web,green";
string DataCollection;
vector<string> WordList;
map<string, int> ResultTable;

// const int input_size = DataCollection.length();
const int no_of_threads = 3;
// const int iter_num = input_size/no_of_threads;

class Parser {
public:
    void operator()(char delimiter) const
    {
        istringstream wordStream(DataCollection);
        string word;
        while (wordStream >> word)
        {
            // Skip numbers (integers or decimals): only digits and '.'
            bool isNumber = true;
            for (char c : word) {

                if (!isdigit(static_cast<unsigned char>(c)) && c != '.') {
                    isNumber = false;
                    break;

                }
            }

            if (isNumber) { continue; }

            for (char& c : word) {
                c = tolower(static_cast<unsigned char>(c));
            }
            WordList.push_back(word);
        }
    }
};

class Counter {
public:
    void operator()(map<string, int>* pResultTable, int start, int end) const
    {
        // Wait until WordList is populated
        // while (WordList.size() < input_size) { std::this_thread::yield(); }
        for (int i = start; i < end; ++i) {
            ++(*pResultTable)[WordList[i]];
        }
    }
};

class WordCounter {
private:
    map<string, int> ResultTables[no_of_threads];
public:
    void Map()
    {
        thread parser(Parser(), ' ');
        parser.join();
    }
    void Reduce()
    {
        int n = WordList.size();
        int iter_num = n/no_of_threads;
        // int iternum = input_size/input_thread;
        // Each thread works on its own ResultTables[i], so no mutex is needed
        thread counter1(Counter(), &ResultTables[0], 0, iter_num);
        thread counter2(Counter(), &ResultTables[1], iter_num,2*iter_num);
        thread counter3(Counter(), &ResultTables[2], 2*iter_num,n);

        counter1.join();
        counter2.join();
        counter3.join();

        // Merge phase: single-threaded, so no mutex needed
        for (int i = 0; i < no_of_threads; ++i) {
            for (const auto& kv : ResultTables[i]) {
                // Accessing a key in a std::map with the[] operator (e.g., ResultTable[kv.first]) will:
                // Insert the key with a default - initialized value(for int, this is 0) if it does not already exist.
                // Then, it will add kv.second to that value.
                // So, if kv.first is not present, ResultTable[kv.first] becomes 0, and then 0 += kv.second is performed
                // This line is safe and will not crash, even if the key does not exist.
                ResultTable[kv.first] += kv.second;
            }
        }
    }
};

int main()
{
    ifstream textfile("4727.txt");
    stringstream buffer;
    buffer << textfile.rdbuf();
    DataCollection=buffer.str();
    WordCounter wordcounter;
    wordcounter.Map();
    wordcounter.Reduce();

    for (const auto& kv : ResultTable)
        cout << kv.first << ": " << kv.second << endl;

    return 0;
}
/*
green   2
land    1
moon    1
part    1
sun     1
web     2
wed     1
Press any key to continue . . .
*/