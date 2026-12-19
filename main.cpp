#include <iostream>
#include <string>
#include <iomanip>
using namespace std;


struct Student
{
    double score;
    int id;
    char grade;
};

void assignGrade(Student& s)
{
    if (s.score >=90)         s.grade = 'A';
    else if (s.score >=80)    s.grade = 'B';
    else if (s.score >=70)    s.grade = 'C';
    else if (s.score >=60)    s.grade = 'D';
    else                      s.grade = 'F';
}

double average(const Student* s,int n)
{
    double sum=0;
    for (int i = 0; i < n; ++i)
        sum += s[i].score;
    return sum / n;
}

const Student& best(const Student* s,int n)
{
    int k =0;
    for (int i = 1; i < n; ++i)
        if (s[i].score > s[k].score)
            k = i;
    return s[k];
}

void swapStu(Student& a,Student& b)
{
    Student t = a;
    a = b;
    b = t;
}

void sortDesc(Student* s, int n)
{
    for (int i = 0; i<n - 1; ++i)
        for(int j = 0; j< n - 1 - i; ++j)
            if(s[j].score < s[j+1].score)
                swapStu(s[j],s[j+1]);
}

int main()
{
    int n;
    cin>>n;

    Student stu[100];

    for (int i = 0; i< n;++i)
    {
        cin >> stu[i].id >>stu[i].score;
        assignGrade(stu[i]);
    }

    double avg = average(stu,n);
    sortDesc(stu,n);
    const Student& top = best(stu,n);

    cout <<"学号    成绩    等级" << endl;
    for (int i =0; i<n; ++i)
    {
        const Student& x = stu[i];
        cout << x.id << "  " << fixed << setprecision(1) << x.score
             <<"   "<<x.grade<< endl;
         const char* remark = "";
        switch (x.grade)
        {
        case 'A': remark = "优秀";   break;
        case 'B': remark = "良好";   break;
        case 'C': remark = "中等";   break;
        case 'D': remark = "及格";   break;
        case 'F': remark = "不及格"; break;
        }
        (void)remark;        
    }

    cout << "平均分 " << setprecision(2) << avg
         << "   最高分 " << top.id << " ("
         << setprecision(1) << top.score << ")" << endl;

    cout << "sizeof(Student)=" << sizeof(Student)
         << "  sizeof(int)=" << sizeof(int)
         << "  sizeof(double)=" << sizeof(double) << endl;

    return 0;

}
