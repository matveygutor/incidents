#define _CRT_SECURE_NO_WARNINGS
#include "console_io.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <ctime>
#include <cstdlib>

static Date getCurrentSystemDate() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    Date today;
    today.day = local->tm_mday;
    today.month = local->tm_mon + 1;
    today.year = local->tm_year + 1900;
    return today;
}

static void trimSpaces(char* str) {
    int len = (int)std::strlen(str);
    int start = 0;
    while (start < len && std::isspace((unsigned char)str[start])) {
        start++;
    }
    int end = len - 1;
    while (end >= start && std::isspace((unsigned char)str[end])) {
        end--;
    }
    int newLen = (end >= start) ? (end - start + 1) : 0;
    for (int i = 0; i < newLen; ++i) {
        str[i] = str[start + i];
    }
    str[newLen] = '\0';
}

static bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static bool isValidCalendarDate(int d, int m, int y) {
    if (y < 2000 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (isLeapYear(y)) daysInMonth[2] = 29;
    return d >= 1 && d <= daysInMonth[m];
}

static int compareDatesLocal(const Date& a, const Date& b) {
    if (a.year != b.year) return (a.year < b.year) ? -1 : 1;
    if (a.month != b.month) return (a.month < b.month) ? -1 : 1;
    if (a.day != b.day) return (a.day < b.day) ? -1 : 1;
    return 0;
}

static bool hasForbiddenChars(const char* str, bool isRoomFormat) {
    for (int i = 0; str[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)str[i];
        if (ch < 32 || ch == '|' || ch == ';' || ch == '<' || ch == '>') {
            return true;
        }
        if (isRoomFormat) {
            bool isAlphaNum = std::isalnum(ch) || (ch >= 128);
            if (!isAlphaNum && ch != '-') {
                return true;
            }
        }
    }
    return false;
}

static void formatDateStr(const Date& d, char* buf) {
    if (d.year == 0 && d.month == 0 && d.day == 0) {
        std::strcpy(buf, "   -   ");
        return;
    }
    buf[0] = '0' + (d.day / 10);
    buf[1] = '0' + (d.day % 10);
    buf[2] = '.';
    buf[3] = '0' + (d.month / 10);
    buf[4] = '0' + (d.month % 10);
    buf[5] = '.';
    int y = d.year;
    buf[9] = '0' + (y % 10); y /= 10;
    buf[8] = '0' + (y % 10); y /= 10;
    buf[7] = '0' + (y % 10); y /= 10;
    buf[6] = '0' + (y % 10);
    buf[10] = '\0';
}

static void printTruncated(const char* str, int width) {
    int len = (int)std::strlen(str);
    if (len <= width) {
        std::cout << std::left << std::setw(width) << str;
    }
    else {
        for (int i = 0; i < width - 3; ++i) {
            std::cout << str[i];
        }
        std::cout << "...";
    }
}

void printMessage(const char* text) {
    std::cout << text << "\n";
}

void printError(const char* text) {
    std::cout << "[ОШИБКА] " << text << "\n";
}

void printSuccess(const char* text) {
    std::cout << "[УСПЕХ] " << text << "\n";
}

void waitForEnter() {
    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.ignore(10000, '\n');
}

void showMainMenu(const char* currentFile, bool hasUnsavedChanges) {
    std::cout << "\n==========================================================\n";
    std::cout << "          СИСТЕМА УЧЕТА ИНЦИДЕНТОВ ОРГАНИЗАЦИИ\n";
    std::cout << "==========================================================\n";
    std::cout << " Активный файл: " << (currentFile[0] != '\0' ? currentFile : "<не выбран>");
    if (hasUnsavedChanges) std::cout << " [есть несохраненные изменения!]";
    std::cout << "\n----------------------------------------------------------\n";
    std::cout << " 1. Просмотр всех записей (таблица)\n";
    std::cout << " 2. Добавить новый инцидент\n";
    std::cout << " 3. Редактировать запись (по № п/п)\n";
    std::cout << " 4. Удалить запись (по № п/п)\n";
    std::cout << " 5. Сортировка записей (по любому полю)\n";
    std::cout << " 6. Фильтрация записей (по любому полю)\n";
    std::cout << " 7. АНАЛИТИКА: Выявление аномальных зон за период\n";
    std::cout << " 8. АНАЛИТИКА: SLA-отчет и рейтинг ненадежных активов\n";
    std::cout << " 9. Работа с файлом базы данных\n";
    std::cout << " 0. Выход из программы\n";
    std::cout << "==========================================================\n";
}

void showFileMenu() {
    std::cout << "\n--- УПРАВЛЕНИЕ ФАЙЛОМ БАЗЫ ДАННЫХ ---\n";
    std::cout << " 1. Создать новый файл БД\n";
    std::cout << " 2. Сохранить текущие данные в файл\n";
    std::cout << " 3. Загрузить данные из файла\n";
    std::cout << " 4. Удалить файл БД с диска\n";
    std::cout << " 0. Вернуться в главное меню\n";
}

void showFieldSelectionMenu(const char* actionTitle) {
    std::cout << "\n--- " << actionTitle << " ---\n";
    std::cout << " 1. ID инцидента\n";
    std::cout << " 2. Номер кабинета\n";
    std::cout << " 3. Тип инцидента (Технический / Программный)\n";
    std::cout << " 4. Субъект (Устройство / ПО)\n";
    std::cout << " 5. Описание проблемы\n";
    std::cout << " 6. Приоритет срочности\n";
    std::cout << " 7. Дата выявления\n";
    std::cout << " 8. Статус решения\n";
    std::cout << " 9. Дата решения\n";
    std::cout << " 0. Отмена (вернуться в меню)\n";
}

bool inputIntRange(const char* prompt, int minVal, int maxVal, int& outValue, bool allowCancel) {
    char buffer[64];
    while (true) {
        std::cout << prompt;
        if (allowCancel) std::cout << " (0 - отмена)";
        std::cout << ": ";

        std::cin.getline(buffer, sizeof(buffer));
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            printError("Слишком длинный ввод. Попробуйте снова.");
            continue;
        }

        trimSpaces(buffer);
        if (buffer[0] == '\0') {
            printError("Ввод не может быть пустым.");
            continue;
        }

        if (allowCancel && std::strcmp(buffer, "0") == 0) {
            return false;
        }

        int startIdx = (buffer[0] == '-') ? 1 : 0;
        if (buffer[startIdx] == '\0') {
            printError("Введите корректное целое число.");
            continue;
        }

        bool isDigits = true;
        for (int i = startIdx; buffer[i] != '\0'; ++i) {
            if (!std::isdigit((unsigned char)buffer[i])) {
                isDigits = false;
                break;
            }
        }

        if (!isDigits) {
            printError("Некорректный формат числа (обнаружены посторонние символы).");
            continue;
        }

        long val = std::strtol(buffer, nullptr, 10);
        if (val < minVal || val > maxVal) {
            std::cout << "[ОШИБКА] Значение должно быть в диапазоне от "
                << minVal << " до " << maxVal << ".\n";
            continue;
        }

        outValue = (int)val;
        return true;
    }
}

