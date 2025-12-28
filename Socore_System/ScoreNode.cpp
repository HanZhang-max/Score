#include "Socore.h"
ScoreNode::ScoreNode() : name(""), id(""), chinese(0), math(0), english(0), programming(0) {}
ScoreNode::ScoreNode(string name, string id, int chinese, int math, int english, int programming) 
	: name(name), id(id), chinese(chinese), math(math), english(english), programming(programming), 
	sum(chinese + math + english + programming){
}