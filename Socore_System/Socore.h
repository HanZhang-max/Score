#pragma once
#include "Main.h"
class ScoreNode {
public:
	string name;
	string id;
	int chinese;
	int math;
	int english;
	int programming;
	int sum;
	ScoreNode();
	ScoreNode(string name, string id, int chinese, int math, int english, int programming);
};