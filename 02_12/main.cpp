#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>

using namespace std;


vector<string> readFileToVector(string fileName) {
    ifstream file(fileName);
    vector<string> vec;
    string line;
    while (getline(file, line)) {
        vec.push_back(line);
    }
    file.close();
    return vec;
}


int main() {

    auto lines = readFileToVector("input.txt");

    /*
    This matrix represents the travel distance between the input and the next output [0][0] == r to r, [0][1] == r to o
    	    r	o	Y	g	B	V
        r	6	1	2	3	4	5
        O	5	6	1	2	3	4
        Y	4	5	6	1	2	3
        G	3	4	5	6	1	2
        B	2	3	4	5	6	1
        V	1	2	3	4	5	6

    */
    map<char, map<char, int>> travel_map = {
        {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
        {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
        {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
        {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
        {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
        {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}}
    };

    char current = 'r';
    int total_distance = 0;

    
    for (auto chr : lines[0]) {
        total_distance += travel_map[current][chr];
        current = chr;
    }

    cout << total_distance;

    return 0;
}