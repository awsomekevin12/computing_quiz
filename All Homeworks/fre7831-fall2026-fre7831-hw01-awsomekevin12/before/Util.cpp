#include <algorithm> // for std::find_if, std::isspace
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "Util.h"

// Helper to trim whitespace
static inline std::string trim(const std::string& s) {
    auto start = std::find_if_not(s.begin(), s.end(), ::isspace);
    auto end = std::find_if_not(s.rbegin(), s.rend(), ::isspace).base();
    return (start < end) ? std::string(start, end) : "";
}

// Reads configuration data from a CSV file and returns a map of key-value pairs.
// Throws std::runtime_error if the file cannot be opened or a line is malformed.
map<string, string> ProcessConfigData(string config_file)
{
    map<string, string> config_map;
    ifstream fin(config_file, ios::in);
    if (!fin.is_open()) {
        // File open error
        throw std::runtime_error("Failed to open config file: " + config_file);
    }
    string line, name, value;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue; // skip empty or comment lines
        stringstream sin(line);
        // Parse each line as "name,value"
        if (!getline(sin, name, ',') || !getline(sin, value)) {
            // Malformed line error
            throw std::runtime_error("Malformed config line: " + line);
        }
        config_map.insert(pair<string, string>(trim(name), trim(value)));
    }
    return config_map;
}

// CURL write callback to append received data to a string buffer.
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    if (!userp) return 0; // Prevent dereferencing null pointer
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}
