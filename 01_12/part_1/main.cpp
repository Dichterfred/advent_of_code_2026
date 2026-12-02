//
// Created by westp on 02.12.2026.
//
#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>

using namespace std;

void ltrim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(),
        [](unsigned char c) { return !std::isspace(c); }));
}

void rtrim(std::string& s) {
    s.erase(std::find_if(s.rbegin(), s.rend(),
        [](unsigned char c) { return !std::isspace(c); }).base(), s.end());
}

static void trim(std::string& s) {
    rtrim(s);
    ltrim(s);
}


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

void checkAppearance(map<string, int>& output, string& current) {
    if (output.find(current) != output.end()) {
        output[current] += 1;
        return;
    }
    output[current] = 1;
}


int main(int argc, char *argv[]) {
    vector<string> input = readFileToVector("input");

    std::sort(input.begin(), input.end());

    map<string, int> output;
    for (auto & i : input) {
        checkAppearance(output, i);
    }

    {
        int highest[3] = {1, 1, 1};
        string highest_strings[3] = {"1", "2", "3"};
        for (const auto&[first, second] : output) {
            if (second > highest[0]) {highest[0] = second; highest_strings[0] = first;continue;}
            if (second > highest[1]) {highest[1] = second;highest_strings[1] = first; continue;}
            if (second > highest[2]) {highest[2] = second;highest_strings[2] = first;}
        }
        cout << "Sum of highest three values : "<< stoi(highest_strings[2]) * stoi(highest_strings[1]) * stoi(highest_strings[0])<< endl;
    }
    {
        int lowest[3] = {10, 10, 10};
        string lowest_strings[3] = {"1", "2", "3"};
        for (const auto&[first, second] : output) {
            if (second < lowest[0]) {lowest[0] = second; lowest_strings[0] = first;continue;}
            if (second < lowest[1]) {lowest[1] = second;lowest_strings[1] = first; continue;}
            if (second < lowest[2]) {lowest[2] = second;lowest_strings[2] = first;}
        }
        cout << "Sum of lowest three values : "<< stoi(lowest_strings[2]) * stoi(lowest_strings[1]) * stoi(lowest_strings[0])<< endl;
    }
}
