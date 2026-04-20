#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//CONSTANTS
const int MAX_DOCTORS = 50;
const int MAX_NURSES = 50;
const int MAX_APPOINTMENTS = 100;
const int MAX_ROSTERS = 100;
const int MAX_QUEUE = 100;
const int MAX_STACK = 100;

// STRUCTURES
struct Doctor
{
    int id;
    string name;
    string specialization;
    bool available;
};

struct Nurse
{
    int id;
    string name;
    string shift;
};

struct Appointment
{
    int patientId;
    int doctorId;
    string time;
};

struct Roster
{
    int staffId;
    string staffType;
    string shift;
};

// Linked List Node for Patients
struct Patient
{
    int id;
    string name;
    int age;
    string disease;
    bool critical;
    Patient* next;
};

// Priority Queue Array Node
struct WaitingPatient
{
    int patientId;
    string name;
    bool critical;
    int token;
};

// Stack Node for Served History
struct ServedPatient
{
    int patientId;
    string name;
};

//GLOBAL DATA STORAGE

// Arrays
Doctor doctors[MAX_DOCTORS];
Nurse nurses[MAX_NURSES];
Appointment appointments[MAX_APPOINTMENTS];
Roster rosters[MAX_ROSTERS];

int doctorCount = 0;
int nurseCount = 0;
int appointmentCount = 0;
int rosterCount = 0;

// Linked List Head
Patient* patientHead = NULL;

// Priority Queue Array
WaitingPatient waitingQueue[MAX_QUEUE];
int queueSize = 0;
int tokenCounter = 1;

// Stack Array
ServedPatient servedStack[MAX_STACK];
int topStack = -1;

//UTILITY / SEARCH FUNCTIONS

int findDoctorIndexById(int id)
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].id == id)
            return i;
    }
    return -1;
}

int findNurseIndexById(int id)
{
    for (int i = 0; i < nurseCount; i++)
    {
        if (nurses[i].id == id)
            return i;
    }
    return -1;
}