bool inputString(const char* prompt, char* buffer, int maxLen, bool isRoomFormat, bool allowCancel) {
    char temp[256];
    while (true) {
        std::cout << prompt << " [макс. " << (maxLen - 1) << " симв.]";
        if (allowCancel) std::cout << " (0 - отмена)";
        std::cout << ": ";

        std::cin.getline(temp, sizeof(temp));
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            printError("Превышен размер буфера ввода.");
            continue;
        }

        trimSpaces(temp);
        if (temp[0] == '\0') {
            printError("Строка не может быть пустой.");
            continue;
        }

        if (allowCancel && std::strcmp(temp, "0") == 0) {
            return false;
        }

        if ((int)std::strlen(temp) >= maxLen) {
            std::cout << "[ОШИБКА] Превышена максимальная длина (" << (maxLen - 1) << " символов).\n";
            continue;
        }

        if (hasForbiddenChars(temp, isRoomFormat)) {
            if (isRoomFormat) {
                printError("Для номера кабинета разрешены только буквы, цифры и дефис '-'.");
            }
            else {
                printError("Строка содержит запрещенные спецсимволы (|, ;, <, >).");
            }
            continue;
        }

        std::strncpy(buffer, temp, maxLen - 1);
        buffer[maxLen - 1] = '\0';
        return true;
    }
}

