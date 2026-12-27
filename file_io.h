#pragma once
#ifndef FILE_IO_H
#define FILE_IO_H

#include "data.h"

// Проверка существования файла
bool fileExists(const char* filename);

// Создание нового пустого файла БД (перезаписывает, если существовал)
bool createDatabaseFile(const char* filename);

// Удаление файла БД с диска
bool deleteDatabaseFile(const char* filename);

// Поэлементная запись двусвязного списка в бинарный файл
bool saveToFile(const char* filename, Node* head);

// Поэлементная загрузка двусвязного списка из бинарного файла
bool loadFromFile(const char* filename, Node*& head, Node*& tail);

#endif // FILE_IO_H