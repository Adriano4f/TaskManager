#ifndef TASKS_H
#define TASKS_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <array>

enum
{
	DEADLINE,
	IMPORTANT,
	GENERAL,
	SPECIAL,
};

class Task
{
	protected:
		static const std::array<std::string, 12> months;
		
	public:
	bool completed = false;
	int y, m, d, type;
	std::string name, day, dateN, dateV;
	static const std::array<std::string, 5> priors;
	static const std::array<std::string, 5> priorsv;
	Task(bool _completed, int _y, int _m, int _d,  int _type, std::string _name);
	Task();
	
	int ReadFile(FILE* file, const std::string& filename);
	int WritToFile(FILE* file, const std::string& filename) const;
};

class TaskManager
{
	private:
		
	public:
		static std::set<std::string> dates;
		static std::map<std::string, std::vector<Task>> tasks_by_date;
		static std::vector<int> maxDays;
		static void Welcome();
		static void ViewTasks(const std::string& in);
		static bool ValidateDate(const int& y, const int& m, const int& d);
		static void AddTask(const std::string& in);
	
};

#endif
