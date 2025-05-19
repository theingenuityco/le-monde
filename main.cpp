#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    vector<string> msg {"Hello", "C++", "World", "from", "VS Code", "and the C++ extension!"};
    msg.assign(10, "Hi");
    for (const string& word : msg)
    {
        cout << word << " ";
    }
    cout << endl;
    return 0;
}
