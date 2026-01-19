// Task Manager App.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Task.h"
#include "Task Manager.h"


//Testing Functions
void testPrintTask(Task t1)
{
    std::cout << "Title: " << t1.getTitle() << "\n";
    std::cout << "Priority: " << t1.getPriority() << "\n";
    std::cout << "IsComplete " << t1.getIsComplete() << "\n";
}



int main()
{
    bool testMode = true;
    
    if (testMode == true)
    {
        Task t1("Hello", LOW, false);
        Task t2("Refactor listTask", MEDIUM, false);
        Task t3("Test Everything", HIGH, false);
        TaskManager taskManager;
        //std::cout << t1.getIsComplete();
        taskManager.addTask(t1);
        taskManager.addTask(t2);
        taskManager.addTask(t3);
        t1.setIsComplete(true);
        taskManager.addTask(t1);
        taskManager.listTasks();
        ///std::cout << t1.getIsComplete();
        //taskManager.listTasks();
        taskManager.deleteTask(0);
        taskManager.listTasks();

    }
    else
    {

    }

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
