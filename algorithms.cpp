#define _CRT_SECURE_NO_WARNINGS
#include "algorithms.h"
#include <cstring>
#include <cctype>

// --- Базовые операции со списком ---

void appendNode(Node*& head, Node*& tail, const Incident& item) {
    Node* newNode = new Node;
    newNode->data = item;
    newNode->next = nullptr;
    newNode->prev = tail;

    if (tail != nullptr) {
        tail->next = newNode;
    }
    else {
        head = newNode;
    }
    tail = newNode;
}

bool removeNodeAt(Node*& head, Node*& tail, int index) {
    Node* target = getNodeAt(head, index);
    if (target == nullptr) {
        return false;
    }

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    }
    else {
        head = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    }
    else {
        tail = target->prev;
    }

    delete target;
    return true;
}

Node* getNodeAt(Node* head, int index) {
    if (index < 1) return nullptr;
    Node* current = head;
    int count = 1;
    while (current != nullptr && count < index) {
        current = current->next;
        count++;
    }
    return current;
}

void clearList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

int getListSize(Node* head) {
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

int generateNextId(Node* head) {
    int maxId = 0;
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id > maxId) {
            maxId = current->data.id;
        }
        current = current->next;
    }
    return maxId + 1;
}

// --- Работа с датами и строками ---

int compareDates(const Date& a, const Date& b) {
    if (a.year != b.year) return (a.year < b.year) ? -1 : 1;
    if (a.month != b.month) return (a.month < b.month) ? -1 : 1;
    if (a.day != b.day) return (a.day < b.day) ? -1 : 1;
    return 0;
}

bool isDateInRange(const Date& target, const Date& start, const Date& end) {
    return compareDates(target, start) >= 0 && compareDates(target, end) <= 0;
}

// Регистронезависимый поиск подстроки (для фильтрации текстовых полей)
static bool containsIgnoreCase(const char* haystack, const char* needle) {
    if (!needle || needle[0] == '\0') return true;
    if (!haystack) return false;

    for (int i = 0; haystack[i] != '\0'; ++i) {
        int j = 0;
        while (needle[j] != '\0' && haystack[i + j] != '\0' &&
            std::tolower(static_cast<unsigned char>(haystack[i + j])) ==
            std::tolower(static_cast<unsigned char>(needle[j]))) {
            j++;
        }
        if (needle[j] == '\0') return true;
    }
    return false;
}

// --- Универсальный компаратор и Merge Sort для двусвязного списка ---

static int compareIncidents(const Incident& a, const Incident& b, IncidentField field) {
    switch (field) {
    case FIELD_ID:
        return (a.id < b.id) ? -1 : (a.id > b.id ? 1 : 0);
    case FIELD_ROOM:
        return std::strcmp(a.room, b.room);
    case FIELD_TYPE:
        return (a.type < b.type) ? -1 : (a.type > b.type ? 1 : 0);
    case FIELD_SUBJECT:
        return std::strcmp(a.subject, b.subject);
    case FIELD_DESCRIPTION:
        return std::strcmp(a.description, b.description);
    case FIELD_PRIORITY:
        return (a.priority < b.priority) ? -1 : (a.priority > b.priority ? 1 : 0);
    case FIELD_CREATED_AT:
        return compareDates(a.createdAt, b.createdAt);
    case FIELD_IS_RESOLVED:
        return (a.isResolved == b.isResolved) ? 0 : (a.isResolved ? 1 : -1);
    case FIELD_RESOLVED_AT:
        return compareDates(a.resolvedAt, b.resolvedAt);
    default:
        return 0;
    }
}

// Разделение списка пополам (алгоритм медленного и быстрого указателей)
static Node* splitList(Node* head) {
    Node* fast = head;
    Node* slow = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        fast = fast->next->next;
        slow = slow->next;
    }
    Node* secondHalf = slow->next;
    slow->next = nullptr;
    if (secondHalf != nullptr) {
        secondHalf->prev = nullptr;
    }
    return secondHalf;
}

