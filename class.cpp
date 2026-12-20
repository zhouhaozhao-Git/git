#include<iostream>
#include <iomanip>  
using namespace std;

class student 
{

private:
    double score_;
    int id_;
    char grade_;

public:
    student() : score_(0), id_(0), grade_('?') {}
    student(int id,double score) : score_(score), id_(id), grade_('?') {
        assignGrade();
    }
void assignGrade() {
        if (score_ >= 90) grade_ = 'A';
        else if (score_ >= 80) grade_ = 'B';
        else if (score_ >= 70) grade_ = 'C';
        else if (score_ >= 60) grade_ = 'D';
        else grade_ = 'F';
    }
int id() const { return id_; }
    double score() const { return score_; }
    char grade() const { return grade_; }

};

class GradeBook 

{
    private:
        student stu_[100];
        int n_;

    public:
        explicit GradeBook(int n) : n_(n) 
        {
            for (int i = 0; i < n_; ++i) {
                int id;
                double score;
                cin >> id >> score;
                stu_[i] = student(id, score);
            }
        }
double average() const 
        {
            double sum = 0;
            for (int i = 0; i < n_; ++i) {
                sum += stu_[i].score();
            }
            return sum / n_;
        }

        const student& best() const 
        {
            int k = 0;
            for (int i = 1; i < n_; ++i) {
                if (stu_[i].score() > stu_[k].score()) {
                    k = i;
                }
            }
            return stu_[k];
        }

        void swapStu(student& a, student& b) 
        {
            student t = a;
            a = b;
            b = t;
        }

        void sortDesc() 
        {
            for (int i = 0; i < n_ - 1; ++i) {
                for (int j = 0; j < n_ - 1 - i; ++j) {
                    if (stu_[j].score() < stu_[j + 1].score()) {
                        swapStu(stu_[j], stu_[j + 1]);
                    }
                }
            }
        }

        void printTable() const 
        {
            cout << "学号    成绩    等级" << endl;
            for (int i = 0; i < n_; ++i) {
                const student& x = stu_[i];
                cout << x.id() << "  " << fixed << setprecision(1) << x.score()
                     << "   " << x.grade() << endl;
                const char* remark = "";
                switch (x.grade()) {
                    case 'A': remark = "优秀"; break;
                    case 'B': remark = "良好"; break;
                    case 'C': remark = "中等"; break;
                    case 'D': remark = "及格"; break;
                    case 'F': remark = "不及格"; break;
                }
                (void)remark;
            }
        }
};

int main(){
    int n;
    cin >> n;

    GradeBook gradeBook(n);

    double avg = gradeBook.average();
    gradeBook.sortDesc();
    const student& top = gradeBook.best();

    gradeBook.printTable();

    cout <<"平均分" <<  setprecision(2) << avg 
         <<"最高分"<<top.id()<<"("<<setprecision(1)<<top.score()<<")"<<endl;

    cout<<"sizeof(Student)="<<sizeof(student)
        <<"sizeof(int)="<<sizeof(int)
        <<"sizeof(double)="<<sizeof(double)<<endl;

    return 0;
}