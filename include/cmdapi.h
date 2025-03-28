#ifndef CMD_API
#define CMD_API

//STD
#include <unordered_map>
#include <map>
#include <functional>
#include <string>

namespace cmd
{
	extern std::vector<std::pair<std::string, void(*)(const std::string&)>> funcVec; // Vector with all the functions corresponding to each command
	extern std::unordered_map<std::string, void(*)(const std::string&)> funcMap; // Map with all the functions corresponding to each command (initialised using vector functions)
	void init(); // Initialisation of everything
	bool input();
}

#endif