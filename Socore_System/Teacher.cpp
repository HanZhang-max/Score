#include "Teacher.h"
#include <iomanip>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
class cmp {
public:
	bool operator()(const ScoreNode& a, const ScoreNode& b) {
		return a.sum > b.sum;
	}
};
Teacher::Teacher() {
	LoadStudentInfo();
}
Teacher::Teacher(string name, string id) : Person(name, id) {
	LoadStudentInfo();
}
void Teacher::ShowMenu() {
	while (true) {
		cout << "欢迎教师 " << name << " 使用成绩管理系统!" << endl;
		cout << "        ---------------------------------\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        1. 添加学生信息" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        2. 删除学生信息" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        3. 查看最新成绩单" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        4. 查找成绩" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        5. 添加成绩单" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        6. 重置成绩单" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "       |" << setw(33) << left << "        0. 退    出" << "|\n";
		cout << "       |" << setw(33) << " " << "|\n";
		cout << "        ---------------------------------\n";
		int select = 0;
		cout << "请输入您的选择";
		cin >> select;
		switch (select) {
			
			case 1://添加学生信息
				AddStudent();
				break;
			case 2://删除学生信息
				DeleteStudent();
				break;
			case 3://查看最新成绩单
				ShowLatestSocoreSheet();
				break;
			case 4://查找成绩
				FindSocore();
				break;
			case 5://添加成绩单
				AddSocoreSheet();
				break;
			case 6://重置成绩单
				ResetSocoreSheet();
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
void Teacher::LoadStudentInfo() {
	//加载学生信息
	student_info_map_.clear();
	ifstream ifs;
	ifs.open(StudentFile, ios::in);
	if (!ifs.is_open()) {
		cout << "文件不存在" << endl;
		ifs.close();
		return;
	}
	string sid;
	string sname;
	while (ifs >> sid && ifs >> sname) {
		student_info_map_[sid] = sname;
	}
	ifs.close();

}
void Teacher::AddStudent() {//添加学生信息
	cout << "添加学生信息" << endl;
	int n = 0;
	cout << "请输入要添加的学生人数:";
	cin >> n;
	if (n < 0) {
		cout << "输入有误!" << endl;
	}
	else {
		ofstream ofs(StudentFile, ios::app);
		for (int i = 0; i < n; i++) {
			string sid, sname;
			cout << "请输入第" << i + 1 << "个学生的学号:";
			cin >> sid;
			cout << "请输入第" << i + 1 << "个学生的姓名:";
			cin >> sname;
			ofs << sid << " " << sname << endl;
		}
		ofs.close();
		LoadStudentInfo();
		cout << "添加成功!" << endl;
		system("pause");
		system("cls");
	}

}
void Teacher::DeleteStudent() {//删除学生信息
	cout << "删除学生信息" << endl;
	cout << "想要删除的学生人数:";
	int n;
	cin >> n;
	if (n < 0) {
		cout << "输入有误!" << endl;
		return;
	}
	else {
		string sid;
		for (int i = 0; i < n; i++) {

			cout << "请输入第" << i + 1 << "个学生的学号:";
			cin >> sid;
			if (student_info_map_.find(sid) == student_info_map_.end()) {
				cout << "学号为" << sid << "的学生不存在!" << endl;

			}
			else {
				student_info_map_[sid] = "";
			}
		}
		ofstream ofs(StudentFile, ios::trunc);
		for (auto& it : student_info_map_) {
			if (it.second != "") {
				ofs << it.first << " " << it.second << endl;
			}
		}
		ofs.close();
		LoadStudentInfo();
		cout << "删除成功!" << endl;
		system("pause");
		system("cls");
	}
}
void Teacher::AddSocoreSheet() {
	//添加成绩单
	cout << "添加成绩单" << endl;
	int student_count = 0;
	
	
	
	cout << "请输入要添加成绩单的学生人数:";
	cin >> student_count;
	if (student_count < 0) {
		cout << "输入有误!" << endl;
		return;
	}
	else {
		vector<ScoreNode> new_scores;
		for (int i = 0; i < student_count; i++) {
			string sid, sname;
			int english, math, programming, zheng;
			while (true) {
				cout << "请输入第" << i + 1 << "个学生的学号:";
				cin >> sid;
				if (student_info_map_.find(sid) == student_info_map_.end()) {
					cout << "学号为" << sid << "的学生不存在，请重新输入!" << endl;
				}
				else {
					break;
				}
			}
			cout << "请输入第" << i + 1 << "个学生的姓名:";
			while (true) {
				cin >> sname;
				if (sname != student_info_map_[sid]) {
					cout << "姓名与学号不匹配，请重新输入!" << endl;
				}
				else {
					break;
				}
			}
			cout << "请输入第" << i + 1 << "个学生的英语成绩:";
			while(true) {
				cin >> english;
				if (english < 0 || english > 100) {
					cout << "成绩输入有误，请重新输入!" << endl;
				}
				else {
					break;
				}
			}
			cout << "请输入第" << i + 1 << "个学生的政治成绩:";
			while (true) {
				cin >> zheng;
				if (zheng < 0 || zheng > 100) {
					cout << "成绩输入有误，请重新输入!" << endl;
				}
				else {
					break;
				}
			}
			cout << "请输入第" << i + 1 << "个学生的数学成绩:";
			while (true) {
				cin >> math;
				if (math < 0 || math > 150) {
					cout << "成绩输入有误，请重新输入!" << endl;
				}
				else {
					break;
				}
			}
			cout << "请输入第" << i + 1 << "个学生的408成绩:";
			while (true) {
				cin >> programming;
				if (programming < 0 || programming > 150) {
					cout << "成绩输入有误，请重新输入!" << endl;
				}
				else {
					break;
				}
			}
			new_scores.push_back(ScoreNode(sname, sid, english, math, english, programming));
		}
		sort(new_scores.begin(), new_scores.end(), cmp());
		ofstream ofs(SocoreFile, ios::app);

		ofs << student_count << endl;
		for (auto& it : new_scores) {
			ofs << it.id << " " << it.name << " "
				<< it.chinese << " " << it.math << " "
				<< it.english << " " << it.programming << endl;
		}
		ofs.close();
		ofstream ofs1(CountFile, ios::trunc);
		ofs1 << ++k;
		ofs1.close();
		LoadSocore();
		cout << "成绩单添加成功!" << endl;
		system("pause");
		system("cls");
	}

}
void Teacher::ResetSocoreSheet() {//重置成绩单
	cout << "重置成绩单" << endl;
	cout << "确定要重置成绩单吗？(y/n):";
	char ch;
	cin >> ch;
	if (ch != 'y' && ch != 'Y') {
		cout << "取消重置成绩单!" << endl;
		system("pause");
		system("cls");
		return;
	}
	ofstream ofs(SocoreFile, ios::trunc);
	ofs.close();
	ofstream ofs1(CountFile, ios::trunc);
	ofs1 << 0;
	ofs1.close();
	k = 0;
	v.clear();
	mp.clear();
	cout << "成绩单重置成功!" << endl;
	system("pause");
	system("cls");
}