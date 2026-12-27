#pragma once
#ifndef SEED_DATA_H
#define SEED_DATA_H

#include "data.h"
#include <fstream>

inline void createSampleDatabase(const char* filename) {
    Incident samples[] = {
        { 1,  "304-А", INCIDENT_TECHNICAL, "PC-304-01",        "Не включается блок питания",        PRIORITY_CRITICAL, {10, 1, 2026}, true,  {11, 1, 2026} },
        { 2,  "102",   INCIDENT_SOFTWARE,  "1С:Предприятие",   "Ошибка подключения к серверу БД",   PRIORITY_CRITICAL, {12, 1, 2026}, true,  {12, 1, 2026} },
        { 3,  "215-Б", INCIDENT_TECHNICAL, "PRN-HP-215",       "Замятие бумаги в лотке подачи",    PRIORITY_LOW,      {15, 1, 2026}, true,  {16, 1, 2026} },
        { 4,  "304-А", INCIDENT_SOFTWARE,  "MS Office 365",    "Сбой активации корпоративного ПО",  PRIORITY_MEDIUM,   {20, 1, 2026}, true,  {21, 1, 2026} },
        { 5,  "401",   INCIDENT_SOFTWARE,  "КонсультантПлюс",  "Не обновляется правовая база",      PRIORITY_LOW,      {2,  2, 2026}, true,  {4,  2, 2026} },
        { 6,  "304-А", INCIDENT_TECHNICAL, "MON-DELL-04",      "Мерцание экрана, битый кабель",     PRIORITY_MEDIUM,   {10, 2, 2026}, true,  {11, 2, 2026} },
        { 7,  "102",   INCIDENT_SOFTWARE,  "1С:Предприятие",   "Зависание при формировании отчета", PRIORITY_CRITICAL,     {14, 2, 2026}, true,  {15, 2, 2026} },
        { 8,  "105",   INCIDENT_TECHNICAL, "SW-CISCO-105",     "Потеря пакетов на порту 4",         PRIORITY_CRITICAL, {18, 2, 2026}, true,  {18, 2, 2026} },
        { 9,  "215-Б", INCIDENT_TECHNICAL, "PC-215-03",        "Перегрев процессора, шум кулера",   PRIORITY_MEDIUM,   {25, 2, 2026}, true,  {27, 2, 2026} },
        { 10, "304-А", INCIDENT_TECHNICAL, "UPS-APC-304",      "Выход из строя батареи ИБП",        PRIORITY_CRITICAL, {3,  3, 2026}, true,  {5,  3, 2026} },
        { 11, "102",   INCIDENT_TECHNICAL, "SCN-CANON-102",    "Полосы при сканировании",           PRIORITY_LOW,      {11, 3, 2026}, true,  {13, 3, 2026} },
        { 12, "401",   INCIDENT_SOFTWARE,  "КриптоПро CSP",    "Истек срок действия сертификата",   PRIORITY_CRITICAL, {19, 3, 2026}, true,  {19, 3, 2026} },
        { 13, "304-А", INCIDENT_SOFTWARE,  "Kaspersky KES",    "Блокировка сетевого диска",         PRIORITY_MEDIUM,   {2,  4, 2026}, true,  {3,  4, 2026} },
        { 14, "215-Б", INCIDENT_TECHNICAL, "PRN-HP-215",       "Требуется замена тонер-картриджа",  PRIORITY_LOW,      {10, 4, 2026}, true,  {10, 4, 2026} },
        { 15, "105",   INCIDENT_SOFTWARE,  "Браузер Яндекс",   "Не открывается внутренний портал",  PRIORITY_LOW,      {17, 4, 2026}, true,  {18, 4, 2026} },
        { 16, "102",   INCIDENT_SOFTWARE,  "1С:Предприятие",   "Ошибка прав доступа пользователя",  PRIORITY_MEDIUM,   {24, 4, 2026}, true,  {25, 4, 2026} },
        { 17, "304-А", INCIDENT_TECHNICAL, "PC-304-02",        "Отказ сетевой карты Ethernet",      PRIORITY_CRITICAL, {5,  5, 2026}, true,  {6,  5, 2026} },
        // --- Нерешенные инциденты (в работе) ---
        { 18, "304-А", INCIDENT_TECHNICAL, "PC-304-05",        "Не распознается USB-накопитель",    PRIORITY_LOW,      {12, 6, 2026}, false, {0,  0, 0} },
        { 19, "208",   INCIDENT_SOFTWARE,  "AutoCAD 2025",     "Вылет при рендеринге 3D-модели",    PRIORITY_CRITICAL, {18, 7, 2026}, false, {0,  0, 0} },
        { 20, "102",   INCIDENT_TECHNICAL, "PC-102-01",        "Синий экран смерти (BSOD)",         PRIORITY_CRITICAL, {2,  8, 2026}, false, {0,  0, 0} },
        { 21, "401",   INCIDENT_SOFTWARE,  "Почтовый клиент",  "Не уходят вложения больше 10 МБ",   PRIORITY_MEDIUM,   {15, 9, 2026}, false, {0,  0, 0} },
        { 22, "215-Б", INCIDENT_SOFTWARE,  "CRM-система",      "Медленная загрузка карточки клиента",PRIORITY_MEDIUM,  {4, 10, 2026}, false, {0,  0, 0} },
        { 23, "304-А", INCIDENT_TECHNICAL, "PRN-XEROX-304",    "Ошибка печки (код 010-397)",        PRIORITY_CRITICAL, {19,11, 2026}, false, {0,  0, 0} },
        { 24, "105",   INCIDENT_TECHNICAL, "IP-PHONE-105",     "Нет гудка в телефонной трубке",     PRIORITY_LOW,      {10,12, 2026}, false, {0,  0, 0} },
        { 25, "208",   INCIDENT_SOFTWARE,  "VPN-клиент",       "Разрыв туннеля каждые 15 минут",    PRIORITY_CRITICAL, {22,12, 2026}, false, {0,  0, 0} }
    };

    std::ofstream file(filename, std::ios::binary | std::ios::trunc);
    int count = sizeof(samples) / sizeof(Incident);
    for (int i = 0; i < count; ++i) {
        file.write(reinterpret_cast<const char*>(&samples[i]), sizeof(Incident));
    }
    file.close();
}

#endif // SEED_DATA_H