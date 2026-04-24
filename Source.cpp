#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <string>
using namespace std;

struct course
{
    string code;
    string name;
    queue<string> pre;

public:
    void print()
    {
        cout << "Course code : " << code << endl;
        cout << "Name of the course : " << name << endl;
        bool l = false;
        if (!pre.empty())
        {
            l = true;
            queue<string> temp;
            cout << "Prequisties : ";
            while (!pre.empty())
            {
                cout << pre.front() << " ";
                temp.push(pre.front());
                pre.pop();
            }
            while (!temp.empty())
            {
                pre.push(temp.front());
                temp.pop();
            }
        }
        if (l)
            cout << endl;
    }
};
class data
{
    ifstream file;
    vector<course> courses;
    vector<string> sortedNames;
    bool load = false;

public:
    bool isLoaded()
    {
        return load;
    }
    void LoadData(string name)
    {
        if (load)
        {
            cout << "File already loaded\n";
            return;
        }
        file.open(name);
        if (file.is_open())
        {
            load = true;
            while (!file.eof())
            {
                string line;
                getline(file, line);

                string word = "";
                int flag = 0;
                course temp;

                for (int i = 0; i < line.length(); i++)
                {
                    if (line[i] != ',' && i != line.length() - 1)
                    {
                        word += line[i];
                    }
                    else
                    {
                        if (i == line.length() - 1)
                            word += line[i];

                        flag++;
                        if (flag == 1)
                        {
                            temp.code = word;
                            word = "";
                        }
                        else if (flag == 2)
                        {
                            temp.name = word;
                            sortedNames.push_back(word);
                            word = "";
                        }
                        else
                        {
                            temp.pre.push(word);
                            word = "";
                        }
                    }
                }

                courses.push_back(temp);
            }
        }
        else
            cout << "Error openning file\n";
    }

    void printSortedNames()
    {
        sort(sortedNames.begin(), sortedNames.end());
        cout << "\n\nAlphanumeric list of all the courses in the Computer Science department : \n\n";
        for (auto name : sortedNames)
        {
            cout << name << endl;
        }
    }

    void print()
    {
        for (auto v : courses)
        {
            cout << "----------------------\n";
            v.print();
            cout << "----------------------\n";
        }
    }
};

int main()
{

    class data obj;
    int loaded = 0;
    string str;
    str = "C:/Users/mihir/Downloads/ProjectCS300/ProjectCS300/data.txt";
    while (true)
    {
        cout << "\n1. Load Data Structure. " << endl;
        cout << "2. Print Course List. " << endl;
        cout << "3. Print Course. " << endl;
        cout << "4. Exit.\n";
        cout << "Enter a number : ";
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
            if (obj.isLoaded())
            {
                cout << "File already loaded\n";
                break;
            }
            cout << "\nEnter file name : ";
            cin >> str;
            obj.LoadData(str);
            loaded = obj.isLoaded();
            if (!loaded)
            {
                cout << "Error could not open file\n";
            }
            else
            {
                cout << "File Loaded successfully!\n";
            }
            break;
        case 2:
            if (loaded == 0)
            {
                cout << "File is not loaded\n";
                break;
            }
            else
            {
                obj.printSortedNames();
            }
            break;
        case 3:
            if (loaded == 0)
            {
                cout << "File is not loaded\n";
                break;
            }
            else
            {
                obj.print();
                break;
            }

        case 4:
            return 0;
            break;
        default:
            cout << "Task not found!\n";
            break;
        }
    }

    return 0;
}
