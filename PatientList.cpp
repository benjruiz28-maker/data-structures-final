#include "PatientList.h"
#include <iostream>

using namespace std;

PatientList::PatientList() {
    head = nullptr;
}

PatientList::~PatientList() {
    PatientNode* current = head;
    while (current != nullptr) {
        PatientNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

void PatientList::admitPatient(int id, string name, int triageLevel) {
    if (triageLevel < 1) triageLevel = 1;
    if (triageLevel > 3) triageLevel = 3;

    PatientNode* newNode = new PatientNode;
    newNode->id = id;
    newNode->name = name;
    newNode->triageLevel = triageLevel;
    newNode->next = nullptr;

    if (head == nullptr || triageLevel < head->triageLevel) {
        newNode->next = head;
        head = newNode;
        return;
    }

    PatientNode* current = head;
    while (current->next != nullptr && current->next->triageLevel <= triageLevel) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

bool PatientList::dischargePatient(int id) {
    if (head == nullptr) {
        return false;
    }

    if (head->id == id) {
        PatientNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    PatientNode* current = head;
    while (current->next != nullptr && current->next->id != id) {
        current = current->next;
    }

    if (current->next == nullptr) {
        return false;
    }

    PatientNode* temp = current->next;
    current->next = temp->next;
    delete temp;
    return true;
}

int PatientList::countByTriage(int triageLevel) const {
    int count = 0;
    PatientNode* current = head;
    while (current != nullptr) {
        if (current->triageLevel == triageLevel) {
            count++;
        }
        current = current->next;
    }
    return count;
}

void PatientList::displayList() const {
    if (head == nullptr) {
        cout << "No patients currently waiting." << endl;
        return;
    }

    PatientNode* current = head;
    while (current != nullptr) {
        string label = "Standard";
        if (current->triageLevel == 1) label = "Critical";
        else if (current->triageLevel == 2) label = "Urgent";

        cout << "[" << current->id << "] " << current->name
            << " - Triage " << current->triageLevel << " (" << label << ")" << endl;
        current = current->next;
    }
}