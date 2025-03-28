#include "tasks.h"
#include "utils.h"
#include "cmdapi.h"
#include "data.h"

// STD
#include <cstdint>
#include <errno.h>
#include <cstring>



/*
-----------
	TASK
*/
const std::array<std::string, 5> Task::priors = {RED, YELLOW, GREEN, BLUE, MAGENTA};
const std::array<std::string, 5> Task::priorsv = {"DEADLINE", "IMPORTANT", "GENERAL", "SPECIAL", "MYTHIC"};

Task::
Task(bool _completed, int _y, int _m, int _d,  int _type, std::string _name) : completed(_completed), y(_y), m(_m), d(_d), type(_type), name(_name)
{
	std::string days[] = {"Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
	if (_m < 3) // I forgot what I was doing...
	{
		_m += 12;
		_y--;
	}
	int K = _y % 100;
	int J = _y / 100;
	int h = (_d + (13 * (_m + 1)) / 5 + K + K / 4 + J / 4 - 2 * J) % 7;
	if (h < 0)
        h += 7;
	
	// String assignation
	
	Task::day = days[h];
	Task::dateN = std::to_string(Task::y) + " - " + std::to_string(Task::m) + " - " + std::to_string(Task::d);
	Task::dateV = std::to_string(Task::y) + " - " + months[Task::m-1] + " - " + std::to_string(Task::d);
}

Task::
Task() : completed(false), y(-1), m(-1), d(0), type(-1), name("") {}

int Task::
ReadFile(FILE* file, const std::string& filename)
{
	int err;
	fread(&completed, sizeof(bool), 1, file);
	fread(&y, sizeof(int), 1, file);
	fread(&m, sizeof(int), 1, file);
	fread(&d, sizeof(int), 1, file);
	fread(&type, sizeof(int), 1, file);
	
	size_t size;
	
	err = data::fGetSize(file, filename, size);
	if(err)
		return err;
	
	printf("\n%d", size);
	name.resize(size);
	fread(name.data(), sizeof(char), size, file);
	
	err = data::fGetSize(file, filename, size);
	if(err)
		return err;
	
	printf("\n%d", size);
	dateN.resize(size);
	fread(dateN.data(), sizeof(char), size, file);
	
	err = data::fGetSize(file, filename, size);
	if(err)
		return err;
	printf("\n%d", size);
	dateV.resize(size);
	fread(dateV.data(), sizeof(char), size, file);
	
	printf("%d %d %d %d %s %s %s\n", y, m, d, type, name.c_str(), dateN.c_str(), dateV.c_str());
	fclose(file);
	return 0;
}

int Task::
WritToFile(FILE* file, const std::string& filename) const
{
	int err;
	fwrite(&completed, sizeof(bool), 1, file);
	fwrite(&y, sizeof(int), 1, file);
	fwrite(&m, sizeof(int), 1, file);
	fwrite(&d, sizeof(int), 1, file);
	fwrite(&type, sizeof(int), 1, file);
	
	printf("%d %d %d %d\n ", y, m, d, type);
	
	size_t size;
	err = data::fWritSize(file, filename, name, size);
	if (err)
		return err;
	fwrite(name.c_str(), sizeof(char), size, file);
	
	printf("%d %s\n", size, name.c_str());
	err = data::fWritSize(file, filename, dateN, size);
	if (err)
		return err;
	fwrite(dateN.c_str(), sizeof(char), size, file);
	
	printf("%d %s\n", size, dateN.c_str());
	err = data::fWritSize(file, filename, dateV, size);
	if (err)
		return err;
	fwrite(dateV.c_str(), sizeof(char), size, file);
	
	printf("%d %s\n", size, dateV.c_str());
	fclose(file);
	return 0;
}

/* 
--------------------------
	TASK MANAGER
*/

std::set<std::string> TaskManager::dates;
std::map<std::string, std::vector<Task>> TaskManager::tasks_by_date;

std::vector<int>
TaskManager::maxDays = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; // Max days per month

void TaskManager::
Welcome()
{
	printf("%s=========== Task Manager ------ V1 =============%s\n",
		uts::col(CYAN), uts::col(RESET));
	printf("view - %sView Tasks\n%s",
		uts::col(YELLOW), uts::col(RESET));
	printf("add - %sAdd Task\n%s",
		uts::col(YELLOW), uts::col(RESET));
	printf("help - %sInformation of commands\n%s", 
		uts::col(BLUE), uts::col(RESET));
	while(true)
	{
		cmd::input();
		data::update();
	}
}

void TaskManager::
ViewTasks(const std::string& in)
{
	bool v = false;
	if(in == "-v")
		v = true;
	uts::clear();
	printf("\n=============== LIST OF TASK BY DATE ===============\n");
	for (std::set<std::string>::iterator it = dates.begin(); it != dates.end(); ++it)
	{
		printf("\n-------------------------------------\n");
		while(tasks_by_date[*it].empty() && it != dates.end())
			it = dates.erase(it);
		if(it == dates.end())
			break;
		if(v)
		{
			printf("%s - %s\n", 
				tasks_by_date[*it][0].dateV.c_str(), tasks_by_date[*it][0].day.c_str());
		}
		else
		{
			printf("%s\n", 
				tasks_by_date[*it][0].dateN.c_str());
		}
		for(Task t : tasks_by_date[*it])
		{
			if(v)
			{
				printf("%s%s - %s%s\n", 
					t.priors[t.type].c_str(), t.name.c_str(), t.priorsv[t.type].c_str(), uts::col(RESET));
			}
			else
			{
				printf("%s%s%s\n", 
					t.priors[t.type].c_str(), t.name.c_str(), uts::col(RESET));
			}
		}
    }
	printf("\nEnd...\n\n");
}

bool TaskManager::
ValidateDate(const int& y, const int& m, const int& d)
{
	if(m>12)
	{
		printf("%sInvalid date%s\n", 
			uts::col(RED), uts::col(RESET));
		return false;
	}
	else if(m == 2 && d == 29 && !( !(y % 4) && (y % 100 || !(y % 400)) ))
	{
		printf("%sInvalid date: Not a leap year%s\n", 
			uts::col(RED), uts::col(RESET));
		return false;
	}
	else if(m == 2 && d <= 0)
	{
		printf("%sInvalid date: Not a valid day%s\n", 
			uts::col(RED), uts::col(RESET));
		return false;
	}
	else if(TaskManager::maxDays[m] < d || d <= 0)
	{
		printf("%sInvalid date: Not a valid day for %s%s%s\n", 
			uts::col(RED), uts::col(YELLOW), months[m].c_str(), uts::col(RESET));
		return false;
	}
	else if(y < uts::localT.tm_year + 1900)
	{
		printf("%sInvalid date: Already past%s\n", 
			uts::col(RED), uts::col(RESET));
		return false;
	}
	return true;
}

void TaskManager::
AddTask(const std::string& in)
{
	int y, m, d, type;
	std::string name;
	std::vector<std::string> info;
	std::string buf = "";
	for(int i=0; i<(int)in.length(); ++i)
	{
		buf += in[i];
		if(i == (int)in.length()-1 || in[i+1] == '-' || in[i+1] == ' ')
		{
			info.push_back(buf);
			buf = "";
			continue;
		}
	}
	if(info.size() < 5)
	{
		printf("%sError -add: Invalid format%s\n", 
			uts::col(RED), uts::col(RESET));
		return;
	}
	if (!uts::tryStoi(info[0], y, "Error -add: Could not convert year parameter")) return;
	if (!uts::tryStoi(info[1], m, "Error -add: Could not convert month parameter")) return;
	if (!uts::tryStoi(info[2], d, "Error -add: Could not convert day parameter")) return;
	name = info[3];
	if (!uts::tryStoi(info[4], type, "Error -add: Not valid type\n")) return;
	if(!ValidateDate(y, m, d))
		return;
	
	printf("Do you wish to continue creating the task %s%s%s? (%sN%s/%sY%s)\n", 
		uts::col(YELLOW), name.c_str(), uts::col(RESET), uts::col(RED), uts::col(RESET), uts::col(GREEN), uts::col(RESET));
	if(uts::NY()) 
	{
		printf("%sCouldn't create task: Cancelled%s\n", uts::col(RED), uts::col(RESET));
		return;
	}
	Task tmp = Task(false, y, m, d, type, name);
	tasks_by_date[tmp.dateN].push_back(tmp);
	dates.insert(tmp.dateN);
	printf("%sTask succesfully created%s\n", 
		uts::col(GREEN), uts::col(RESET));
}
