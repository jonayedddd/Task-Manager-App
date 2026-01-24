#include <iostream>
#include "Task Manager.h"

void TaskManager::addTask(const Task& pTask)
{ 
	mTasks.push_back(pTask);
}

void TaskManager::deleteTask(const size_t pIndex)
{
	if (pIndex >= mTasks.size())
	{
		std::cout << "Invalid Task Number";
		return;
	}
	else
		mTasks.erase(mTasks.begin() + pIndex);
}

std::string TaskManager::getTaskFormatString(std::string columnTitle)
{
	std::string rowFormatString = "";
	bool firstColumnTitleComplete = false;

	for (size_t i = 0; i < columnTitle.length(); i++)
	{
		if (not firstColumnTitleComplete)
		{
			if (columnTitle[i + 1] == ' ')
				firstColumnTitleComplete = true;
			if (i == 0)
				rowFormatString = "|";
			else
				rowFormatString = rowFormatString + " ";
		}
		else
		{
			if (columnTitle[i] != ' ' and columnTitle[i - 1] == ' ' and columnTitle[i + 1] != ' ')
				rowFormatString = rowFormatString + "|";
			else
				rowFormatString = rowFormatString + " ";
		}
	}

	return rowFormatString;
}

void TaskManager::getTaskDetailsString(std::string &taskDetailsString, TitleCount titleCount, 
	std::string taskSR, std::string taskTitle, Priority taskPriority, bool taskStatus)
{ 
	std::string tempTaskDetail = "";
	size_t taskFormatSringIndex = 0;

	while (taskFormatSringIndex < taskDetailsString.length())
	{
		//Adding task details
		if (taskDetailsString[taskFormatSringIndex] == '|')
		{
			switch (titleCount)
			{
			case SR:
				tempTaskDetail = taskSR;
				titleCount = TITLE;
				break;

			case TITLE:
				tempTaskDetail = taskTitle;
				titleCount = PRIORITY;
				break;

			case PRIORITY:
				switch (taskPriority)
				{
				case LOW:
					tempTaskDetail = "Low";
					break;
				case MEDIUM:
					tempTaskDetail = "Medium";
					break;
				case HIGH:
					tempTaskDetail = "High";
					break;
				}
				titleCount = STATUS;
				break;

			case STATUS:
				if (taskStatus == true)
				{
					tempTaskDetail = "Complete";
				}
				else
				{
					tempTaskDetail = "Pending";
				}
				break;
			}

			for (const char& currentChar : tempTaskDetail)
			{
				taskDetailsString[taskFormatSringIndex] = currentChar;
				taskFormatSringIndex++;
			}
		}
		else
			taskDetailsString[taskFormatSringIndex] = ' ';
		taskFormatSringIndex++;
	}

}

std::tuple <std::string, Priority, bool> 
TaskManager::readTaskDetailsFromVector(const Task &task)
{
	return {
	task.getTitle(),
	task.getPriority(),
	task.getIsComplete()};

}

void TaskManager::listTasks()
{
	const std::string columnTitle = "#    Title                Priority    Status  ";
	std::string taskFormatString = getTaskFormatString(columnTitle);
	std::string taskDetailsString = "";
	std::string taskSR;
	//taskTitle;
	TitleCount titleCount;
	//Priority taskPriority;
	//bool taskStatus;
	//std::tuple taskDetailsTuple;

	std::cout << "\n\n" << columnTitle << "\n\n";

	for(size_t taskIndex = 0; taskIndex < mTasks.size(); taskIndex++)
	{
		taskDetailsString = taskFormatString;
		titleCount = SR;
		
		const auto &task = mTasks[taskIndex];

		taskSR = std::to_string(taskIndex + 1);
		auto [taskTitle, taskPriority, taskStatus] = readTaskDetailsFromVector(task);
		
		getTaskDetailsString(taskDetailsString, titleCount, taskSR, taskTitle, taskPriority, taskStatus);

		std::cout << taskDetailsString << "\n";
	}
	std::cout << "\n\n";
}

void TaskManager::saveTasksToFile()
{
	std::ofstream tasksFile;
	std::string taskDetailsString;

	tasksFile.open("tasksFile.txt");
	
	for (int taskIndex = 0; taskIndex < mTasks.size(); taskIndex++)
	{
		taskDetailsString = "";
		const auto& task = mTasks[taskIndex];
		auto [taskTitle, taskPriority, taskStatus] = readTaskDetailsFromVector(task);
		taskDetailsString += taskTitle + "|";
		switch (taskPriority)
		{
		case LOW:
			taskDetailsString = taskDetailsString + "Low" + "|";
			break;
		case MEDIUM:
			taskDetailsString = taskDetailsString + "Medium" + "|";
			break;
		case HIGH:
			taskDetailsString = taskDetailsString + "High" + "|";
			break;
		}
		taskDetailsString += std::to_string(taskStatus) + "\n";
		tasksFile << taskDetailsString;
	}
	
	tasksFile.close();
}

bool TaskManager::stringToBool(const std::string& stringVar)
{
	if (stringVar == "1")
		return true;
	else if(stringVar == "0")
		return false;
	else
	{
		std::cout << "invalid stringVar value when converting to bool.. false returned\n";
		return false;
	}
}

void TaskManager::readTasksFromFile()
{
	std::ifstream tasksFile;
	std::string taskDetailsString, taskTitle, tempTaskDetailString;
	Priority taskPriority = LOW;
	bool taskStatus = false;
	TitleCount titleCount;
	char CurrentChar, taskDetailComplete;
	Task taskRead("Empty Task", LOW, false);

	tasksFile.open("tasksFile.txt");
	
	if (!tasksFile.is_open())
	{
		std::cout << "Task file not found..";
		return;
	}

	while (std::getline(tasksFile, taskDetailsString))
	{
		if (!taskDetailsString.empty())
		{
			
			titleCount = SR;
			tempTaskDetailString = "";
			for (size_t index = 0; index < taskDetailsString.length(); index++)
			{
				taskDetailComplete = true;
				CurrentChar = taskDetailsString[index];
				if (CurrentChar != '|')
				{
					tempTaskDetailString += CurrentChar;
					taskDetailComplete = false;
				}
				else if (titleCount == SR)
					titleCount = TITLE;
				else if (titleCount == TITLE)
					titleCount = PRIORITY;
				else if (titleCount == PRIORITY)
					titleCount = STATUS;
				else
				{
					std::cout << "Invalid titleCount within if statement in for loop in readTasksFromFile function";
					return;
				}
				
				if (taskDetailComplete)
				{
					switch (titleCount)
					{
					case TITLE:
						taskTitle = tempTaskDetailString;
						tempTaskDetailString = "";
						break;
					case PRIORITY:
						if (tempTaskDetailString == "Low")
							taskPriority = LOW;
						else if (tempTaskDetailString == "Medium")
							taskPriority = MEDIUM;
						else if (tempTaskDetailString == "High")
							taskPriority = HIGH;
						else
						{
							std::cout << "Invalid Priority in readTasksFromFile function\n";
							std::cout << titleCount;
							return;
						}
						tempTaskDetailString = "";
						break;
					case STATUS:
						taskStatus = stringToBool(tempTaskDetailString);
						tempTaskDetailString = "";
						break;
					default: 
						std::cout << "Invalid titleCount within switch in readTasksFromFile function\n";
						std::cout << titleCount;
						return;
					}
				}
			}
			taskRead.setTitle(taskTitle);
			taskRead.setPriority(taskPriority);
			taskRead.setIsComplete(taskStatus);
			mTasks.push_back(taskRead);
		}
	}

	tasksFile.close();

}
