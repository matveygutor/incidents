#include "application.h"
#include "command_processor.h"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

static void setupConsoleEncoding() {
#ifdef _WIN32
    // Настройка кодировки Windows-1251 для корректного ввода и вывода кириллицы в консоли
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
}

void runApplication() {
    setupConsoleEncoding();

    DatabaseContext context;
    initDatabaseContext(context);

    bool isRunning = true;
    while (isRunning) {
        isRunning = processMainMenuIteration(context);
    }

    // Гарантированное поэлементное освобождение всей динамической памяти перед выходом
    destroyDatabaseContext(context);
    std::cout << "\nРабота программы завершена. Память успешно освобождена.\n";
}