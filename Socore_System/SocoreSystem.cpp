#include "Main.h"
#include "Person.h"
#include "Student.h"
#include "Teacher.h"
#include <fstream>
#include "GlobalFile.h"
using namespace std;
int main() {
	int select = 0;
	void Login(string, int);
	while (true) {
		cout << "=====成绩管理系统=====" << endl;
		cout << endl << "请输入您的身份" << endl;
		cout << "\t\t -------------------------------\n";
		cout << "\t\t|                               |\n";
		cout << "\t\t|          1.学    生           |\n";
		cout << "\t\t|                               |\n";
		cout << "\t\t|          2.老    师           |\n";
		cout << "\t\t|                               |\n";
		cout << "\t\t|          0.退    出           |\n";
		cout << "\t\t|                               |\n";
		cout << "\t\t -------------------------------\n";
		cout << "请输入您的选择 ：";
		cin >> select;
		switch (select) {
			case 1://学生
				Login(StudentFile, 1); break;
			case 2://老师
				Login(TeacherFile, 2); break;
			case 0:
				cout << "欢迎下次使用!" << endl;
				return 0;
			default:
				cout << "输入有误，请重新输入!" << endl;
				system("pause");
				system("cls");
				break;
		}
	}
}
void Login(string filename, int type) {
	Person* person = nullptr;
	ifstream ifs;
	ifs.open(filename, ios::in);
	if (!ifs.is_open()){
		cout << "文件不存在" << endl;
		ifs.close();
		system("pause");
		system("cls");
		return;
	}
	string id;
	string name;
	if (type == 1) {
		cout << "请输入学生学号:" << endl;
		cin >> id;
		cout << "请输入学生姓名:" << endl;
		cin >> name;
		string file_name, file_id;
		bool flag = false;
		while (ifs >> file_id && ifs >> file_name) {
			if (id == file_id && name == file_name) {
				person = new Student(file_name, file_id);
				cout << "学生 " << name << " 登录成功!" << endl;
				flag = true;
				system("pause");
				system("cls");
				person->ShowMenu();
				break;
			}
		}
		if (!flag) {
			cout << "学号或姓名错误，登录失败!" << endl;
			system("pause");
			system("cls");
		}
		ifs.close();
	}
	else if (type == 2) {
		cout << "请输入教师工号:" << endl;
		cin >> id;
		cout << "请输入教师姓名:" << endl;
		cin >> name;
		string file_name, file_id;
		bool flag = false;
		while (ifs >> file_id && ifs >> file_name) {
			if (id == file_id && name == file_name) {
				person = new Teacher(file_name, file_id);
				cout << "教师 " << name << " 登录成功!" << endl;
				flag = true;
				system("pause");
				system("cls");
				person -> ShowMenu();
				break;
			}
		}
		if (!flag) {
			cout << "工号或姓名错误，登录失败!" << endl;
			system("pause");
			system("cls");
		}
		ifs.close();
	}
}