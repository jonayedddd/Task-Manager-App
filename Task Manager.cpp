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

void TaskManager::listTasks()
{
	std::string spacesToTitle, spacesToPriority, SpacesToStatus;
	TitleCount titleCount;
	
	std::string taskSR, taskTitle, addToTemp;
	Priority taskPriority;
	bool taskStatus;
	size_t tempIndex;

	bool firstColumnTitleComplete = false;
	const std::string columnTitle = "#    Title                Priority    Status  ";
	std::string temp = "";
	//std::cout << "o" << columnTitle[0] << "y";
	//std::cout << mTasks.size() << "\n";
	
	std::cout << "\n\n" << columnTitle << "\n\n";


	for (size_t i = 0; i < columnTitle.length(); i++)
	{
		if (not firstColumnTitleComplete)
		{
			if(columnTitle[i+1] == ' ')
				firstColumnTitleComplete = true;
			if (i == 0)
				temp = "|";
			else
				temp = temp + " ";
		}
		else
		{	
			if (columnTitle[i] != ' ' and columnTitle[i - 1] == ' ' and columnTitle[i + 1] != ' ')
				temp = temp + "|";
			else
				temp = temp + " ";
		}
	}

	const std::string TEMP = temp;
	//std::cout << temp << "\n";
	for(size_t taskIndex = 0; taskIndex < mTasks.size(); taskIndex++)
	{
		temp = TEMP;
		titleCount = SR;
		const auto &task = mTasks[taskIndex];

		taskSR = std::to_string(taskIndex + 1);
		taskTitle = task.getTitle();
		taskPriority = task.getPriority();
		taskStatus = task.getIsComplete();

		tempIndex = 0;

		while(tempIndex < temp.length())
		{
			if (temp[tempIndex] == '|')
			{
				switch (titleCount)
				{
				case SR:
					addToTemp = taskSR;
					titleCount = TITLE;
					break;

				case TITLE:
					addToTemp = taskTitle;
					titleCount = PRIORITY;
					break;

				case PRIORITY:
					switch (taskPriority)
					{
					case LOW:
						addToTemp = "Low";
						break;
					case MEDIUM:
						addToTemp = "Medium";
						break;
					case HIGH:
						addToTemp = "High";
						break;
					}
					titleCount = STATUS;
					break;

				case STATUS:
					if (taskStatus == true)
					{ 
						addToTemp = "Complete";
					}
					else
					{
						addToTemp = "Pending";
					}
					break;
				}

				for (const char& currentChar : addToTemp)
				{
					temp[tempIndex] = currentChar;
					tempIndex++;
				}
			}
			else
				temp[tempIndex] = ' ';
			tempIndex++;
		}

		std::cout << temp << "\n";
	}
}