bool inputDate(const char* prompt, Date& outDate, bool allowCancel) {
    char buffer[32];
    while (true) {
        std::cout << prompt << " [формат ДД.ММ.ГГГГ]";
        if (allowCancel) std::cout << " (0 - отмена)";
        std::cout << ": ";

        std::cin.getline(buffer, sizeof(buffer));
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            printError("Некорректный ввод даты.");
            continue;
        }

        trimSpaces(buffer);
        if (allowCancel && std::strcmp(buffer, "0") == 0) {
            return false;
        }

        if (std::strlen(buffer) != 10 || buffer[2] != '.' || buffer[5] != '.') {
            printError("Неверный формат. Используйте строго ДД.ММ.ГГГГ (например, 15.05.2026).");
            continue;
        }

        bool digitsOk = true;
        for (int i = 0; i < 10; ++i) {
            if (i == 2 || i == 5) continue;
            if (!std::isdigit((unsigned char)buffer[i])) {
                digitsOk = false;
                break;
            }
        }

        if (!digitsOk) {
            printError("Дата должна содержать только цифры и точки.");
            continue;
        }

        int d = (buffer[0] - '0') * 10 + (buffer[1] - '0');
        int m = (buffer[3] - '0') * 10 + (buffer[4] - '0');
        int y = (buffer[6] - '0') * 1000 + (buffer[7] - '0') * 100 +
            (buffer[8] - '0') * 10 + (buffer[9] - '0');

        if (!isValidCalendarDate(d, m, y)) {
            printError("Указана несуществующая календарная дата (год 2000-2100).");
            continue;
        }

        Date entered = { d, m, y };
        Date today = getCurrentSystemDate();
        if (compareDatesLocal(entered, today) > 0) {
            printError("Дата не может быть больше текущей даты!");
            continue;
        }

        outDate = entered;
        return true;

        outDate.day = d;
        outDate.month = m;
        outDate.year = y;
        return true;
    }
}

bool inputConfirmation(const char* prompt) {
    int choice = 0;
    if (!inputIntRange(prompt, 1, 2, choice, false)) {
        return false;
    }
    return choice == 1;
}
// --- Ввод сущностей ---

bool inputNewIncident(Incident& outIncident, int assignedId) {
    std::cout << "\n--- ДОБАВЛЕНИЕ НОВОГО ИНЦИДЕНТА (ID: " << assignedId << ") ---\n";
    outIncident.id = assignedId;

    if (!inputString("Введите номер кабинета (например, 304-А)", outIncident.room, ROOM_LEN, true)) return false;

    int typeVal = 0;
    if (!inputIntRange("Тип инцидента (1 - Технический, 2 - Программный)", 1, 2, typeVal)) return false;
    outIncident.type = (IncidentType)typeVal;

    const char* subjPrompt = (outIncident.type == INCIDENT_TECHNICAL)
        ? "Введите ID/инвентарный номер устройства"
        : "Введите наименование корпоративного ПО";
    if (!inputString(subjPrompt, outIncident.subject, SUBJECT_LEN, false)) return false;

    if (!inputString("Введите описание проблемы", outIncident.description, DESC_LEN, false)) return false;

    int prioVal = 0;
    if (!inputIntRange("Приоритет (1 - Низкий, 2 - Средний, 3 - Критический)", 1, 3, prioVal)) return false;
    outIncident.priority = (Priority)prioVal;

    if (!inputDate("Дата выявления инцидента", outIncident.createdAt)) return false;

    // Новый инцидент всегда создается в статусе «В работе»
    outIncident.isResolved = false;
    outIncident.resolvedAt = { 0, 0, 0 };

    return true;
}