// Слияние двух отсортированных двусвязных списков
static Node* mergeLists(Node* first, Node* second, IncidentField field, bool ascending) {
    if (first == nullptr) return second;
    if (second == nullptr) return first;

    int cmp = compareIncidents(first->data, second->data, field);
    bool takeFirst = ascending ? (cmp <= 0) : (cmp >= 0);

    if (takeFirst) {
        first->next = mergeLists(first->next, second, field, ascending);
        if (first->next != nullptr) {
            first->next->prev = first;
        }
        first->prev = nullptr;
        return first;
    }
    else {
        second->next = mergeLists(first, second->next, field, ascending);
        if (second->next != nullptr) {
            second->next->prev = second;
        }
        second->prev = nullptr;
        return second;
    }
}

static Node* mergeSortRecursive(Node* head, IncidentField field, bool ascending) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }
    Node* second = splitList(head);
    head = mergeSortRecursive(head, field, ascending);
    second = mergeSortRecursive(second, field, ascending);
    return mergeLists(head, second, field, ascending);
}

void sortIncidents(Node*& head, Node*& tail, IncidentField field, bool ascending) {
    if (head == nullptr || head->next == nullptr) return;

    head = mergeSortRecursive(head, field, ascending);

    // Восстанавливаем указатель tail после перестройки связей
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    tail = current;
}

// --- Фильтрация записей ---

void filterIncidents(Node* sourceHead, Node*& resHead, Node*& resTail, IncidentField field, const Incident& criteria) {
    clearList(resHead, resTail);
    Node* current = sourceHead;

    while (current != nullptr) {
        bool match = false;
        const Incident& item = current->data;

        switch (field) {
        case FIELD_ID:
            match = (item.id == criteria.id);
            break;
        case FIELD_ROOM:
            match = containsIgnoreCase(item.room, criteria.room);
            break;
        case FIELD_TYPE:
            match = (item.type == criteria.type);
            break;
        case FIELD_SUBJECT:
            match = containsIgnoreCase(item.subject, criteria.subject);
            break;
        case FIELD_DESCRIPTION:
            match = containsIgnoreCase(item.description, criteria.description);
            break;
        case FIELD_PRIORITY:
            match = (item.priority == criteria.priority);
            break;
        case FIELD_CREATED_AT:
            match = (compareDates(item.createdAt, criteria.createdAt) == 0);
            break;
        case FIELD_IS_RESOLVED:
            match = (item.isResolved == criteria.isResolved);
            break;
        case FIELD_RESOLVED_AT:
            match = (compareDates(item.resolvedAt, criteria.resolvedAt) == 0);
            break;
        }

        if (match) {
            appendNode(resHead, resTail, item);
        }
        current = current->next;
    }
}

// --- Аналитика: Поиск аномальных зон (Merge Sort для ZoneStat) ---

static ZoneStat* splitZoneList(ZoneStat* head) {
    ZoneStat* fast = head;
    ZoneStat* slow = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        fast = fast->next->next;
        slow = slow->next;
    }
    ZoneStat* second = slow->next;
    slow->next = nullptr;
    return second;
}

static ZoneStat* mergeZoneLists(ZoneStat* a, ZoneStat* b) {
    if (!a) return b;
    if (!b) return a;

    // Сортировка по убыванию общего количества инцидентов
    if (a->totalCount >= b->totalCount) {
        a->next = mergeZoneLists(a->next, b);
        return a;
    }
    else {
        b->next = mergeZoneLists(a, b->next);
        return b;
    }
}

static ZoneStat* mergeSortZones(ZoneStat* head) {
    if (!head || !head->next) return head;
    ZoneStat* second = splitZoneList(head);
    head = mergeSortZones(head);
    second = mergeSortZones(second);
    return mergeZoneLists(head, second);
}

ZoneStat* analyzeAnomalousZones(Node* head, const Date& start, const Date& end) {
    ZoneStat* statHead = nullptr;
    Node* current = head;

    while (current != nullptr) {
        const Incident& inc = current->data;

        // Учитываем только решенные инциденты, выявленные в указанный период
        if (inc.isResolved && isDateInRange(inc.createdAt, start, end)) {
            ZoneStat* found = statHead;
            while (found != nullptr) {
                if (std::strcmp(found->room, inc.room) == 0) {
                    break;
                }
                found = found->next;
            }

            if (found == nullptr) {
                found = new ZoneStat;
                std::strncpy(found->room, inc.room, ROOM_LEN - 1);
                found->room[ROOM_LEN - 1] = '\0';
                found->totalCount = 0;
                found->techCount = 0;
                found->softCount = 0;
                found->next = statHead;
                statHead = found;
            }

            found->totalCount++;
            if (inc.type == INCIDENT_TECHNICAL) {
                found->techCount++;
            }
            else if (inc.type == INCIDENT_SOFTWARE) {
                found->softCount++;
            }
        }
        current = current->next;
    }

    return mergeSortZones(statHead);
}

