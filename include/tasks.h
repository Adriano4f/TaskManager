#ifndef TASKS_H
#define TASKS_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <array>

enum Priority
{
	DEADLINE,
	IMPORTANT,
	GENERAL,
	SPECIAL,
};

const std::array<std::string, 12> months = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

class Task
{	
	public:
	bool completed = false;
	int y, m, d, type;
	std::string name, day, dateN, dateV;
	static const std::array<std::string, 5> priors; // Priorities colors
	static const std::array<std::string, 5> priorsv; // Priorities Verbose Titles
	Task(bool _completed, int _y, int _m, int _d,  int _type, std::string _name); // Constructor for initialising tasks with known parameters
	Task(); // Default constructor for initialising empty Tasks (for reading saved data for example)
	
	int ReadFile(FILE* file, const std::string& filename);
	int WritToFile(FILE* file, const std::string& filename) const;
};

class TaskManager
{
	private:
		
	public:
		static std::set<std::string> dates;
		static std::map<std::string, std::vector<Task>> tasks_by_date;
		static std::vector<int> maxDays; // Max days per month
		
		static void Welcome();
		static void ViewTasks(const std::string& in);
		
		// Methods - Modules for calculations
		static bool ValidateDate(const int& y, const int& m, const int& d);
		
		// Functional - Modules that interact with user
		static void AddTask(const std::string& in);
	
};

#endif
