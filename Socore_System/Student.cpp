#include "Student.h"
#include <string>
#include <iomanip>

Student::Student() {
}
Student::Student(string name, string id) : Person(name, id) {
}

void Student::ShowAllSocore() {
	int len = mp[id].size();
	for (int i = 0; i < len; i++) {
		cout << "第" << i + 1 << "次成绩:" << endl;
		cout << right
			<< setw(8) << "语文:" << setw(4) << mp[id][i][0]
			<< setw(8) << "数学:" << setw(4) << mp[id][i][1]
			<< setw(8) << "英语:" << setw(4) << mp[id][i][2]
			<< setw(8) << "编程:" << setw(4) << mp[id][i][3]
			<< setw(8) << "总分:" << mp[id][i][0] + mp[id][i][1] + mp[id][i][2] + mp[id][i][3]
			<< endl;
	}
	system("pause");
	system("cls");
}

void Student::ShowMenu() {//展示学生菜单
	int select = 0;
	while (true) {
		cout << "=====学生菜单=====" << endl;

		cout << "        ---------------------------------\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        1. 查看最新成绩" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        2. 查看自己历次成绩" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        3. 查找成绩" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        0. 退    出" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "        ---------------------------------\n";

		cout << "请输入您的选择";
		cin >> select;
		switch (select) {
			case 1://查看最新成绩
				ShowLatestSocoreSheet();
				break;
			case 2://查看自己历次成绩
				ShowAllSocore();
				break;
			case 3://查找成绩
				FindSocore();
				break;
			case 0:
				cout << "欢迎下次使用!" << endl;
				system("pause");
				system("cls");
				return;
			default:
				cout << "输入有误，请重新输入!" << endl;
				break;
		}
	}
}
