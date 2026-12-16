
#include <iostream>
#include <memory>
#include <clocale>
#include <windows.h>

#include "repositories/FileContactRepository.h"
#include "services/ContactService.h"
#include "console/ConsoleInterface.h"

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::setlocale(LC_ALL, ".UTF8");

    try
    {
        std::shared_ptr<IContactRepository> repository =
            std::make_shared<FileContactRepository>(
                "data/contacts.dat"
            );

        ContactService service(repository);
        ConsoleInterface console(service);

        console.run();
        char currentPath[MAX_PATH];

        GetCurrentDirectoryA(MAX_PATH, currentPath);

        std::cout << "Текущая рабочая папка: "
                  << currentPath << std::endl;
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Критическая ошибка: "
                  << exception.what() << '\n';

        return 1;
    }

    return 0;
}

