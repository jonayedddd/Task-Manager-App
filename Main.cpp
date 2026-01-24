// NOTE: This project is currently in progress.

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
    bool testMode = false;
    
    if (testMode == true)
    {
        //Task t1("Hello", LOW, false);
        //Task t2("Refactor listTask", MEDIUM, false);
        //Task t3("Test Everything", HIGH, false);
        TaskManager taskManager;
        //std::cout << t1.getIsComplete();
        //taskManager.addTask(t1);
        //taskManager.addTask(t2);
        //taskManager.addTask(t3);
        //t1.setIsComplete(true);
        //taskManager.addTask(t1);
        //taskManager.listTasks();
        ///std::cout << t1.getIsComplete();
        //taskManager.listTasks();
        //taskManager.deleteTask(0);
        taskManager.readTasksFromFile();
        taskManager.listTasks();
        //taskManager.saveTasksToFile();
    }
    else
    {
        TaskManager taskManager;
        Task task("default task", LOW, false);
        bool exitProgram = false;
        size_t menueOptionSelected = 0;

        taskManager.readTasksFromFile();
        taskManager.listTasks();
        
        while (not exitProgram)
        {
            std::cout << "Task Manager Menu\n";
            std::cout << "1: Add Task\n";
            std::cout << "2: Delete specific task\n";
            std::cout << "3: Delete all tasks\n";
            std::cout << "4: List Tasks\n";
            std::cout << "5: Exit Task Manager\n\n";

            std::cout << "Please select an option: ";
            std::cin >> menueOptionSelected;
            std::cout << "\n";
            while ((menueOptionSelected < 1) or (menueOptionSelected > 5))
            {
                std::cout << "Invalid Option.. Try Again: ";
                std::cin >> menueOptionSelected;
                std::cout << "\n";
            }

            switch (menueOptionSelected)
            {
            case 1: //Add Task

                break;
            case 2: //Delete specific task
                break;
            case 3: //Delete all tasks
                break;
            case 4: //List Tasks
                break;
            case 5: //exit
                exitProgram = true;
                break;
            }
        }

    }

    return 0;
}