void clearZoneStats(ZoneStat*& head) {
    while (head != nullptr) {
        ZoneStat* temp = head->next;
        delete head;
        head = temp;
    }
}

// Перевод календарной даты в абсолютное количество дней (для точной разницы дат)
static long dateToAbsoluteDays(const Date& d) {
    int y = d.year;
    int m = d.month;
    if (m <= 2) {
        y--;
        m += 12;
    }
    return 365L * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + d.day - 306;
}

SlaReport calculateSlaReport(Node* head) {
    SlaReport rep = { 0, 0, 0, 0, 0.0, 0.0, 0.0, 0 };
    long sumCrit = 0, sumMed = 0, sumLow = 0;

    Node* current = head;
    while (current != nullptr) {
        const Incident& inc = current->data;
        if (inc.isResolved) {
            long days = dateToAbsoluteDays(inc.resolvedAt) - dateToAbsoluteDays(inc.createdAt);
            if (days < 0) days = 0;

            rep.resolvedTotal++;
            if (inc.priority == PRIORITY_CRITICAL) {
                rep.resolvedCritical++;
                sumCrit += days;
                if (days > 1) rep.overdueCritical++; // Норматив SLA для крит. сбоя: 1 день
            }
            else if (inc.priority == PRIORITY_MEDIUM) {
                rep.resolvedMedium++;
                sumMed += days;
            }
            else {
                rep.resolvedLow++;
                sumLow += days;
            }
        }
        current = current->next;
    }

    if (rep.resolvedCritical > 0) rep.avgDaysCritical = (double)sumCrit / rep.resolvedCritical;
    if (rep.resolvedMedium > 0)   rep.avgDaysMedium = (double)sumMed / rep.resolvedMedium;
    if (rep.resolvedLow > 0)      rep.avgDaysLow = (double)sumLow / rep.resolvedLow;

    return rep;
}

// --- Merge Sort для рейтинга проблемных устройств/ПО ---

static SubjectStat* splitSubjectList(SubjectStat* head) {
    SubjectStat* fast = head;
    SubjectStat* slow = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        fast = fast->next->next;
        slow = slow->next;
    }
    SubjectStat* second = slow->next;
    slow->next = nullptr;
    return second;
}

static SubjectStat* mergeSubjectLists(SubjectStat* a, SubjectStat* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->count >= b->count) {
        a->next = mergeSubjectLists(a->next, b);
        return a;
    }
    else {
        b->next = mergeSubjectLists(a, b->next);
        return b;
    }
}

static SubjectStat* mergeSortSubjects(SubjectStat* head) {
    if (!head || !head->next) return head;
    SubjectStat* second = splitSubjectList(head);
    head = mergeSortSubjects(head);
    second = mergeSortSubjects(second);
    return mergeSubjectLists(head, second);
}

SubjectStat* analyzeProblematicSubjects(Node* head) {
    SubjectStat* statHead = nullptr;
    Node* current = head;

    while (current != nullptr) {
        const Incident& inc = current->data;
        SubjectStat* found = statHead;
        while (found != nullptr) {
            if (found->type == inc.type && std::strcmp(found->subject, inc.subject) == 0) {
                break;
            }
            found = found->next;
        }

        if (found == nullptr) {
            found = new SubjectStat;
            std::strncpy(found->subject, inc.subject, SUBJECT_LEN - 1);
            found->subject[SUBJECT_LEN - 1] = '\0';
            found->type = inc.type;
            found->count = 0;
            found->next = statHead;
            statHead = found;
        }
        found->count++;
        current = current->next;
    }

    return mergeSortSubjects(statHead);
}

void clearSubjectStats(SubjectStat*& head) {
    while (head != nullptr) {
        SubjectStat* temp = head->next;
        delete head;
        head = temp;
    }
}