bool inputEditIncident(Incident& incident) {
    showFieldSelectionMenu("ВЫБЕРИТЕ ПОЛЕ ДЛЯ РЕДАКТИРОВАНИЯ");
    int fieldChoice = 0;
    if (!inputIntRange("Ваш выбор", 1, 9, fieldChoice, true)) return false;

    switch ((IncidentField)fieldChoice) {
    case FIELD_ID:
        printError("Поле ID генерируется автоматически и не подлежит изменению.");
        return false;
    case FIELD_ROOM:
        return inputString("Новый номер кабинета", incident.room, ROOM_LEN, true);
    case FIELD_TYPE: {
        int val = 0;
        if (!inputIntRange("Новый тип (1 - Технический, 2 - Программный)", 1, 2, val)) return false;
        incident.type = (IncidentType)val;
        return true;
    }
    case FIELD_SUBJECT:
        return inputString("Новый субъект (Устройство / ПО)", incident.subject, SUBJECT_LEN, false);
    case FIELD_DESCRIPTION:
        return inputString("Новое описание проблемы", incident.description, DESC_LEN, false);
    case FIELD_PRIORITY: {
        int val = 0;
        if (!inputIntRange("Новый приоритет (1 - Низкий, 2 - Средний, 3 - Критический)", 1, 3, val)) return false;
        incident.priority = (Priority)val;
        return true;
    }
    case FIELD_CREATED_AT: {
        Date newCreated;
        if (!inputDate("Новая дата выявления", newCreated)) return false;
        if (incident.isResolved && compareDatesLocal(incident.resolvedAt, newCreated) < 0) {
            printError("Новая дата выявления позже текущей даты решения! Сначала измените статус или дату решения.");
            return false;
        }
        incident.createdAt = newCreated;
        return true;
    }
    case FIELD_IS_RESOLVED: {
        int val = 0;
        if (!inputIntRange("Новый статус (1 - В работе, 2 - Решен)", 1, 2, val)) return false;
        if (val == 2) {
            Date resDate;
            while (true) {
                if (!inputDate("Введите дату решения", resDate)) return false;
                if (compareDatesLocal(resDate, incident.createdAt) < 0) {
                    printError("Дата решения не может быть раньше даты выявления!");
                }
                else {
                    break;
                }
            }
            incident.isResolved = true;
            incident.resolvedAt = resDate;
        }
        else {
            incident.isResolved = false;
            incident.resolvedAt = { 0, 0, 0 };
        }
        return true;
    }
    case FIELD_RESOLVED_AT: {
        if (!incident.isResolved) {
            printError("Нельзя задать дату решения для нерешенного инцидента. Измените статус.");
            return false;
        }
        Date resDate;
        while (true) {
            if (!inputDate("Новая дата решения", resDate)) return false;
            if (compareDatesLocal(resDate, incident.createdAt) < 0) {
                printError("Дата решения не может быть раньше даты выявления!");
            }
            else {
                break;
            }
        }
        incident.resolvedAt = resDate;
        return true;
    }
    }
    return false;
}

bool inputFilterCriteria(IncidentField field, Incident& outCriteria) {
    std::memset(&outCriteria, 0, sizeof(Incident));
    switch (field) {
    case FIELD_ID:
        return inputIntRange("Введите ID для поиска", 1, 1000000, outCriteria.id);
    case FIELD_ROOM:
        return inputString("Введите кабинет (или часть номера)", outCriteria.room, ROOM_LEN, true);
    case FIELD_TYPE: {
        int val = 0;
        if (!inputIntRange("Тип (1 - Технический, 2 - Программный)", 1, 2, val)) return false;
        outCriteria.type = (IncidentType)val;
        return true;
    }
    case FIELD_SUBJECT:
        return inputString("Введите субъект или подстроку", outCriteria.subject, SUBJECT_LEN, false);
    case FIELD_DESCRIPTION:
        return inputString("Введите ключевое слово из описания", outCriteria.description, DESC_LEN, false);
    case FIELD_PRIORITY: {
        int val = 0;
        if (!inputIntRange("Приоритет (1 - Низкий, 2 - Средний, 3 - Критический)", 1, 3, val)) return false;
        outCriteria.priority = (Priority)val;
        return true;
    }
    case FIELD_CREATED_AT:
        return inputDate("Введите точную дату выявления", outCriteria.createdAt);
    case FIELD_IS_RESOLVED: {
        int val = 0;
        if (!inputIntRange("Статус (1 - В работе, 2 - Решен)", 1, 2, val)) return false;
        outCriteria.isResolved = (val == 2);
        return true;
    }
    case FIELD_RESOLVED_AT:
        return inputDate("Введите точную дату решения", outCriteria.resolvedAt);
    }
    return false;
}

// --- Табличный вывод ---

void printIncidentsTable(Node* head) {
    if (head == nullptr) {
        printMessage("\n[База данных пуста. Записей для отображения нет.]");
        return;
    }

    const char* line = "+-----+------+----------+-------+--------------------+--------------------------+----------+------------+----------+------------+";
    std::cout << "\n" << line << "\n";
    std::cout << "| №   | ID   | Кабинет  | Тип   | Субъект            | Описание                 | Приорит. | Выявлен    | Статус   | Решен      |\n";
    std::cout << line << "\n";

    Node* current = head;
    int rowNum = 1;
    char dateBuf1[16];
    char dateBuf2[16];

    while (current != nullptr) {
        const Incident& inc = current->data;
        formatDateStr(inc.createdAt, dateBuf1);
        formatDateStr(inc.resolvedAt, dateBuf2);

        const char* typeStr = (inc.type == INCIDENT_TECHNICAL) ? "Техн." : "Прогр";
        const char* prioStr = (inc.priority == PRIORITY_LOW) ? "Низкий" :
            (inc.priority == PRIORITY_MEDIUM) ? "Средн." : "КРИТ. ";
        const char* statStr = inc.isResolved ? "Решен   " : "В работе";

        std::cout << "| " << std::left << std::setw(3) << rowNum++ << " "
            << "| " << std::left << std::setw(4) << inc.id << " "
            << "| ";
        printTruncated(inc.room, 8);
        std::cout << " | " << std::left << std::setw(5) << typeStr << " | ";
        printTruncated(inc.subject, 18);
        std::cout << " | ";
        printTruncated(inc.description, 24);
        std::cout << " | " << std::left << std::setw(8) << prioStr << " "
            << "| " << std::left << std::setw(10) << dateBuf1 << " "
            << "| " << statStr << " "
            << "| " << std::left << std::setw(10) << dateBuf2 << " |\n";

        current = current->next;
    }
    std::cout << line << "\n";
}

