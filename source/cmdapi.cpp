#include "cmdapi.h"
#include "tasks.h"
#include "utils.h"
#include "data.h"

namespace cmd
{
	
	std::vector<std::pair<std::string, void(*)(const std::string&)>> funcVec = 
	{
		{"add", static_cast<void(*)(const std::string&)>(TaskManager::AddTask)},
		{"view", static_cast<void(*)(const std::string&)>(TaskManager::ViewTasks)}
	};

	std::unordered_map<std::string, void(*)(const std::string&)> funcMap;

	void init()
	{
		data::initialise();
		uts::iniT();
		for(const std::pair<std::string, void(*)(const std::string&)>& func : funcVec)
			cmd::funcMap[func.first] = func.second;
	}

	bool input()
	{
		std::string in;
		fflush(stdin); std::getline(std::cin, in);
		std::string cmd;
		std::string params;
		for(int i=0; i<(int)in.length(); ++i)
		{
			if(in[i] == ' ')
			{
				params = in.substr(i+1, in.length());
				break;
			}
			cmd += in[i];
		}
		try
		{    
			cmd::funcMap.at(cmd)(params);
			return true;
		}
		catch (const std::out_of_range&) 
		{
			printf("%scmdapi: Command '%s' not found%s\n", uts::col(RED), cmd.c_str(), uts::col(RESET));
			return false;
		}
		catch (...) 
		{
			printf("%scmdapi: Unknown Error %s\n", uts::col(RED), uts::col(RESET));
			return false;
		}
	}
}