#ifndef ALGORITHMS_H
#pragma once
#define ALGORITHMS_H

#include "data.h"

// Базовые операции с двусвязным списком (поэлементное управление памятью)
void appendNode(Node*& head, Node*& tail, const Incident& item);
bool removeNodeAt(Node*& head, Node*& tail, int index); // index от 1 до N
Node* getNodeAt(Node* head, int index);                 // index от 1 до N
void clearList(Node*& head, Node*& tail);
int getListSize(Node* head);
int generateNextId(Node* head);

// Вспомогательные функции сравнения дат
int compareDates(const Date& a, const Date& b); // -1 (a < b), 0 (a == b), 1 (a > b)
bool isDateInRange(const Date& target, const Date& start, const Date& end);

// Сортировка слиянием (Merge Sort) для двусвязного списка по любому полю
void sortIncidents(Node*& head, Node*& tail, IncidentField field, bool ascending);

// Фильтрация списка по любому полю (возвращает новый список, который нужно очистить после вывода)
void filterIncidents(Node* sourceHead, Node*& resHead, Node*& resTail, IncidentField field, const Incident& criteria);

// Аналитика: поиск аномальных зон за период среди решенных инцидентов
ZoneStat* analyzeAnomalousZones(Node* head, const Date& start, const Date& end);
void clearZoneStats(ZoneStat*& head);

// Расчет отчета SLA (среднее время устранения сбоев в днях по приоритетам)
SlaReport calculateSlaReport(Node* head);

// Аналитика: рейтинг самого ненадежного оборудования / ПО (сортировка Merge Sort)
SubjectStat* analyzeProblematicSubjects(Node* head);
void clearSubjectStats(SubjectStat*& head);

#endif // ALGORITHMS_H