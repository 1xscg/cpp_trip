//students.cpp is the first program I wrote with practical use: a Student Score Management System.
//Please place the executable program in a folder and create two .txt files in the same directory, named cheng.txt and ren.txt.
//cheng.txt is used to store scores and rankings.
//ren.txt is used to save the list of student names.
//The program has 4 service options:
//Service 1: Views and displays the scores from the last exam (stored in cheng.txt) in the terminal.
//Service 2: Prompts you to enter the number of students for the current exam, and then input their names and scores one by one. It ranks them using a Bubble Sort algorithm.
//Service 3: A useless function that mocks you for being a bored person with nothing better to do.
//Service 4: Allows you to directly input scores based on the name list stored in ren.txt. This name list is automatically saved after every program run.
//It is extremely convenient for teachers to use.
//Note: Please make sure cheng.txt, ren.txt, and the program are placed in the same folder.
//i18n Note: This program was written with Chinese user interface strings. 
//If you do not understand Chinese, you can use AI tools to translate 
//the strings in the source code into English.
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

void rshuru(void);
void xianshi(void);
void shuru(void);

struct people
{
    string ren;
    double chen;
};

int main()
{
    cout << "您需要什么服务？" << endl;
    cout << "1显示上一次的成绩\n2输入新考试的成绩\n3啥也不想干，纯闲的\n4通过人名单输入成绩" << endl;
    int fuwu;
    cin >> fuwu;
    switch (fuwu)
    {
    case 1: xianshi(); break;
    case 2: shuru(); break;
    case 3: cout << "真闲" << endl; break;
    case 4: rshuru(); break;
    default: cout << "无效服务项" << endl;
    }
    return 0;
}

// 1. 显示
void xianshi()
{
    ifstream d;
    d.open("cheng.txt");
    if (!d.is_open())
    {
        cout << "打开失败，或许没有上一次成绩的文件夹" << endl;
        return;
    }
    char ch;
    while (d.get(ch))
    {
        cout << ch;
    }
    cout << "完了" << endl;
    d.close();
}

// 2. 输入
void shuru(void)
{
    ofstream s;
    ifstream g;
    ofstream h;
    
    cout << "请输入学生数" << endl;
    int student = 0;
    cin >> student;
    while (student <= 0)
    {
        cout << "班里没人？请重新输入。" << endl;
        cin >> student;
    }
    
    vector<people> stu(student);
    double sum = 0;
    double su = 0;
    
    cout << "开始输入成绩和人名" << endl;
    for (int i = 0; i < student; i++)
    {
        cout << i + 1 << "人: "; 
        cin >> stu[i].ren;
        cout << "成绩: ";
        cin >> stu[i].chen;
        sum += stu[i].chen;
    }

    // 冒泡排序：按成绩降序
    for (int i = 0; i < student - 1; i++) {
        for (int j = 0; j < student - 1 - i; j++) {
            if (stu[j].chen < stu[j + 1].chen) {
                people temp = stu[j];
                stu[j] = stu[j + 1];
                stu[j + 1] = temp;
            }
        }
    }
    
    su = sum / student;
    
    // 保存成绩
    s.open("cheng.txt");
    if (!s.is_open())
    {
        cout << "文件打开失败，无法保存！" << endl;
        return;
    }
    s << "成绩单\n";
    for (int i = 0; i < student; i++)
    {
        s << "人：" << stu[i].ren << ", 成绩：" << stu[i].chen << endl;
    }
    s << "平均分 ：" << su << endl;
    s.close();

    // 保存名单
    h.open("ren.txt");
    if (!h.is_open())
    {
        cout << "无法打开人名单的txt文件" << endl;
        return;
    }
    for (int i = 0; i < student; i++)
    {
        h << stu[i].ren << "%\n";
    }
    cout << "保存完毕" << endl;
    h.close();
}

// 4. 按名单输入
void rshuru(void)
{
    ofstream s;
    ifstream g;
    ofstream h;
    
    cout << "按上次成绩的名单输入成绩" << endl;
    g.open("ren.txt");
      
    if (!g.is_open()) 
    {
        cout << "没有人名单或打开失败" << endl;
        return;
    }
    
    int students = 0;
    char ch;
    while (g.get(ch))
    {
        if (ch == '%') students++;
    }
    
    if (students == 0)
    {
        cout << "没有人名" << endl;
        g.close();
        return;
    }
    
    cout << "名单里有" << students << "个人" << endl;
    g.clear();
    g.seekg(0);
    
    vector<people> stud(students);
    int y = 0;
    string tempname;
    
    while (g.get(ch))
    {
        if (ch == '%')
        {
            stud[y].ren = tempname;
            tempname = "";
            y++;
        }
        else
        {
            tempname += ch;
        }
    }
    g.close();
    
    double sum = 0;
    for (int j = 0; j < students; j++)
    {
        cout << stud[j].ren << " 的成绩：";
        cin >> stud[j].chen;
        sum += stud[j].chen;
    }
    double su = sum / students;

    // 冒泡排序
    for (int i = 0; i < students - 1; i++) {
        for (int j = 0; j < students - 1 - i; j++) {
            if (stud[j].chen < stud[j + 1].chen) {
                people temp = stud[j];
                stud[j] = stud[j + 1]; 
                stud[j + 1] = temp;
            }
        }
    }

    // 保存成绩
    s.open("cheng.txt");
    if (!s.is_open())
    {
        cout << "文件打开失败，无法保存！" << endl;
        return;
    }
    s << "成绩单\n";
    for (int i = 0; i < students; i++)
    {
        s << "人：" << stud[i].ren << ",成绩：" << stud[i].chen << endl;
    }
    s << "平均分 ：" << su << endl;
    s.close();

    // 保存名单
    h.open("ren.txt");
    if (!h.is_open())
    {
        cout << "无法打开人名单的txt文件" << endl;
        return;
    }
    for (int i = 0; i < students; i++)
    {
        h << stud[i].ren << "%\n";
    }
    cout << "保存完毕" << endl;
    h.close();
}
//students.cpp is the first program I wrote with practical use: a Student Score Management System.
//Please place the executable program in a folder and create two .txt files in the same directory, named cheng.txt and ren.txt.
//cheng.txt is used to store scores and rankings.
//ren.txt is used to save the list of student names.
//The program has 4 service options:
//Service 1: Views and displays the scores from the last exam (stored in cheng.txt) in the terminal.
//Service 2: Prompts you to enter the number of students for the current exam, and then input their names and scores one by one. It ranks them using a Bubble Sort algorithm.
//Service 3: A useless function that mocks you for being a bored person with nothing better to do.
//Service 4: Allows you to directly input scores based on the name list stored in ren.txt. This name list is automatically saved after every program run.
//It is extremely convenient for teachers to use.
//Note: Please make sure cheng.txt, ren.txt, and the program are placed in the same folder.
