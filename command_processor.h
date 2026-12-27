#pragma once
#ifndef COMMAND_PROCESSOR_H
#define COMMAND_PROCESSOR_H

#include "data.h"

// Состояние базы данных в оперативной памяти
struct DatabaseContext {
    Node* head;
    Node* tail;
    char currentFile[FILENAME_LEN];
    bool hasUnsavedChanges;
};

// Инициализация и корректное освобождение ресурсов контекста
void initDatabaseContext(DatabaseContext& ctx);
void destroyDatabaseContext(DatabaseContext& ctx);

// Обработка одной итерации главного меню (возвращает false при команде выхода)
bool processMainMenuIteration(DatabaseContext& ctx);

#endif // COMMAND_PROCESSOR_H