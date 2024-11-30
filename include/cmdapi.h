#ifndef CMD_API
#define CMD_API

//STD
#include <unordered_map>
#include <map>
#include <functional>
#include <string>

namespace cmd
{
	extern std::vector<std::pair<std::string, void(*)(const std::string&)>> funcVec;
	extern std::unordered_map<std::string, void(*)(const std::string&)> funcMap;
	void init();
	bool input();
}

#endif