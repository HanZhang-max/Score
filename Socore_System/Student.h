#pragma once
#include "Person.h"
#include <vector>
#include <string>
#include <unordered_map>
#include "Socore.h"
class Student : public Person {
public:
	Student();
	Student(string name, string id);
	void ShowAllSocore();
	virtual void ShowMenu();
};