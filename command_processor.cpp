#define _CRT_SECURE_NO_WARNINGS
#include "command_processor.h"
#include "console_io.h"
#include "algorithms.h"
#include "file_io.h"
#include <cstring>

void initDatabaseContext(DatabaseContext& ctx) {
    ctx.head = nullptr;
    ctx.tail = nullptr;
    ctx.currentFile[0] = '\0';
    ctx.hasUnsavedChanges = false;
}

void destroyDatabaseContext(DatabaseContext& ctx) {
    clearList(ctx.head, ctx.tail);
    ctx.currentFile[0] = '\0';
    ctx.hasUnsavedChanges = false;
}

// --- Обработчики отдельных команд ---

static void handleViewAll(const DatabaseContext& ctx) {
    printIncidentsTable(ctx.head);
}

static void handleAddIncident(DatabaseContext& ctx) {
    Incident newItem;
    int nextId = generateNextId(ctx.head);
    if (inputNewIncident(newItem, nextId)) {
        appendNode(ctx.head, ctx.tail, newItem);
        ctx.hasUnsavedChanges = true;
        printSuccess("Инцидент успешно добавлен в базу данных.");
    }
    else {
        printMessage("Добавление отменено.");
    }
}

static void handleEditIncident(DatabaseContext& ctx) {
    int total = getListSize(ctx.head);
    if (total == 0) {
        printError("База данных пуста. Редактировать нечего.");
        return;
    }

    printIncidentsTable(ctx.head);
    int index = 0;
    if (!inputIntRange("Введите № п/п записи для редактирования", 1, total, index, true)) {
        printMessage("Редактирование отменено.");
        return;
    }

    Node* target = getNodeAt(ctx.head, index);
    if (target != nullptr) {
        if (inputEditIncident(target->data)) {
            ctx.hasUnsavedChanges = true;
            printSuccess("Запись успешно обновлена.");
        }
        else {
            printMessage("Изменения не внесены.");
        }
    }
}

static void handleDeleteIncident(DatabaseContext& ctx) {
    int total = getListSize(ctx.head);
    if (total == 0) {
        printError("База данных пуста. Удалять нечего.");
        return;
    }

    printIncidentsTable(ctx.head);
    int index = 0;
    if (!inputIntRange("Введите № п/п записи для удаления", 1, total, index, true)) {
        printMessage("Удаление отменено.");
        return;
    }

    if (inputConfirmation("Вы уверены, что хотите удалить эту запись? (1 - Да, 2 - Нет)")) {
        if (removeNodeAt(ctx.head, ctx.tail, index)) {
            ctx.hasUnsavedChanges = true;
            printSuccess("Запись удалена из памяти.");
        }
        else {
            printError("Не удалось удалить запись.");
        }
    }
    else {
        printMessage("Удаление отменено.");
    }
}

static void handleSortIncidents(DatabaseContext& ctx) {
    if (getListSize(ctx.head) < 2) {
        printMessage("В списке меньше двух записей — сортировка не требуется.");
        return;
    }

    showFieldSelectionMenu("ВЫБЕРИТЕ ПОЛЕ ДЛЯ СОРТИРОВКИ");
    int fieldVal = 0;
    if (!inputIntRange("Ваш выбор", 1, 9, fieldVal, true)) {
        printMessage("Сортировка отменена.");
        return;
    }

    int dirVal = 0;
    if (!inputIntRange("Направление (1 - По возрастанию, 2 - По убыванию)", 1, 2, dirVal, true)) {
        printMessage("Сортировка отменена.");
        return;
    }

    sortIncidents(ctx.head, ctx.tail, (IncidentField)fieldVal, dirVal == 1);
    ctx.hasUnsavedChanges = true;
    printSuccess("База данных отсортирована (Merge Sort).");
    printIncidentsTable(ctx.head);
}

static void handleFilterIncidents(const DatabaseContext& ctx) {
    if (ctx.head == nullptr) {
        printError("База данных пуста.");
        return;
    }

    showFieldSelectionMenu("ВЫБЕРИТЕ ПОЛЕ ДЛЯ ФИЛЬТРАЦИИ");
    int fieldVal = 0;
    if (!inputIntRange("Ваш выбор", 1, 9, fieldVal, true)) {
        printMessage("Фильтрация отменена.");
        return;
    }

    Incident criteria;
    IncidentField field = (IncidentField)fieldVal;
    if (!inputFilterCriteria(field, criteria)) {
        printMessage("Фильтрация отменена.");
        return;
    }

    Node* filteredHead = nullptr;
    Node* filteredTail = nullptr;
    filterIncidents(ctx.head, filteredHead, filteredTail, field, criteria);

    printMessage("\n--- РЕЗУЛЬТАТЫ ФИЛЬТРАЦИИ ---");
    printIncidentsTable(filteredHead);

    // Обязательная поэлементная очистка временного списка
    clearList(filteredHead, filteredTail);
}

static void handleAnomalousZones(const DatabaseContext& ctx) {
    if (ctx.head == nullptr) {
        printError("База данных пуста. Нет данных для анализа.");
        return;
    }

    printMessage("\n--- АНАЛИЗ АНОМАЛЬНЫХ ЗОН ОРГАНИЗАЦИИ ---");
    Date startDate, endDate;
    if (!inputDate("Введите начальную дату периода", startDate, true)) {
        printMessage("Анализ отменен.");
        return;
    }
    if (!inputDate("Введите конечную дату периода", endDate, true)) {
        printMessage("Анализ отменен.");
        return;
    }

    if (compareDates(endDate, startDate) < 0) {
        printError("Конечная дата периода не может быть раньше начальной!");
        return;
    }

    ZoneStat* stats = analyzeAnomalousZones(ctx.head, startDate, endDate);
    printZoneStatsTable(stats, startDate, endDate);

    // Поэлементное освобождение памяти под статистику
    clearZoneStats(stats);
}

