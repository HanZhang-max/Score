#include "Person.h"
#include <fstream>
#include <sstream>
#include <iomanip>
void Person::ShowMenu() {
}
Person::Person(){
	mp.clear();
	v.clear();
	LoadSocore();
}
Person::Person(string name, string id) : name(name), id(id) {
	mp.clear();
	v.clear();
	LoadSocore();
}
void Person::LoadSocore() {//将成绩加载到学生的map和vector中
	mp.clear();
	v.clear();
	ifstream ifs(SocoreFile);
	ifstream ifs1(CountFile);
	if (!ifs.is_open()) {
		std::cout << "文件不存在" << std::endl;
		return;
	}
	ifs1 >> k;
	ifs1.close();

	int count = 0;
	std::string line;
	while (std::getline(ifs, line)) {
		if (line.empty()) continue;
		if (line.back() == '\r') line.pop_back(); // 移除 Windows 回车符
		std::istringstream iss(line);
		int n;
		if (!(iss >> n)) continue;
		count++;
		for (int i = 0; i < n; i++) {
			if (!std::getline(ifs, line)) break;

			std::istringstream iss2(line);
			std::string id, name;
			int c, m, e, p;
			if (!(iss2 >> id >> name >> c >> m >> e >> p)) {
				std::cout << "读取行错误: " << line << std::endl;
				continue;
			}

			if (count == k) {
				v.push_back(ScoreNode(name, id, c, m, e, p));
			}
			mp[id].push_back({ c, m, e, p });
		}
	}
	ifs.close();
}

void Person::FindSocore() {//查找成绩
	cout << "请输入要查找的学生学号:";
	string sid;
	cin >> sid;
	auto it = mp.find(sid);
	if (it != mp.end()) {
		int len = it->second.size();
		for (int i = 0; i < len; i++) {
			cout << "第" << i + 1 << "次成绩:" << endl;
			cout << right
				<< setw(8) << "语文:" << setw(4) << it->second[i][0]
				<< setw(8) << "数学:" << setw(4) << it->second[i][1]
				<< setw(8) << "英语:" << setw(4) << it->second[i][2]
				<< setw(8) << "编程:" << setw(4) << it->second[i][3]
				<< setw(8) << "总分:" << it->second[i][0] + it->second[i][1] + it->second[i][2] + it->second[i][3]
				<< endl;
		}
	}
	else {
		cout << "未找到该学生的成绩信息!" << endl;
	}
	system("pause");
	system("cls");
}
void Person::ShowLatestSocoreSheet() {
	for (auto& it : v) {
		cout << right
			<< setw(10) << "姓名:" << setw(10) << it.name
			<< setw(10) << "学号:" << it.id << endl;

		cout << right
			<< setw(8) << "英语:" << setw(4) << it.chinese
			<< setw(8) << "政治:" << setw(4) << it.math
			<< setw(8) << "数学:" << setw(4) << it.english
			<< setw(8) << "408:" << setw(4) << it.programming
			<< setw(8) << "总分:" << it.sum << endl;
	}
	system("pause");
	system("cls");
}
Person::~Person() {
	mp.clear();
	v.clear();
}