Patient* findPatientById(int id)
{
    Patient* temp = patientHead;
    while (temp != NULL)
    {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

//FILE HANDLING - DOCTORS

void saveDoctors()
{
    ofstream file("doctors.txt");
    for (int i = 0; i < doctorCount; i++)
    {
        file << doctors[i].id << endl;
        file << doctors[i].name << endl;
        file << doctors[i].specialization << endl;
        file << doctors[i].available << endl;
    }
    file.close();
}

void loadDoctors()
{
    ifstream file("doctors.txt");
    if (!file)
        return;

    doctorCount = 0;
    while (doctorCount < MAX_DOCTORS && file >> doctors[doctorCount].id)
    {
        file.ignore();
        getline(file, doctors[doctorCount].name);
        getline(file, doctors[doctorCount].specialization);
        file >> doctors[doctorCount].available;
        file.ignore();
        doctorCount++;
    }
    file.close();
}

//FILE HANDLING - NURSES

void saveNurses()
{
    ofstream file("nurses.txt");
    for (int i = 0; i < nurseCount; i++)
    {
        file << nurses[i].id << endl;
        file << nurses[i].name << endl;
        file << nurses[i].shift << endl;
    }
    file.close();
}

void loadNurses()
{
    ifstream file("nurses.txt");
    if (!file)
        return;

    nurseCount = 0;
    while (nurseCount < MAX_NURSES && file >> nurses[nurseCount].id)
    {
        file.ignore();
        getline(file, nurses[nurseCount].name);
        getline(file, nurses[nurseCount].shift);
        nurseCount++;
    }
    file.close();
}

//FILE HANDLING - PATIENTS (Linked List)

void savePatients()
{
    ofstream file("patients.txt");
    Patient* temp = patientHead;

    while (temp != NULL)
    {
        file << temp->id << endl;
        file << temp->name << endl;
        file << temp->age << endl;
        file << temp->disease << endl;
        file << temp->critical << endl;
        temp = temp->next;
    }
    file.close();
}

void loadPatients()
{
    ifstream file("patients.txt");
    if (!file)
        return;

    while (patientHead != NULL)
    {
        Patient* del = patientHead;
        patientHead = patientHead->next;
        delete del;
    }

    while (true)
    {
        Patient* newPatient = new Patient;
        if (!(file >> newPatient->id))
        {
            delete newPatient;
            break;
        }

        file.ignore();
        getline(file, newPatient->name);
        file >> newPatient->age;
        file.ignore();
        getline(file, newPatient->disease);
        file >> newPatient->critical;
        file.ignore();

        newPatient->next = NULL;

        if (patientHead == NULL)
        {
            patientHead = newPatient;
        }
        else
        {
            Patient* temp = patientHead;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newPatient;
        }
    }
    file.close();
}

//FILE HANDLING - APPOINTMENTS / ROSTERS

void saveAppointments()
{
    ofstream file("appointments.txt");
    for (int i = 0; i < appointmentCount; i++)
    {
        file << appointments[i].patientId << endl;
        file << appointments[i].doctorId << endl;
        file << appointments[i].time << endl;
    }
    file.close();
}

void loadAppointments()
{
    ifstream file("appointments.txt");
    if (!file)
        return;

    appointmentCount = 0;
    while (appointmentCount < MAX_APPOINTMENTS && file >> appointments[appointmentCount].patientId)
    {
        file >> appointments[appointmentCount].doctorId;
        file.ignore();
        getline(file, appointments[appointmentCount].time);
        appointmentCount++;
    }
    file.close();
}

void saveRosters()
{
    ofstream file("rosters.txt");
    for (int i = 0; i < rosterCount; i++)
    {
        file << rosters[i].staffId << endl;
        file << rosters[i].staffType << endl;
        file << rosters[i].shift << endl;
    }
    file.close();
}

void loadRosters()
{
    ifstream file("rosters.txt");
    if (!file)
        return;

    rosterCount = 0;
    while (rosterCount < MAX_ROSTERS && file >> rosters[rosterCount].staffId)
    {
        file.ignore();
        getline(file, rosters[rosterCount].staffType);
        getline(file, rosters[rosterCount].shift);
        rosterCount++;
    }
    file.close();
}

//WAITING PRIORITY QUEUE FUNCTIONS


void enqueuePatient(int id, string name, bool critical)
{
    if (queueSize >= MAX_QUEUE)
    {
        cout << "Waiting queue is full!\n";
        return;
    }

    WaitingPatient wp;
    wp.patientId = id;
    wp.name = name;
    wp.critical = critical;
    wp.token = tokenCounter++;

    waitingQueue[queueSize] = wp;
    queueSize++;
}

// Priorit:1. Critical first
// 2. If same type, smaller token first
int getHighestPriorityIndex()
{
    if (queueSize == 0)
        return -1;

    int best = 0;

    for (int i = 1; i < queueSize; i++)
    {
        if (waitingQueue[i].critical && !waitingQueue[best].critical)
        {
            best = i;
        }
        else if (waitingQueue[i].critical == waitingQueue[best].critical)
        {
            if (waitingQueue[i].token < waitingQueue[best].token)
                best = i;
        }
    }
    return best;
}

WaitingPatient dequeuePriorityPatient()
{
    WaitingPatient removed;
    removed.patientId = -1;

    int index = getHighestPriorityIndex();
    if (index == -1)
        return removed;

    removed = waitingQueue[index];

    for (int i = index; i < queueSize - 1; i++)
    {
        waitingQueue[i] = waitingQueue[i + 1];
    }
    queueSize--;

    return removed;
}

void displayWaitingQueue()
{
    if (queueSize == 0)
    {
        cout << "No patients in waiting queue.\n";
        return;
    }

    cout << "WAITING QUEUE\n";
    for (int i = 0; i < queueSize; i++)
    {
        cout << "Patient ID: " << waitingQueue[i].patientId
             << " | Name: " << waitingQueue[i].name
             << " | Priority: " << (waitingQueue[i].critical ? "Critical" : "Normal")
             << " | Token: " << waitingQueue[i].token << endl;
    }
}

// STACK FUNCTION

void pushServedPatient(int id, string name)
{
    if (topStack >= MAX_STACK - 1)
        return;

    topStack++;
    servedStack[topStack].patientId = id;
    servedStack[topStack].name = name;
}

void displayServedHistory()
{
    if (topStack == -1)
    {
        cout << "No served patient history available.\n";
        return;
    }

    cout << "RECENTLY SERVED PATIENTS\n";
    for (int i = topStack; i >= 0; i--)
    {
        cout << "Patient ID: " << servedStack[i].patientId
             << " | Name: " << servedStack[i].name << endl;
    }
}

//DOCTOR FUNCTIONS


void addDoctor()
{
    if (doctorCount >= MAX_DOCTORS)
    {
        cout << "Doctor storage full!\n";
        return;
    }

    Doctor d;
    cout << "\nEnter Doctor ID: ";
    cin >> d.id;
    cin.ignore();

    if (findDoctorIndexById(d.id) != -1)
    {
        cout << "Doctor ID already exists!\n";
        return;
    }

    cout << "Enter Doctor Name: ";
    getline(cin, d.name);

    cout << "Enter Specialization: ";
    getline(cin, d.specialization);

    d.available = true;

    doctors[doctorCount] = d;
    doctorCount++;

    saveDoctors();
    cout << "Doctor added successfully!\n";
}

void displayDoctors()
{
    if (doctorCount == 0)
    {
        cout << "No doctors available.\n";
        return;
    }

    cout << "DOCTORS\n";
    for (int i = 0; i < doctorCount; i++)
    {
        cout << "ID: " << doctors[i].id
             << " | Name: " << doctors[i].name
             << " | Specialization: " << doctors[i].specialization
             << " | Available: " << (doctors[i].available ? "Yes" : "No") << endl;
    }
}

//NURSE FUNCTIONS

void addNurse()
{
    if (nurseCount >= MAX_NURSES)
    {
        cout << "Nurse storage full!\n";
        return;
    }

    Nurse n;
    cout << "\nEnter Nurse ID: ";
    cin >> n.id;
    cin.ignore();

    if (findNurseIndexById(n.id) != -1)
    {
        cout << "Nurse ID already exists!\n";
        return;
    }

    cout << "Enter Nurse Name: ";
    getline(cin, n.name);

    cout << "Enter Shift: ";
    getline(cin, n.shift);

    nurses[nurseCount] = n;
    nurseCount++;

    saveNurses();
    cout << "Nurse added successfully!\n";
}

void displayNurses()
{
    if (nurseCount == 0)
    {
        cout << "No nurses available.\n";
        return;
    }

    cout << "NURSES\n";
    for (int i = 0; i < nurseCount; i++)
    {
        cout << "ID: " << nurses[i].id
             << " | Name: " << nurses[i].name
             << " | Shift: " << nurses[i].shift << endl;
    }
}

//PATIENT FUNCTIONS

void addPatient()
{
    Patient* p = new Patient;

    cout << "Enter Patient ID:/n ";
    cin >> p->id;
    cin.ignore();

    if (findPatientById(p->id) != NULL)
    {
        cout << "Patient ID already exists!\n";
        delete p;
        return;
    }

    cout << "Enter Patient Name: ";
    getline(cin, p->name);

    cout << "Enter Age: ";
    cin >> p->age;
    cin.ignore();

    cout << "Enter Disease: ";
    getline(cin, p->disease);

    int choice;
    cout << "Is patient critical? (1 = Yes, 0 = No): ";
    cin >> choice;
    p->critical = (choice == 1);

    p->next = NULL;

    if (patientHead == NULL)
    {
        patientHead = p;
    }
    else
    {
        Patient* temp = patientHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = p;
    }

    enqueuePatient(p->id, p->name, p->critical);
    savePatients();

    cout << "Patient added and inserted into waiting queue successfully!\n";
}

void displayPatients()
{
    if (patientHead == NULL)
    {
        cout << "No patients available.\n";
        return;
    }

    cout << "PATIENTS\n";
    Patient* temp = patientHead;
    while (temp != NULL)
    {
        cout << "ID: " << temp->id
             << " | Name: " << temp->name
             << " | Age: " << temp->age
             << " | Disease: " << temp->disease
             << " | Critical: " << (temp->critical ? "Yes" : "No") << endl;
        temp = temp->next;
    }
}

//                  ROSTER FUNCTIONS

void assignDutyRoster()
{
    if (rosterCount >= MAX_ROSTERS)
    {
        cout << "Roster storage full!\n";
        return;
    }

    Roster r;
    int choice;

    cout << "Assign roster for:\n";
    cout << "1. Doctor\n";
    cout << "2. Nurse\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        displayDoctors();
        cout << "Enter Doctor ID: ";
        cin >> r.staffId;
        cin.ignore();

        if (findDoctorIndexById(r.staffId) == -1)
        {
            cout << "Doctor not found!\n";
            return;
        }

        r.staffType = "Doctor";
    }
    else if (choice == 2)
    {
        displayNurses();
        cout << "Enter Nurse ID: ";
        cin >> r.staffId;
        cin.ignore();

        if (findNurseIndexById(r.staffId) == -1)
        {
            cout << "Nurse not found!\n";
            return;
        }

        r.staffType = "Nurse";
    }
    else
    {
        cout << "Invalid choice!\n";
        return;
    }

    cout << "Enter Shift (Morning/Evening/Night): ";
    getline(cin, r.shift);

    rosters[rosterCount] = r;
    rosterCount++;

    saveRosters();
    cout << "Duty roster assigned successfully!\n";
}

void displayRosters()
{
    if (rosterCount == 0)
    {
        cout << "No rosters assigned.\n";
        return;
    }

    cout << "DUTY ROSTERS\n";
    for (int i = 0; i < rosterCount; i++)
    {
        cout << "Staff ID: " << rosters[i].staffId
             << " | Type: " << rosters[i].staffType
             << " | Shift: " << rosters[i].shift << endl;
    }
}

//APPOINTMENT FUNCTIONS

void bookAppointment()
{
    if (appointmentCount >= MAX_APPOINTMENTS)
    {
        cout << "Appointment storage full!\n";
        return;
    }

    Appointment a;

    displayPatients();
    cout << "Enter Patient ID: ";
    cin >> a.patientId;

    if (findPatientById(a.patientId) == NULL)
    {
        cout << "Patient not found!\n";
        return;
    }

    displayDoctors();
    cout << "Enter Doctor ID: ";
    cin >> a.doctorId;
    cin.ignore();

    if (findDoctorIndexById(a.doctorId) == -1)
    {
        cout << "Doctor not found!\n";
        return;
    }

    cout << "Enter Appointment Time: ";
    getline(cin, a.time);

    appointments[appointmentCount] = a;
    appointmentCount++;

    saveAppointments();
    cout << "Appointment booked successfully!\n";
}

void displayAppointments()
{
    if (appointmentCount == 0)
    {
        cout << "No appointments booked.\n";
        return;
    }

    cout << "APPOINTMENTS\n";
    for (int i = 0; i < appointmentCount; i++)
    {
        cout << "Patient ID: " << appointments[i].patientId
             << " | Doctor ID: " << appointments[i].doctorId
             << " | Time: " << appointments[i].time << endl;
    }
}

//ASSIGN DOCTOR TO NEXT PRIORITY PATIENT

void assignDoctorToNextPatient()
{
    if (queueSize == 0)
    {
        cout << "\nNo patients in waiting queue.\n";
        return;
    }

    int availableDoctor = -1;
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].available)
        {
            availableDoctor = i;
            break;
        }
    }

    if (availableDoctor == -1)
    {
        cout << "\nNo available doctor right now.\n";
        return;
    }

    WaitingPatient next = dequeuePriorityPatient();

    doctors[availableDoctor].available = false;
    saveDoctors();

    pushServedPatient(next.patientId, next.name);

    cout << "\n========== DOCTOR ASSIGNMENT ==========\n";
    cout << "Doctor Assigned: " << doctors[availableDoctor].name
         << " (ID: " << doctors[availableDoctor].id << ")\n";

    cout << "Patient: " << next.name
         << " (ID: " << next.patientId << ")\n";

    cout << "Priority: " << (next.critical ? "Critical" : "Normal") << endl;
}