static void handleFileOperations(DatabaseContext& ctx) {
    while (true) {
        showFileMenu();
        int choice = 0;
        if (!inputIntRange("Выберите действие с файлом", 1, 4, choice, true)) {
            return; // Возврат по 0
        }

        if (choice == 1) { // Создать файл
            if (ctx.hasUnsavedChanges && ctx.head != nullptr) {
                if (!inputConfirmation("Есть несохраненные данные! Продолжить и очистить текущий список? (1 - Да, 2 - Нет)")) {
                    continue;
                }
            }
            char fileName[FILENAME_LEN];
            if (!inputString("Введите имя нового файла БД (например, db.bin)", fileName, FILENAME_LEN, false, true)) {
                continue;
            }
            if (fileExists(fileName)) {
                if (!inputConfirmation("Файл уже существует. Перезаписать его? (1 - Да, 2 - Нет)")) {
                    continue;
                }
            }
            if (createDatabaseFile(fileName)) {
                clearList(ctx.head, ctx.tail);
                std::strncpy(ctx.currentFile, fileName, FILENAME_LEN - 1);
                ctx.currentFile[FILENAME_LEN - 1] = '\0';
                ctx.hasUnsavedChanges = false;
                printSuccess("Новый пустой файл базы данных создан и подключен.");
            }
            else {
                printError("Не удалось создать файл на диске.");
            }
        }
        else if (choice == 2) { // Сохранить в файл
            char targetFile[FILENAME_LEN];
            if (ctx.currentFile[0] != '\0') {
                std::strncpy(targetFile, ctx.currentFile, FILENAME_LEN - 1);
                targetFile[FILENAME_LEN - 1] = '\0';
            }
            else {
                if (!inputString("Введите имя файла для сохранения (например, db.bin)", targetFile, FILENAME_LEN, false, true)) {
                    continue;
                }
            }

            if (saveToFile(targetFile, ctx.head)) {
                std::strncpy(ctx.currentFile, targetFile, FILENAME_LEN - 1);
                ctx.currentFile[FILENAME_LEN - 1] = '\0';
                ctx.hasUnsavedChanges = false;
                printSuccess("Данные поэлементно сохранены в файл.");
            }
            else {
                printError("Ошибка записи в файл.");
            }
        }
        else if (choice == 3) { // Загрузить из файла
            if (ctx.hasUnsavedChanges && ctx.head != nullptr) {
                if (!inputConfirmation("Есть несохраненные изменения! Загрузить файл и потерять их? (1 - Да, 2 - Нет)")) {
                    continue;
                }
            }
            char fileName[FILENAME_LEN];
            if (!inputString("Введите имя файла для загрузки", fileName, FILENAME_LEN, false, true)) {
                continue;
            }
            if (!fileExists(fileName)) {
                printError("Указанный файл не найден.");
                continue;
            }
            if (loadFromFile(fileName, ctx.head, ctx.tail)) {
                std::strncpy(ctx.currentFile, fileName, FILENAME_LEN - 1);
                ctx.currentFile[FILENAME_LEN - 1] = '\0';
                ctx.hasUnsavedChanges = false;
                printSuccess("База данных успешно загружена из файла.");
            }
            else {
                printError("Ошибка чтения файла (возможно, файл поврежден).");
            }
        }
        else if (choice == 4) { // Удалить файл
            char fileName[FILENAME_LEN];
            if (!inputString("Введите имя файла для удаления с диска", fileName, FILENAME_LEN, false, true)) {
                continue;
            }
            if (!fileExists(fileName)) {
                printError("Файл не существует.");
                continue;
            }
            if (inputConfirmation("Вы точно хотите безвозвратно удалить файл с диска? (1 - Да, 2 - Нет)")) {
                if (deleteDatabaseFile(fileName)) {
                    if (std::strcmp(ctx.currentFile, fileName) == 0) {
                        ctx.currentFile[0] = '\0';
                    }
                    printSuccess("Файл удален с диска.");
                }
                else {
                    printError("Не удалось удалить файл (возможно, он занят другой программой).");
                }
            }
        }
    }
}

static void handleSlaAndAssetsReport(const DatabaseContext& ctx) {
    if (ctx.head == nullptr) {
        printError("База данных пуста. Нет данных для анализа.");
        return;
    }

    SlaReport sla = calculateSlaReport(ctx.head);
    SubjectStat* topSubjects = analyzeProblematicSubjects(ctx.head);

    printSlaAndSubjectsReport(sla, topSubjects);

    clearSubjectStats(topSubjects);
}

// --- Главный диспетчер меню ---
bool processMainMenuIteration(DatabaseContext& ctx) {
    showMainMenu(ctx.currentFile, ctx.hasUnsavedChanges);
    int choice = 0;
    if (!inputIntRange("Выберите пункт меню", 1, 9, choice, true)) {
        // Ввод 0 — запрос на выход
        if (ctx.hasUnsavedChanges) {
            if (!inputConfirmation("Есть несохраненные изменения! Выйти без сохранения? (1 - Да, 2 - Нет)")) {
                return true;
            }
        }
        return false;
    }

    switch (choice) {
        case 1: handleViewAll(ctx); break;
        case 2: handleAddIncident(ctx); break;
        case 3: handleEditIncident(ctx); break;
        case 4: handleDeleteIncident(ctx); break;
        case 5: handleSortIncidents(ctx); break;
        case 6: handleFilterIncidents(ctx); break;
        case 7: handleAnomalousZones(ctx); break;
        case 8: handleSlaAndAssetsReport(ctx); break;
        case 9: handleFileOperations(ctx); break;
    }
    
    return true;
}