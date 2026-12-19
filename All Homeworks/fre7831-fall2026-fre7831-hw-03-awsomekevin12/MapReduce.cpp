#include <iostream>
#include <thread>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <fstream>
#include <cctype>

using namespace std;

// const string DataCollection = "web,wed,green,sun,moon,land,part,web,green";
vector<string> WordList;
map<string, int> ResultTable;

// const int input_size = 9;
const int no_of_threads = 3;
// bool isNumber(const string& s){
//     for (char c: s){
//         if (!isdigit(static_cast<))
//     }
// }
class Parser {
public:

    void operator()() const
    {


        // istringstream wordStream(DataCollection);
        string word;
        ifstream fin("4727.txt");
        while (fin>> word){
            for (char &c : word){
                c = tolower(static_cast<unsigned char>(c));

            }
            if (isdigit(static_cast<unsigned char>(word[0]))){
                continue;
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
        thread parser{Parser()};
        parser.join();
    }
    void Reduce()
    {
        int wordCount = WordList.size();
        // Each thread works on its own ResultTables[i], so no mutex is needed
        thread counter1(Counter(), &ResultTables[0], 0, wordCount/no_of_threads);
        thread counter2(Counter(), &ResultTables[1], wordCount/no_of_threads, 2*(wordCount/no_of_threads));
        thread counter3(Counter(), &ResultTables[2], 2*(wordCount/no_of_threads), wordCount);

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
    WordCounter wordcounter;
    wordcounter.Map();
    wordcounter.Reduce();

    for (const auto& kv : ResultTable)
        cout << kv.first << "\t" << kv.second << endl;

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