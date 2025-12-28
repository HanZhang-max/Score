#pragma once
#include "Main.h"
#include <string>
#include <vector>
#include <unordered_map>
#include "Socore.h"
class Person {
public:
	string name;
	string id;
	int k;
	virtual void ShowMenu();
	Person();
	Person(string name, string id);
	~Person();
	void LoadSocore();//将成绩加载到学生的map和vector中
	vector<ScoreNode> v;
	unordered_map<string, vector<vector<int>>>mp;
	void FindSocore();
	void ShowLatestSocoreSheet();
};