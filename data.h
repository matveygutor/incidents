#pragma once
#ifndef DATA_H
#define DATA_H

// Ограничения на длину строковых полей (с учетом нуль-терминатора '\0')
const int ROOM_LEN = 16;
const int SUBJECT_LEN = 64;
const int DESC_LEN = 128;
const int FILENAME_LEN = 128;

// Тип инцидента
enum IncidentType {
    INCIDENT_TECHNICAL = 1, // Технический сбой (оборудование)
    INCIDENT_SOFTWARE = 2   // Программный сбой (корпоративное ПО)
};

// Приоритет срочности
enum Priority {
    PRIORITY_LOW = 1,      // Низкий
    PRIORITY_MEDIUM = 2,   // Средний
    PRIORITY_CRITICAL = 3  // Критический
};

// Идентификаторы всех 9 полей структуры Incident (для сортировки и фильтрации)
enum IncidentField {
    FIELD_ID = 1,
    FIELD_ROOM = 2,
    FIELD_TYPE = 3,
    FIELD_SUBJECT = 4,
    FIELD_DESCRIPTION = 5,
    FIELD_PRIORITY = 6,
    FIELD_CREATED_AT = 7,
    FIELD_IS_RESOLVED = 8,
    FIELD_RESOLVED_AT = 9
};

// Структура календарной даты
struct Date {
    int day;
    int month;
    int year;
};

// Основная запись базы данных «Инцидент»
struct Incident {
    int id;                         // Уникальный идентификатор
    char room[ROOM_LEN];            // Номер кабинета
    IncidentType type;              // Тип инцидента
    char subject[SUBJECT_LEN];      // Устройство или наименование ПО
    char description[DESC_LEN];     // Описание проблемы
    Priority priority;              // Приоритет срочности
    Date createdAt;                 // Дата выявления
    bool isResolved;                // Статус решения (true - решен)
    Date resolvedAt;                // Дата решения (0.0.0, если не решен)
};

// Узел двусвязного списка для хранения БД в оперативной памяти
struct Node {
    Incident data;
    Node* prev;
    Node* next;
};

// Узел односвязного списка для аналитики аномальных зон
struct ZoneStat {
    char room[ROOM_LEN];
    int totalCount;
    int techCount;
    int softCount;
    ZoneStat* next;
};

// Статистика SLA (среднее время решения) по приоритетам
struct SlaReport {
    int resolvedTotal;
    int resolvedCritical;
    int resolvedMedium;
    int resolvedLow;

    double avgDaysCritical;
    double avgDaysMedium;
    double avgDaysLow;

    int overdueCritical; // Кол-во критических сбоев, решавшихся > 1 дня
};

// Узел списка для рейтинга проблемных устройств и ПО (группировка по subject)
struct SubjectStat {
    char subject[SUBJECT_LEN];
    IncidentType type;
    int count;
    SubjectStat* next;
};

#endif // DATA_H