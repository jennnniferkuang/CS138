#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;

    if(n<=0){
        cerr << "Error, line length must be positive." << endl;
        return 0;
    }
    vector<string> lines;
    string word;
    
    while (cin >> word) { 
        if (word == "EOF")
            break;
        lines.push_back(word);
    }
    
        int curLen = 0;
        bool firstLine = true;

        for(auto word : lines){
            cout << word << " " << "[LEN: " <<word.length() << "]"<<endl;


        }
        

    

    
    return 0;
}