void markDoctorAvailable()
{
    displayDoctors();

    int id;
    cout << "\nEnter Doctor ID to mark available: ";
    cin >> id;

    int index = findDoctorIndexById(id);
    if (index == -1)
    {
        cout << "Doctor not found!\n";
        return;
    }

    doctors[index].available = true;
    saveDoctors();

    cout << "Doctor marked available successfully!\n";
}

//SORTING (BUBBLE SORT)

void sortDoctorsByName()
{
    for (int i = 0; i < doctorCount - 1; i++)
    {
        for (int j = 0; j < doctorCount - i - 1; j++)
        {
            if (doctors[j].name > doctors[j + 1].name)
            {
                Doctor temp = doctors[j];
                doctors[j] = doctors[j + 1];
                doctors[j + 1] = temp;
            }
        }
    }

    saveDoctors();
    cout << "\nDoctors sorted by name successfully!\n";
}

void sortPatientsByName()
{
    if (patientHead == NULL || patientHead->next == NULL)
    {
        cout << "\nNot enough patients to sort.\n";
        return;
    }

    bool swapped;
    do
    {
        swapped = false;
        Patient* temp = patientHead;

        while (temp->next != NULL)
        {
            if (temp->name > temp->next->name)
            {
                swap(temp->id, temp->next->id);
                swap(temp->name, temp->next->name);
                swap(temp->age, temp->next->age);
                swap(temp->disease, temp->next->disease);
                swap(temp->critical, temp->next->critical);
                swapped = true;
            }
            temp = temp->next;
        }

    } while (swapped);

    savePatients();
    cout << "\nPatients sorted by name successfully!\n";
}

