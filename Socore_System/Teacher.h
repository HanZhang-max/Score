#pragma once
#include "Main.h"
#include "Person.h"
class Teacher : public Person {
public:
	Teacher();
	Teacher(string name, string id);
	virtual void ShowMenu();//显示菜单
	unordered_map<string, string> student_info_map_;//存储学生信息的map
	void ResetSocoreSheet();//重置成绩单
	void AddStudent();//添加学生信息
	void DeleteStudent();//删除学生信息
	void AddSocoreSheet();//添加成绩单
	void LoadStudentInfo();//加载学生信息
};