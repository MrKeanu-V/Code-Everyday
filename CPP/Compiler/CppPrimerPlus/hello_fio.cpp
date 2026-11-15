#include <fstream>
#include <iostream>
using namespace std;

void hello_fo()
{
    ofstream fout;
    fout.open("hello.txt");
    fout << "Hello, File I/O!" << endl;
    char word[20];
    cout << "Please input a word: ";
    cin.getline(word, 20);
    fout << word << endl;
    fout.close();
}

void hello_fi()
{
    ifstream fin;
    fin.open("hello.txt");
    string line;
    while (getline(fin, line))
    {
        cout << line << endl;
    }
    fin.close();
}

int main()
{
    cout << "Hello, File I/O!" << endl;
    hello_fo();
    hello_fi();
    return 0;
}