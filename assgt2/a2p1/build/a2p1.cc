#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

struct line{
    size_t charCount;
    size_t wordCount;
    vector<string> words;
};

// reverse order of lines
vector<line> reverseOrder(vector<line> v){

    vector<line> newV;

    for (int i = v.size() - 1; i >= 0; i--){
        newV.push_back(v[i]);
    }

    return newV;
} // end reverseOrder

// return only lines containing specified string
vector<line> containsStr(vector<line> v, string s){
    
    vector<line> newV;

    for (auto l : v){
        for (auto t : l.words){
            if (t.find(s) != string::npos){
                    newV.push_back(l);
                    continue;
            }
        }
    }

    return newV;
} // end containsStr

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
} // end createLine

// prints a line in ragged right alignment
void printRR(int N, line l){

    if (l.words[0].length() > N){
        cout << l.words[0].substr(0, N);
    }

    else{
        cout << l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            cout << " " << l.words[i];
        }

        size_t spaces = N - l.charCount;
        cout << string(spaces, ' ');
    }
    cout << endl;
} // end printRR

// prints a line in right and left justify alignment
void printJ(int N, line l){

    l.charCount -= (l.wordCount - 1);

    if (l.wordCount == 1){

        if (l.words[0].length() > N){
            cout << l.words[0].substr(0, N);
        }

        else{
            cout << l.words[0] << string(N - l.charCount, ' ');
        }
    }

    else{
        size_t spaces, remainder;
        spaces = (N - l.charCount) / (l.wordCount - 1);
        remainder = (N - l.charCount) % (l.wordCount - 1);

        cout << l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            if (remainder > 0){
                cout << string(spaces + 1, ' ') << l.words[i];
                remainder--;
            }
            else{
                cout << string(spaces, ' ') << l.words[i];
            }
        }
    }
    cout << endl;
} // end printJ

// prints a line in ragged left alignment
void printRL(int N, line l){

    if (l.words[0].length() > N){
        cout << l.words[0].substr(0, N);
    }

    else{
        size_t spaces = N - l.charCount;
        cout << string(spaces, ' ') << l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            cout << " " << l.words[i];
        }
    }
    cout << endl;
} // end printRL

// prints a line in centered alignment
void printC(int N, line l){

    if (l.words[0].length() > N){
        cout << l.words[0].substr(0, N);
    }

    else{
        size_t startSpaces, endSpaces;
        startSpaces = endSpaces = (N - l.charCount) / 2;

        // Add an extra space to the start if there's an odd number of excess spaces
        if ((N - l.charCount) % 2 == 1) {
            startSpaces++;
        }

        cout << string(startSpaces, ' ') << l.words[0];

        for (size_t i = 1; i < l.words.size(); i++){
            cout << " " << l.words[i];
        }

        cout << string(endSpaces, ' ');
    }
    cout << endl;
} // end printC

// prints a line according to justification mode
void printLine(string cmd, int N, line l){
    if (cmd == "rr"){
        printRR(N, l);
    }
    else if (cmd == "j"){
        printJ(N, l);
    }
    else if (cmd == "rl"){
        printRL(N, l);
    }
    else if (cmd == "c"){
        printC(N, l);
    }
} // end printLine

int main(){
    int N;
    string textFileName;

    cin >> N >> textFileName;
    
    if (N <= 0){
        cerr << "Error, line length must be positive." << endl;
        return 1;
    }

    // import textFile
    ifstream textFile (textFileName);

    if (!textFile){
        cerr << "Error, cannot open specified text file." << endl;
        return 1;
    }

    // get tokens from text file and put into vector
    string token;
    vector<string> tokens;
    while (textFile >> token){
        tokens.push_back(token);
    }

    // create a vector containing all lines
    size_t i = 0;
    vector<line> lines;
    while(i < tokens.size()){
        line l = createLine(N, i, tokens);
        lines.push_back(l);
        i += l.wordCount;
    }

    string cmd;
    string justMode = "rr", dirMode = "f";

    // take input commands
    while(cin >> cmd){
        if (cmd == "rr" || cmd == "rl" || cmd == "c" || cmd == "j"){ // justification mode
            justMode = cmd;
        }

        else if (cmd == "f" || cmd == "r"){ // direction switch
            if (dirMode != cmd){
                lines = reverseOrder(lines);
                dirMode = cmd;
            }
        }

        else if (cmd == "p"){ // print
            for (auto l : lines){
                printLine(justMode, N, l);
            }
        }

        else if (cmd == "k"){ // print kth line
            int k;
            cin >> k;
            if (cin.fail()){ // k is not an integer
                cerr << "Error, command is illegal." << endl;
                return 1;
            }
            
            else if(0 <= k <= lines.size()-1){
                printLine(justMode, N, lines[k]);
            }
        }

        else if (cmd == "s"){ // print lines containing s
            string s;
            cin >> s;
            vector<line> sLines = containsStr(lines, s);

            for (auto l : sLines){
                printLine(justMode, N, l);
            }
        }

        else if (cmd == "q"){ // quit
            return 0;
        }

        else{
            cerr << "Error, command is illegal." << endl;
            return 1;
        }
    }

    return 0;
}