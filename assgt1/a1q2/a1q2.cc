/*
* CS138, W23, Assignment 1, Problem 2
* Main Function
*
* main function is a special function,
* which serves as the entry point for the program.
* 
* Try to keep it as simple as possible
* and implement the logic of your program
* in a1q2.cpp, so that you can write unit tests
* for them and make sure of their expected behavior.
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// no argc+argv because we aren't using them in A1
int main() {
    // TODO: Solve the problem!
    int N;
    char cmd;
    cin >> N >> cmd;
    cin.ignore();

    if (N <= 0){
        cerr << "Error, line length must be positive." << endl;
        return 1;
    }

    if (cmd != 'f' && cmd != 'r' && cmd != 'g'){
        cerr << "Error, command is illegal." << endl;
        return 1;
    }

    vector<string> L;
    string line;

    // print in the input order (from Q1)
    if (cmd == 'f'){
        
        while(getline(cin, line)){
            L.push_back(line);
        }

        for(auto s : L){
            if (s.length() > N){
                cout << s.substr(0, N) << endl;
            }
            else{
                cout << s << endl;
            }
        }
    }

    // print in reverse order
    else if (cmd == 'r'){
        
        while(getline(cin, line)){
            L.push_back(line);
        }

        for (int i = L.size() - 1; i >= 0; i--) {
            if (L[i].length() > N){
                cout << L[i].substr(0, N) << endl;
            }
            else{
                cout << L[i] << endl;
            }
        }
    }

    // print only the strings containing fnord
    else if (cmd == 'g'){
        
        while(getline(cin, line)){
            if (line.find("fnord") != string::npos){
                L.push_back(line);
            }
        }

        for(auto s : L){
            if (s.length() > N){
                cout << s.substr(0, N) << endl;
            }
            else{
                cout << s << endl;
            }
        }
    }

    return 0;
}