//LOAD ALL


void loadAllData()
{
    loadDoctors();
    loadNurses();
    loadPatients();
    loadAppointments();
    loadRosters();
}
//MENUS

void doctorMenu()
{
    int choice;
    do
    {
        cout << "DOCTOR MENU\n";
        cout << "1. Add Doctor\n";
        cout << "2. Display Doctors\n";
        cout << "3. Sort Doctors by Name\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: addDoctor(); break;
            case 2: displayDoctors(); break;
            case 3: sortDoctorsByName(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

void nurseMenu()
{
    int choice;
    do
    {
        cout << "NURSE MENU";
        cout << "1. Add Nurse\n";
        cout << "2. Display Nurses\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: addNurse(); break;
            case 2: displayNurses(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

void patientMenu()
{
    int choice;
    do
    {
        cout << "PATIENT MENU\n";
        cout << "1. Add Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Sort Patients by Name\n";
        cout << "4. Display Waiting Queue\n";
        cout << "5. Recently Served Patients (Stack)\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: sortPatientsByName(); break;
            case 4: displayWaitingQueue(); break;
            case 5: displayServedHistory(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

void hospitalMenu()
{
    int choice;
    do
    {
        cout << "HOSPITAL OPERATION\n";
        cout << "1. Assign Duty Roster\n";
        cout << "2. Display Duty Rosters\n";
        cout << "3. Book Appointment\n";
        cout << "4. Display Appointments\n";
        cout << "5. Assign Doctor to Next Priority Patient\n";
        cout << "6. Mark Doctor Available\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: assignDutyRoster(); break;
            case 2: displayRosters(); break;
            case 3: bookAppointment(); break;
            case 4: displayAppointments(); break;
            case 5: assignDoctorToNextPatient(); break;
            case 6: markDoctorAvailable(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

 //MAIN MENU

void mainMenu()
{
    int choice;

    do
    {
        cout << "     HOSPITAL MANAGEMENT SYSTEM\n";
        cout << "      (DSA - Command Line Project)\n";
        cout << "1. Doctor Management\n";
        cout << "2. Nurse Management\n";
        cout << "3. Patient Management\n";
        cout << "4. Hospital Operations\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: doctorMenu(); break;
            case 2: nurseMenu(); break;
            case 3: patientMenu(); break;
            case 4: hospitalMenu(); break;
            case 0: cout << "\nExiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
};
//MAIN

int main()
{
    loadAllData();
    mainMenu();
    return 0;
}