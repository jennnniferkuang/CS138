#include <string>
#include <vector>
#include <cctype>
#include <fstream>
#include <iostream>
#include <algorithm>
#include "HashTable.h"
#include "a6p1.h"
#include "a6p2.h"
#include "a6p3.h"

using namespace std;

const string errCantOpenFile = "Error: Couldn't open the given file";

// Ancillary function for powerset.  It adds a character onto the beginning
// of each string in a vector.
vector<string> addChar(const vector<string>& v, char c) {
    vector<string> ans;
    for (int i=0; i<(int)v.size() ; i++) {
		    ans.push_back(c + v.at(i));
    }
    return ans;
}

// Note that I wrote this in Scheme first!  Programming "shell game"
// recursion puzzles is easier with weak typing.
// This takes a string and returns the power(multi)set of its characters
// as a vector.  For example, powerset of "aab" would be the vector with
// elements (in no particular order): "aab" "ab" "aa" "a" "ab" "a" "b".
// Assume we don't care about eliminating duplicates for now.
vector<string> powerset(string s) {
    vector<string> ans;
    if (s.size() == 0) {
		    ans.push_back("");
    } else {
        char c = s.at(0);
        string rest = s.substr(1);
        vector<string> psetRest = powerset (rest);
        ans = addChar (psetRest, c);
        ans.insert(ans.end(), psetRest.begin(), psetRest.end());
    }
    return ans;
}

// TODO - Implement the two overloads of scrabbleValue()
int scrabbleValue(char c) {
    c = tolower(c);
    if (c == 'e' || c == 'a' || c == 'i' || c == 'o' || c == 'n' ||
        c == 'r' || c == 't' || c == 'l' || c == 's' || c == 'u') {
        return 1;
    } else if (c == 'd' || c == 'g') {
        return 2;
    } else if (c == 'b' || c == 'c' || c == 'm' || c == 'p') {
        return 3;
    } else if (c == 'f' || c == 'h' || c == 'v' || c == 'w' || c == 'y') {
        return 4;
    } else if (c == 'k') {
        return 5;
    } else if (c == 'j' || c == 'x') {
        return 8;
    } else if (c == 'q' || c == 'z') {
        return 10;
    }
    else{
        // Invalid character
        cerr << "Error: Received non-alphabetical character '" << c  << "'"<< endl;
        assert(false);
    }
}

int scrabbleValue(string s) {
    int stringVal = 0;
    // Add each character's Scrabble value
    for (char c : s) {
        stringVal += scrabbleValue(c);
    }
    return stringVal;
}

string toLower(string s) {
    // Convert string to lowercase
    for (char& c : s) {
        c = tolower(c);
    }
    return s;
}

// TODO - Put it all together and implement bestScrabbleWord
string bestScrabbleWord(string letters) {
    // Check for empty string
    if (letters.empty()) {
        return "";
    }

    // **Change to smart hash table when p2 is done**
    // Set up hash table for twl-words
    // SimpleHashTable words;
    // ifstream file{"shorter-twl-words.txt"};
    SmartHashTable words;
    ifstream file{"twl-words.txt"};
    words.insert(file);
    // cout << words.toString() << endl;

    // Generate all possible combinations of letters
    vector<string> combinations = powerset(letters);

    int bestScrabbleVal = 0;
    string bestWord = "";
    // Check all combinations
    for (string& s : combinations){
        for (char c : s) {
            // Check for non-letter characters
            if (!isalpha(c)) {
                cerr << "Error: Received non-alphabetical character '" << c  << "'" << endl;
                assert(false);
            }
        }
        sort(s.begin(), s.end());
        do{
            // Check all permutations
            if (words.lookup(toLower(s))) {
                int scrabbleVal = scrabbleValue(s);
                if (scrabbleVal > bestScrabbleVal) {
                    bestScrabbleVal = scrabbleVal;
                    bestWord = s;
                }
        }
        } while (next_permutation(s.begin(), s.end()));
    }
    return bestWord;
}
