#pragma once
#include <string>

enum Priority {
	LOW, MEDIUM, HIGH
};


class Task
{
private:
	std::string mTitle;
	bool mIsComplete;
	Priority mPriority;

public:
	Task(std::string pTitle, Priority pPriority, bool pIsComplete);

	std::string getTitle() const;
	bool getIsComplete() const;
	Priority getPriority() const;

	void setIsComplete(bool pIsComplete);
	void setPriority(Priority pPriority);
	void setTitle(std::string pTitle);
};