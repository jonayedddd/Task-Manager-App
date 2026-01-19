#pragma once
#include <vector>
#include "task.h"

enum TitleCount 
{
	SR, TITLE, PRIORITY, STATUS
};

class TaskManager
{
private:
	std::vector<Task> mTasks;
	const std::string FIVESPACE = "     ";
	const std::string TENSPACE = "          ";

public:
	void addTask(const Task &pTask);
	void deleteTask(const size_t pTaskNumber);
	void listTasks();
};