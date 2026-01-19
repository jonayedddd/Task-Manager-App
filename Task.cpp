#include <iostream>
#include "Task.h"


Task::Task(std::string pTitle, Priority pPriority, bool pIsComplete)
	: mTitle(pTitle), mPriority(pPriority), mIsComplete(pIsComplete)
{
}

std::string Task::getTitle() const
{
	return mTitle;
}

bool Task::getIsComplete() const
{
	return mIsComplete;
}

Priority Task::getPriority() const
{
	return mPriority;
}

void Task::setIsComplete(bool pIsComplete)
{
	mIsComplete = pIsComplete;
}

void Task::setPriority(Priority pPriority)
{
	mPriority = pPriority;
}

void Task::setTitle(std::string pTitle)
{
	mTitle = pTitle;
}


