#pragma once
#ifndef CONSOLE_IO_H
#define CONSOLE_IO_H

#include "data.h"

// Вывод системных сообщений
void printMessage(const char* text);
void printError(const char* text);
void printSuccess(const char* text);
void waitForEnter();

// Отображение меню
void showMainMenu(const char* currentFile, bool hasUnsavedChanges);
void showFileMenu();
void showFieldSelectionMenu(const char* actionTitle);

// Безопасный ввод с возможностью отмены по '0' (возвращает false при отмене)
bool inputIntRange(const char* prompt, int minVal, int maxVal, int& outValue, bool allowCancel = true);
bool inputString(const char* prompt, char* buffer, int maxLen, bool isRoomFormat, bool allowCancel = true);
bool inputDate(const char* prompt, Date& outDate, bool allowCancel = true);
bool inputConfirmation(const char* prompt);

// Ввод полной записи или отдельных полей (возвращает false при отмене по '0')
bool inputNewIncident(Incident& outIncident, int assignedId);
bool inputEditIncident(Incident& incident);
bool inputFilterCriteria(IncidentField field, Incident& outCriteria);

// Табличный вывод данных
void printIncidentsTable(Node* head);
void printZoneStatsTable(ZoneStat* head, const Date& start, const Date& end);

void printSlaAndSubjectsReport(const SlaReport& sla, SubjectStat* topSubjects);

#endif // CONSOLE_IO_H