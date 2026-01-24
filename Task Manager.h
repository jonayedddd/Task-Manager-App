#pragma once
#include <vector>
#include <fstream>
#include "task.h"

enum TitleCount 
{
	SR, TITLE, PRIORITY, STATUS
};



class TaskManager
{
private:
	std::vector<Task> mTasks;

private:
	std::string getTaskFormatString(std::string columnTitle);
	void getTaskDetailsString(std::string &taskDetailsString, TitleCount titleCount,
		std::string taskSR, std::string taskTitle, Priority taskPriority, bool taskStatus);
	
	std::tuple <std::string, Priority, bool>
		readTaskDetailsFromVector(const Task& task);

	bool stringToBool(const std::string& stringVar);

public:
	void addTask(const Task &pTask);
	void deleteTask(const size_t pTaskNumber);
	void listTasks();
	void saveTasksToFile();
	void readTasksFromFile();

};