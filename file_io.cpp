#include "file_io.h"
#include <fstream>
#include <cstdio>

// Локальная очистка списка (чтобы не зависеть от модуля algorithms)
static void clearListLocal(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

// Локальное поэлементное добавление в конец списка
static void appendNodeLocal(Node*& head, Node*& tail, const Incident& item) {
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

bool fileExists(const char* filename) {
    std::ifstream file(filename, std::ios::binary);
    return file.good();
}

bool createDatabaseFile(const char* filename) {
    std::ofstream file(filename, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }
    file.close();
    return true;
}

bool deleteDatabaseFile(const char* filename) {
    return std::remove(filename) == 0;
}

bool saveToFile(const char* filename, Node* head) {
    std::ofstream file(filename, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }

    Node* current = head;
    while (current != nullptr) {
        // Поэлементная запись одной записи Incident
        file.write(reinterpret_cast<const char*>(&current->data), sizeof(Incident));
        if (!file.good()) {
            file.close();
            return false;
        }
        current = current->next;
    }

    file.close();
    return true;
}

bool loadFromFile(const char* filename, Node*& head, Node*& tail) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    clearListLocal(head, tail);

    Incident temp;
    // Поэлементное чтение по одной структуре Incident до конца файла
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(Incident))) {
        appendNodeLocal(head, tail, temp);
    }

    // Если чтение прервалось не из-за конца файла (ошибка формата/диска)
    if (!file.eof() && file.fail()) {
        clearListLocal(head, tail);
        file.close();
        return false;
    }

    file.close();
    return true;
}