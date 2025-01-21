/*
* CS138, W23, Assignment 1, Problem 4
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
            // break;
        words.push_back(token);
    }

    size_t i = 0;
    while(i < words.size()){

        size_t lineL = 0;
        size_t numWords = 0;
        vector<string> line;

        while (i + numWords < words.size() && lineL < N){

            string currWord = words[i + numWords];

            if (lineL == 0){
                line.push_back(currWord);
                numWords++;
                lineL += currWord.length();
            }

            else if ((lineL + currWord.length() + 1) <= N){
                line.push_back(currWord);
                numWords++;
                lineL += currWord.length() + 1;
            }

            else{
                break;
            }
        }

        lineL -= (numWords - 1);

        // SPECIAL CASES
        if (numWords == 1){
            string singleWord = line[0];
            // if the token is longer than N characters, only print the first N characters
            if (singleWord.length() > N){
                cout << singleWord.substr(0, N);
            }
            // if the token is shorter than N, print the token followed by remaining spaces
            else{
                cout << singleWord << string(N - lineL, ' ');
            }
        }

        else{

            size_t spaces, remainder;
            spaces = (N - lineL) / (numWords - 1);
            remainder = (N - lineL) % (numWords - 1);

            for(int j = 0; j < line.size(); j++){
                string t = line[j];
                
                // print the first token
                if (j == 0){
                    cout << t;
                }

                // print tokens following the first, with spaces first
                else {
                    if (remainder > 0){
                        cout << string(spaces + 1, ' ') << t;
                        remainder--;
                    }
                    else{
                        cout << string(spaces, ' ') << t;
                    }
                }
            }
        }

        cout << endl;
        i += numWords;
    }

    return 0;
}
