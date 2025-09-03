#include <bits/stdc++.h>
#include "json.hpp" 
using namespace std;
using json = nlohmann::json;

long long convertToDecimal(string value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c))
            digit = c - '0';
        else
            digit = tolower(c) - 'a' + 10;
        result = result * base + digit;
    }
    return result;
}

int main() {
    ifstream file("input2.json");  
    if (!file.is_open()) {
        cerr << "Error opening JSON file!" << endl;
        return 1;
    }

    json j;
    file >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<long long> roots;
    for (int i = 1; i <= n && (int)roots.size() < k; i++) {
        string baseStr = j[to_string(i)]["base"];
        string value = j[to_string(i)]["value"];
        int base = stoi(baseStr);
        roots.push_back(convertToDecimal(value, base));
    }
    long long product = 1;
    for (long long r : roots) product *= r;

    if (k % 2 == 1) product = -product;

    cout << product << endl;

    return 0;
}
