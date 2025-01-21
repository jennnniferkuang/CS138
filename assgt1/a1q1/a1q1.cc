/*
* CS138, W23, Assignment 1, Problem 1
* Main Function
*
* main function is a special function,
* which serves as the entry point for the program.
* 
* Try to keep it as simple as possible
* and implement the logic of your program
* in a1q1.cpp, so that you can write unit tests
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
    cin >> N;
    cin.ignore();

    if (N <= 0){
        cerr << "Error, line length must be positive." << endl;
        return 1;
    }

    vector<string> L;
    string line;
    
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

    return 0;
}
