#include <iostream>
#include <string>
#include "PatientList.h"

using namespace std;

int main() {
    PatientList clinicQueue;

    cout << "Admitting: [201] Carlos Mendez (Triage 3 Standard)" << endl;
    clinicQueue.admitPatient(201, "Carlos Mendez", 3);

    cout << "Admitting: [202] Elena Cruz (Triage 2 Urgent)" << endl;
    clinicQueue.admitPatient(202, "Elena Cruz", 2);

    cout << "Admitting: [203] Marcus Vance (Triage 1 Critical)" << endl;
    clinicQueue.admitPatient(203, "Marcus Vance", 1);

    cout << "Admitting: [204] Sofia Castillo (Triage 3 Standard)" << endl;
    clinicQueue.admitPatient(204, "Sofia Castillo", 3);

    cout << endl << "=== Current Triage Queue ===" << endl;
    clinicQueue.displayList();

    cout << endl << "Count of Triage Level 3 Patients: " << clinicQueue.countByTriage(3) << endl;

    cout << endl << "Discharging Patient ID 201... ";
    if (clinicQueue.dischargePatient(201)) {
        cout << "Success." << endl;
    }
    else {
        cout << "Patient not found." << endl;
    }

    cout << "Discharging Patient ID 999... ";
    if (clinicQueue.dischargePatient(999)) {
        cout << "Success." << endl;
    }
    else {
        cout << "Patient not found." << endl;
    }

    cout << endl << "=== Updated Triage Queue ===" << endl;
    clinicQueue.displayList();

    return 0;
}