void printZoneStatsTable(ZoneStat* head, const Date& start, const Date& end) {
    char d1[16];
    char d2[16];
    formatDateStr(start, d1);
    formatDateStr(end, d2);

    std::cout << "\n=== РЕЙТИНГ АНОМАЛЬНЫХ ЗОН ЗА ПЕРИОД (" << d1 << " - " << d2 << ") ===\n";
    if (head == nullptr) {
        printMessage("За указанный период решенных инцидентов не найдено.");
        return;
    }

    const char* line = "+-------+------------+---------------+---------------+---------------+";
    std::cout << line << "\n";
    std::cout << "| Место | Кабинет    | Всего сбоев   | Технических   | Программных   |\n";
    std::cout << line << "\n";

    ZoneStat* current = head;
    int rank = 1;
    while (current != nullptr) {
        std::cout << "| " << std::left << std::setw(5) << rank << " "
            << "| " << std::left << std::setw(10) << current->room << " "
            << "| " << std::left << std::setw(13) << current->totalCount << " "
            << "| " << std::left << std::setw(13) << current->techCount << " "
            << "| " << std::left << std::setw(13) << current->softCount << " |\n";
        current = current->next;
        rank++;
    }
    std::cout << line << "\n";
    std::cout << ">>> Наиболее аномальная зона: кабинет [" << head->room
        << "] (зафиксировано сбоев: " << head->totalCount << ")\n";
}

void printSlaAndSubjectsReport(const SlaReport& sla, SubjectStat* topSubjects) {
    std::cout << "\n==========================================================\n";
    std::cout << "       ОТЧЕТ ОБ ЭФФЕКТИВНОСТИ УСТРАНЕНИЯ СБОЕВ (SLA)\n";
    std::cout << "==========================================================\n";
    std::cout << " Всего закрытых (решенных) заявок: " << sla.resolvedTotal << "\n";
    std::cout << std::fixed << std::setprecision(1);

    std::cout << " * Критический приоритет (" << sla.resolvedCritical << " шт.): ср. время = "
        << sla.avgDaysCritical << " дн. (просрочено > 1 дн.: " << sla.overdueCritical << ")\n";
    std::cout << " * Средний приоритет     (" << sla.resolvedMedium << " шт.): ср. время = "
        << sla.avgDaysMedium << " дн.\n";
    std::cout << " * Низкий приоритет      (" << sla.resolvedLow << " шт.): ср. время = "
        << sla.avgDaysLow << " дн.\n";

    std::cout << "\n--- ТОП-5 САМЫХ НЕНАДЕЖНЫХ УСТРОЙСТВ И ПРОГРАММ ---\n";
    if (topSubjects == nullptr) {
        printMessage("Нет данных для построения рейтинга.");
        return;
    }

    const char* line = "+-------+---------+--------------------------+-------------+";
    std::cout << line << "\n";
    std::cout << "| Место | Тип     | Субъект (Устройство/ПО)  | Кол-во сбоев|\n";
    std::cout << line << "\n";

    SubjectStat* cur = topSubjects;
    int rank = 1;
    while (cur != nullptr && rank <= 5) {
        const char* tStr = (cur->type == INCIDENT_TECHNICAL) ? "Техн." : "Прогр";
        std::cout << "| " << std::left << std::setw(5) << rank << " "
            << "| " << std::left << std::setw(7) << tStr << " | ";
        printTruncated(cur->subject, 24);
        std::cout << " | " << std::left << std::setw(11) << cur->count << " |\n";
        cur = cur->next;
        rank++;
    }
    std::cout << line << "\n";
}