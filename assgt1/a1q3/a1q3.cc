/*
* CS138, W23, Assignment 1, Problem 3
* Main Function
*
* main function is a special function,
* which serves as the entry point for the program.
* 
* Try to keep it as simple as possible
* and implement the logic of your program
* in a1q3.cpp, so that you can write unit tests
* for them and make sure of their expected behavior.
*/

// no argc+argv because we aren't using them in A1

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    // TODO: Solve the problem!
    int N;
    cin >> N;

    if (N <= 0){
        cerr << "Error, line length must be positive." << endl;
        return 1;
    }

    string token;
    vector<string> words;
    while(cin >> token){
        // debug
        // if (token == "eof")
        //     break;
        words.push_back(token);
    }

    size_t currL = 0;
    for(auto t : words){

        // print the first token in a new line
        if (currL == 0){
            // if the token is longer than N characters, only print the first N characters
            if (t.length() > N){
                cout << t.substr(0, N) << endl;
            }
            else{
                cout << t;
                currL += t.length();
            }
        }

        // print tokens following the first, with a space first
        else if (currL + 1 + t.length() <= N){
            cout << " " << t;
            currL += 1 + t.length();
        }

        // printing token exceeds N, print on a new line
        else{
            cout  << endl;
            currL = 0;
            // if the token is longer than N characters, only print the first N characters
            if (t.length() > N){
                cout << t.substr(0, N) << endl;
            }
            else{
                cout << t;
                currL += t.length();
            }
        }
    }

    return 0;
}
