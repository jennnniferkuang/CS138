/*
* CS138, W23, Assignment 1, Problem 5
* Main Function
*
* main function is a special function,
* which serves as the entry point for the program.
* 
* Try to keep it as simple as possible
* and implement the logic of your program
* in a1q5.cpp, so that you can write unit tests
* for them and make sure of their expected behavior.
*/

// no argc+argv because we aren't using them in A1

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct line{
    size_t charCount;
    size_t wordCount;
    vector<string> words;
};

// reverses order of given string vector
// SHOULD NOT REVERSE TOKENS
/*
 * solution: 
 * create a vector of vectors of strings, each vector is a line
 * reverse this vector
 * print from there
 */
vector<string> reverseOrder(vector<string> v){

    vector<string> newV;

    for (int i = v.size() - 1; i >= 0; i--){
        // cout << v[i] << " ";
        newV.push_back(v[i]);
    }

    return newV;
} // end reverseOrder

vector<string> findFnord(vector<string> v){
    
    vector<string> newV;

    for (auto t : v){
        if (t.find("fnord") != string::npos){
                newV.push_back(t);
        }
    }

    return newV;
} // end findFnord

// returns a line structure, including character and word count, and a vector of the words
line createLine(int N, size_t start, vector<string> tokens){
    line l;
    l.charCount = 0;
    l.wordCount = 0;

    while (start + l.wordCount < tokens.size() && l.charCount < N){

        string currWord = tokens[start + l.wordCount];

        if (l.charCount == 0){
            l.words.push_back(currWord);
            l.wordCount++;
            l.charCount += currWord.length();
        }

        else if ((l.charCount + currWord.length() + 1) <= N){
            l.words.push_back(currWord);
            l.wordCount++;
            l.charCount += currWord.length() + 1;
        }

        else{
            break;
        }
    }

    return l;
} // end getLineVector

// returns a line in ragged right alignment
string stringRR(int N, line l){
    string rr = "";

    if (l.words[0].length() > N){
        rr += l.words[0].substr(0, N);
    }

    else{
        rr += l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            rr += " " + l.words[i];
        }

        size_t spaces = N - l.charCount;
        rr += string(spaces, ' ');
    }

    return rr;
} // end printRR

// returns a line in right and left justify alignment
string stringJ(int N, line l){

    l.charCount -= (l.wordCount - 1);
    
    string j = "";

    if (l.wordCount == 1){

        if (l.words[0].length() > N){
            j += l.words[0].substr(0, N);
        }

        else{
            j += l.words[0] + string(N - l.charCount, ' ');
        }
    }

    else{
        size_t spaces, remainder;
        spaces = (N - l.charCount) / (l.wordCount - 1);
        remainder = (N - l.charCount) % (l.wordCount - 1);

        j += l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            if (remainder > 0){
                j += string(spaces + 1, ' ') + l.words[i];
                remainder--;
            }
            else{
                j += string(spaces, ' ') + l.words[i];
            }
        }
    }

    return j;
} // end printJ

// returns a line in ragged left alignment
string stringRL(int N, line l){
    string rl = "";

    if (l.words[0].length() > N){
        rl += l.words[0].substr(0, N);
    }

    else{
        size_t spaces = N - l.charCount;
        rl += string(spaces, ' ') + l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            rl += " " + l.words[i];
        }
    }

    return rl;
} // end printRL

// returns a line in centered alignment
string stringC(int N, line l){
    string c = "";

    if (l.words[0].length() > N){
        c += l.words[0].substr(0, N);
    }

    else{
        size_t startSpaces, endSpaces;
        startSpaces = endSpaces = (N - l.charCount) / 2;

        // Add an extra space to the start if there's an odd number of excess spaces
        if ((N - l.charCount) % 2 == 1) {
            startSpaces++;
        }

        c += string(startSpaces, ' ') + l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            c += " " + l.words[i];
        }

        c += string(endSpaces, ' ');
    }

    return c;
} // end printC

int main() {
    // TODO: Solve the problem!
    int N;
    cin >> N;

    if (N <= 0){
        cerr << "Error, line length must be positive." << endl;
        return 1;
    }

    string c1, c2;
    cin >> c1;
    cin >> c2;

    if (c2 != "f" && c2 != "r" && c2 != "g"){
        cerr << "Error, command is illegal." << endl;
        return 1;
    }

    string temp;
    vector<string> tokens;

    while(cin >> temp){
        // debug
        // if (temp == "eof")
            // break;
        tokens.push_back(temp);
    }

    vector<string> lines;

    size_t i = 0;
    while(i < tokens.size()){
        line l = createLine(N, i, tokens);

        if (c1 == "rr"){
            lines.push_back(stringRR(N, l));
        }
        else if (c1 == "j"){
            lines.push_back(stringJ(N, l));
        }
        else if (c1 == "rl"){
            lines.push_back(stringRL(N, l));
        }
        else if (c1 == "c"){
            lines.push_back(stringC(N, l));
        }
        else{
            cerr << "Error, command is illegal." << endl;
            return 1;
        }

        i += l.wordCount;
    }

    // reverse order of lines
    if (c2 == "r"){
        lines = reverseOrder(lines);
    }

    // remove lines that don't contain fnord
    else if (c2 == "g"){
        lines = findFnord(lines);
    }

    // print the lines
    for (auto t : lines){
        cout << t << endl;
    }

    return 0;
}
