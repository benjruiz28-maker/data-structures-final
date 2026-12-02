#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include <string>

struct PatientNode {
    int id;
    std::string name;
    int triageLevel;
    PatientNode* next;
};

class PatientList {
private:
    PatientNode* head;

public:
    PatientList();
    ~PatientList();

    void admitPatient(int id, std::string name, int triageLevel);
    bool dischargePatient(int id);
    int countByTriage(int triageLevel) const;
    void displayList() const;
};

#endif