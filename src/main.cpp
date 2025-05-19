#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    vector<string> msg {"Hello", "C++", "World", "from", "VS Code", "and the C++ extension!"};
    msg.assign(20, "Hello");
    msg.push_back("Hello");
    for (const string& word : msg)
    {
        cout << word << " ";
        cout << endl;
    }
    return 0;
}
