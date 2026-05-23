#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Constants
const int MAX_PATIENTS = 500;
const int MAX_DOCTORS = 100;
const int MAX_APPOINTMENTS = 1000;
const int MAX_ROOMS = 200;
const int MAX_MEDICINES = 300;
const int HASH_SIZE = 101;
const int MAX_BILLS = 1000;
const int MAX_EMERGENCIES = 200;
const int MAX_AMBULANCES = 20;
const int MAX_USERS = 10;

// File paths - all files will be in "hospital_data" folder
const char* DATA_FOLDER = "hospital_data/";
const char* PATIENTS_FILE = "hospital_data/patients.dat";
const char* DOCTORS_FILE = "hospital_data/doctors.dat";
const char* ROOMS_FILE = "hospital_data/rooms.dat";
const char* MEDICINES_FILE = "hospital_data/medicines.dat";
const char* BILLS_FILE = "hospital_data/bills.dat";
const char* EMERGENCIES_FILE = "hospital_data/emergencies.dat";
const char* AMBULANCES_FILE = "hospital_data/ambulances.dat";
const char* USERS_FILE = "hospital_data/users.dat";
const char* APPOINTMENTS_FILE = "hospital_data/appointments.dat";
const char* COUNTERS_FILE = "hospital_data/counters.dat";

// User structure for login system
struct User {
    char username[30];
    char password[30];
    char role[20]; // Admin, Doctor, Nurse, Receptionist
    bool isActive;
};

// Emergency structure
struct Emergency {
    int emergencyId;
    int patientId;
    char emergencyType[50]; // Accident, Heart Attack, Stroke, etc.
    char severity[20]; // Critical, High, Medium, Low
    char location[100];
    char reportedTime[20];
    int ambulanceId;
    bool isResolved;
    int assignedDoctorId;
    char notes[200];
};

// Ambulance structure
struct Ambulance {
    int ambulanceId;
    char driverName[50];
    char vehicleNumber[20];
    bool isAvailable;
    char currentLocation[100];
    int emergencyId;
};

// Patient structure
struct Patient {
    int patientId;
    char name[50];
    int age;
    char gender[10];
    char phone[15];
    char address[100];
    char disease[50];
    bool isAdmitted;
    int roomNumber;
    int doctorId;
};

// Doctor structure
struct Doctor {
    int doctorId;
    char name[50];
    char specialization[50];
    char phone[15];
    bool isAvailable;
    int patientsAssigned;
};

// Appointment structure
struct Appointment {
    int appointmentId;
    int patientId;
    int doctorId;
    char date[15];
    char time[10];
    int priority; // 1=Emergency, 2=Urgent, 3=Normal
    bool isCompleted;
};

// Room structure
struct Room {
    int roomNumber;
    char roomType[20]; // General, ICU, Emergency
    bool isOccupied;
    int patientId;
    int dailyCharge;
};

// Medicine structure
struct Medicine {
    int medicineId;
    char name[50];
    int quantity;
    int price;
    char expiryDate[15];
};

// Bill structure
struct Bill {
    int billId;
    int patientId;
    int consultationFee;
    int roomCharges;
    int medicineCharges;
    int totalAmount;
    bool isPaid;
};

// Counters structure for file storage
struct Counters {
    int patientCount;
    int doctorCount;
    int roomCount;
    int medicineCount;
    int billCount;
    int emergencyCount;
    int ambulanceCount;
    int userCount;
};

// Node for linked lists
struct Node {
    int data;
    Node* next;
    
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

// Stack for patient visit history
struct Stack {
    Node* top;
    int size;
    
    Stack() {
        top = nullptr;
        size = 0;
    }
    
    void push(int patientId) {
        Node* newNode = new Node(patientId);
        newNode->next = top;
        top = newNode;
        size++;
    }
    
    int pop() {
        if (top == nullptr) return -1;
        Node* temp = top;
        int val = top->data;
        top = top->next;
        delete temp;
        size--;
        return val;
    }
    
    bool isEmpty() {
        return top == nullptr;
    }

    void displayRecentPatients() {
        Node* current = top;
        cout << "\n--- Recent Patient Visits ---\n";
        int count = 0;
        while (current != nullptr && count < 10) {
            cout << "Patient ID: " << current->data << endl;
            current = current->next;
            count++;
        }
    }
};

// Priority Queue for emergency appointments
struct PriorityQueue {
    Appointment appointments[MAX_APPOINTMENTS];
    int size;
    
    PriorityQueue() {
        size = 0;
    }
    
    void insert(Appointment app) {
        if (size >= MAX_APPOINTMENTS) {
            cout << "Appointment queue is full!\n";
            return;
        }
        
        appointments[size] = app;
        size++;
        
        // Sort by priority (bubble sort)
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (appointments[j].priority > appointments[j + 1].priority) {
                    Appointment temp = appointments[j];
                    appointments[j] = appointments[j + 1];
                    appointments[j + 1] = temp;
                }
            }
        }
        saveAppointmentsToFile();
    }
    
    Appointment extractMin() {
        if (size == 0) {
            Appointment empty = {0};
            return empty;
        }
        
        Appointment minApp = appointments[0];
        for (int i = 0; i < size - 1; i++) {
            appointments[i] = appointments[i + 1];
        }
        size--;
        saveAppointmentsToFile();
        return minApp;
    }
    
    void displayQueue() {
        cout << "\n--- Appointment Queue ---\n";
        for (int i = 0; i < size; i++) {
            cout << "ID: " << appointments[i].appointmentId 
                 << ", Patient: " << appointments[i].patientId
                 << ", Priority: " << appointments[i].priority << endl;
        }
    }
    
    void saveAppointmentsToFile();
    void loadAppointmentsFromFile();
};

// Hash Table for patient lookup
struct HashTable {
    Node* table[HASH_SIZE];
    
    HashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = nullptr;
        }
    }
    
    int hashFunction(int key) {
        return key % HASH_SIZE;
    }
    
    void insert(int patientId) {
        int index = hashFunction(patientId);
        Node* newNode = new Node(patientId);
        newNode->next = table[index];
        table[index] = newNode;
    }
    
    bool search(int patientId) {
        int index = hashFunction(patientId);
        Node* current = table[index];
        while (current != nullptr) {
            if (current->data == patientId) {
                return true;
            }
            current = current->next;
        }
        return false;
    }
};

// Global data arrays
Patient patients[MAX_PATIENTS];
Doctor doctors[MAX_DOCTORS];
Room rooms[MAX_ROOMS];
Medicine medicines[MAX_MEDICINES];
Bill bills[MAX_BILLS];
Emergency emergencies[MAX_EMERGENCIES];
Ambulance ambulances[MAX_AMBULANCES];
User users[MAX_USERS];

// Global counters
int patientCount = 0;
int doctorCount = 0;
int roomCount = 0;
int medicineCount = 0;
int billCount = 0;
int emergencyCount = 0;
int ambulanceCount = 0;
int userCount = 0;

// Global current user
char currentUserRole[20];
char currentUsername[30];

// Global data structures
Stack visitHistory;
PriorityQueue appointmentQueue;
HashTable patientHash;

// Function declarations
void assignAmbulance(int emergencyId);
void assignEmergencyDoctor(int emergencyId);

// File handling function declarations
void createDataFolder();
void saveAllDataToFiles();
void loadAllDataFromFiles();
void savePatientsToFile();
void loadPatientsFromFile();
void saveDoctorsToFile();
void loadDoctorsFromFile();
void saveRoomsToFile();
void loadRoomsFromFile();
void saveMedicinesToFile();
void loadMedicinesFromFile();
void saveBillsToFile();
void loadBillsFromFile();
void saveEmergenciesToFile();
void loadEmergenciesFromFile();
void saveAmbulancesToFile();
void loadAmbulancesFromFile();
void saveUsersToFile();
void loadUsersFromFile();
void saveCountersToFile();
void loadCountersFromFile();

// File handling implementations
void createDataFolder() {
    // Try to create directory (platform specific)
    #ifdef _WIN32
        system("mkdir hospital_data 2>nul");
    #else
        system("mkdir -p hospital_data");
    #endif
}

void saveCountersToFile() {
    ofstream file(COUNTERS_FILE, ios::binary);
    if (!file) {
        cout << "Error creating counters file!\n";
        return;
    }
    
    Counters counters = {patientCount, doctorCount, roomCount, medicineCount, 
                        billCount, emergencyCount, ambulanceCount, userCount};
    file.write((char*)&counters, sizeof(Counters));
    file.close();
}

void loadCountersFromFile() {
    ifstream file(COUNTERS_FILE, ios::binary);
    if (!file) {
        // File doesn't exist, use default values
        return;
    }
    
    Counters counters;
    if (file.read((char*)&counters, sizeof(Counters))) {
        patientCount = counters.patientCount;
        doctorCount = counters.doctorCount;
        roomCount = counters.roomCount;
        medicineCount = counters.medicineCount;
        billCount = counters.billCount;
        emergencyCount = counters.emergencyCount;
        ambulanceCount = counters.ambulanceCount;
        userCount = counters.userCount;
    }
    file.close();
}

void savePatientsToFile() {
    ofstream file(PATIENTS_FILE, ios::binary);
    if (!file) {
        cout << "Error saving patients to file!\n";
        return;
    }
    
    file.write((char*)&patientCount, sizeof(int));
    for (int i = 0; i < patientCount; i++) {
        file.write((char*)&patients[i], sizeof(Patient));
    }
    file.close();
    saveCountersToFile();
}

void loadPatientsFromFile() {
    ifstream file(PATIENTS_FILE, ios::binary);
    if (!file) {
        return; // File doesn't exist yet
    }
    
    if (file.read((char*)&patientCount, sizeof(int))) {
        for (int i = 0; i < patientCount; i++) {
            file.read((char*)&patients[i], sizeof(Patient));
            patientHash.insert(patients[i].patientId);
            
            // Add to visit history if needed
            visitHistory.push(patients[i].patientId);
        }
    }
    file.close();
}


void saveDoctorsToFile() {
    ofstream file(DOCTORS_FILE, ios::binary);
    if (!file) {
        cout << "Error saving doctors to file!\n";
        return;
    }
    
    file.write((char*)&doctorCount, sizeof(int));
    for (int i = 0; i < doctorCount; i++) {
        file.write((char*)&doctors[i], sizeof(Doctor));
    }
    file.close();
    saveCountersToFile();
}

void loadDoctorsFromFile() {
    ifstream file(DOCTORS_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&doctorCount, sizeof(int))) {
        for (int i = 0; i < doctorCount; i++) {
            file.read((char*)&doctors[i], sizeof(Doctor));
        }
    }
    file.close();
}

void saveRoomsToFile() {
    ofstream file(ROOMS_FILE, ios::binary);
    if (!file) {
        cout << "Error saving rooms to file!\n";
        return;
    }
    
    file.write((char*)&roomCount, sizeof(int));
    for (int i = 0; i < roomCount; i++) {
        file.write((char*)&rooms[i], sizeof(Room));
    }
    file.close();
    saveCountersToFile();
}

void syncRoomPatientData() {
    // First, clear all room occupancy
    for (int i = 0; i < roomCount; i++) {
        rooms[i].isOccupied = false;
        rooms[i].patientId = 0;
    }
    
    // Then set room occupancy based on admitted patients
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].isAdmitted && patients[i].roomNumber > 0) {
            // Find the room and mark it as occupied
            for (int j = 0; j < roomCount; j++) {
                if (rooms[j].roomNumber == patients[i].roomNumber) {
                    rooms[j].isOccupied = true;
                    rooms[j].patientId = patients[i].patientId;
                    break;
                }
            }
        }
    }
}

void loadRoomsFromFile() {
    ifstream file(ROOMS_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&roomCount, sizeof(int))) {
        for (int i = 0; i < roomCount; i++) {
            file.read((char*)&rooms[i], sizeof(Room));
        }
    }
    file.close();
    
    // Sync room occupancy with patient admission status
    syncRoomPatientData();
}

void saveMedicinesToFile() {
    ofstream file(MEDICINES_FILE, ios::binary);
    if (!file) {
        cout << "Error saving medicines to file!\n";
        return;
    }
    
    file.write((char*)&medicineCount, sizeof(int));
    for (int i = 0; i < medicineCount; i++) {
        file.write((char*)&medicines[i], sizeof(Medicine));
    }
    file.close();
    saveCountersToFile();
}

void loadMedicinesFromFile() {
    ifstream file(MEDICINES_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&medicineCount, sizeof(int))) {
        for (int i = 0; i < medicineCount; i++) {
            file.read((char*)&medicines[i], sizeof(Medicine));
        }
    }
    file.close();
}

void saveBillsToFile() {
    ofstream file(BILLS_FILE, ios::binary);
    if (!file) {
        cout << "Error saving bills to file!\n";
        return;
    }
    
    file.write((char*)&billCount, sizeof(int));
    for (int i = 0; i < billCount; i++) {
        file.write((char*)&bills[i], sizeof(Bill));
    }
    file.close();
    saveCountersToFile();
}

void loadBillsFromFile() {
    ifstream file(BILLS_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&billCount, sizeof(int))) {
        for (int i = 0; i < billCount; i++) {
            file.read((char*)&bills[i], sizeof(Bill));
        }
    }
    file.close();
}

void saveEmergenciesToFile() {
    ofstream file(EMERGENCIES_FILE, ios::binary);
    if (!file) {
        cout << "Error saving emergencies to file!\n";
        return;
    }
    
    file.write((char*)&emergencyCount, sizeof(int));
    for (int i = 0; i < emergencyCount; i++) {
        file.write((char*)&emergencies[i], sizeof(Emergency));
    }
    file.close();
    saveCountersToFile();
}

void loadEmergenciesFromFile() {
    ifstream file(EMERGENCIES_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&emergencyCount, sizeof(int))) {
        for (int i = 0; i < emergencyCount; i++) {
            file.read((char*)&emergencies[i], sizeof(Emergency));
        }
    }
    file.close();
}

void saveAmbulancesToFile() {
    ofstream file(AMBULANCES_FILE, ios::binary);
    if (!file) {
        cout << "Error saving ambulances to file!\n";
        return;
    }
    
    file.write((char*)&ambulanceCount, sizeof(int));
    for (int i = 0; i < ambulanceCount; i++) {
        file.write((char*)&ambulances[i], sizeof(Ambulance));
    }
    file.close();
    saveCountersToFile();
}

void loadAmbulancesFromFile() {
    ifstream file(AMBULANCES_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&ambulanceCount, sizeof(int))) {
        for (int i = 0; i < ambulanceCount; i++) {
            file.read((char*)&ambulances[i], sizeof(Ambulance));
        }
    }
    file.close();
}

void saveUsersToFile() {
    ofstream file(USERS_FILE, ios::binary);
    if (!file) {
        cout << "Error saving users to file!\n";
        return;
    }
    
    file.write((char*)&userCount, sizeof(int));
    for (int i = 0; i < userCount; i++) {
        file.write((char*)&users[i], sizeof(User));
    }
    file.close();
    saveCountersToFile();
}

void loadUsersFromFile() {
    ifstream file(USERS_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&userCount, sizeof(int))) {
        for (int i = 0; i < userCount; i++) {
            file.read((char*)&users[i], sizeof(User));
        }
    }
    file.close();
}

void PriorityQueue::saveAppointmentsToFile() {
    ofstream file(APPOINTMENTS_FILE, ios::binary);
    if (!file) {
        cout << "Error saving appointments to file!\n";
        return;
    }
    
    file.write((char*)&size, sizeof(int));
    for (int i = 0; i < size; i++) {
        file.write((char*)&appointments[i], sizeof(Appointment));
    }
    file.close();
}

void PriorityQueue::loadAppointmentsFromFile() {
    ifstream file(APPOINTMENTS_FILE, ios::binary);
    if (!file) {
        return;
    }
    
    if (file.read((char*)&size, sizeof(int))) {
        for (int i = 0; i < size; i++) {
            file.read((char*)&appointments[i], sizeof(Appointment));
        }
    }
    file.close();
}

void saveAllDataToFiles() {
    cout << "Saving all data to files...\n";
    savePatientsToFile();
    saveDoctorsToFile();
    saveRoomsToFile();
    saveMedicinesToFile();
    saveBillsToFile();
    saveEmergenciesToFile();
    saveAmbulancesToFile();
    saveUsersToFile();
    appointmentQueue.saveAppointmentsToFile();
    saveCountersToFile();
    cout << "All data saved successfully!\n";
}

void loadAllDataFromFiles() {
    cout << "Loading data from files...\n";
    loadCountersFromFile();
    loadUsersFromFile();
    loadPatientsFromFile();
    loadDoctorsFromFile();
    loadRoomsFromFile();
    loadMedicinesFromFile();
    loadBillsFromFile();
    loadEmergenciesFromFile();
    loadAmbulancesFromFile();
    appointmentQueue.loadAppointmentsFromFile();
    cout << "Data loaded successfully!\n";
}

// Utility functions
int getValidIntegerInput() {
    int input;
    while (true) {
        if (cin >> input) {
            // Clear any remaining characters in the input buffer
            cin.ignore(10000, '\n');
            return input;
        } else {
            cout << "Invalid input! Please enter a valid integer: ";
            cin.clear(); // Clear the error flag
            cin.ignore(10000, '\n'); // Discard invalid input
        }
    }
}

void stringCopy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int stringCompare(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return str1[i] - str2[i];
        }
        i++;
    }
    return str1[i] - str2[i];
}

int stringCompareIgnoreCase(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        char c1 = str1[i];
        char c2 = str2[i];
        
        // Convert to lowercase
        if (c1 >= 'A' && c1 <= 'Z') c1 = c1 + ('a' - 'A');
        if (c2 >= 'A' && c2 <= 'Z') c2 = c2 + ('a' - 'A');
        
        if (c1 != c2) {
            return c1 - c2;
        }
        i++;
    }
    
    char c1 = str1[i];
    char c2 = str2[i];
    if (c1 >= 'A' && c1 <= 'Z') c1 = c1 + ('a' - 'A');
    if (c2 >= 'A' && c2 <= 'Z') c2 = c2 + ('a' - 'A');
    
    return c1 - c2;
}

// Login System Functions
// Replace the initializeUsers() function with this fixed version:

void initializeUsers() {
    // Initialize default users - using individual field assignment
    users[0].username[0] = '\0'; stringCopy(users[0].username, "admin");
    users[0].password[0] = '\0'; stringCopy(users[0].password, "admin123");
    users[0].role[0] = '\0'; stringCopy(users[0].role, "Admin");
    users[0].isActive = true;
    
    users[1].username[0] = '\0'; stringCopy(users[1].username, "doctor1");
    users[1].password[0] = '\0'; stringCopy(users[1].password, "doc123");
    users[1].role[0] = '\0'; stringCopy(users[1].role, "Doctor");
    users[1].isActive = true;
    
    users[2].username[0] = '\0'; stringCopy(users[2].username, "nurse1");
    users[2].password[0] = '\0'; stringCopy(users[2].password, "nurse123");
    users[2].role[0] = '\0'; stringCopy(users[2].role, "Nurse");
    users[2].isActive = true;
    
    users[3].username[0] = '\0'; stringCopy(users[3].username, "reception");
    users[3].password[0] = '\0'; stringCopy(users[3].password, "rec123");
    users[3].role[0] = '\0'; stringCopy(users[3].role, "Receptionist");
    users[3].isActive = true;
    
    users[4].username[0] = '\0'; stringCopy(users[4].username, "emergency");
    users[4].password[0] = '\0'; stringCopy(users[4].password, "emer123");
    users[4].role[0] = '\0'; stringCopy(users[4].role, "Emergency");
    users[4].isActive = true;
    
    userCount = 5;
}

bool authenticateUser(const char* username, const char* password) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].isActive && 
            stringCompare(users[i].username, username) == 0 && 
            stringCompare(users[i].password, password) == 0) {
            stringCopy(currentUsername, users[i].username);
            stringCopy(currentUserRole, users[i].role);
            return true;
        }
    }
    return false;
}

bool hasPermission(const char* requiredRole) {
    // Admin has access to everything
    if (stringCompare(currentUserRole, "Admin") == 0) {
        return true;
    }
    
    // Check specific role permissions
    return stringCompare(currentUserRole, requiredRole) == 0;
}

void displayLoginMenu() {
    cout << "\n======= HOSPITAL MANAGEMENT SYSTEM =======\n";
    cout << "              LOGIN REQUIRED\n";
    cout << "==========================================\n";
    cout << "\nDefault Login Credentials:\n";
    cout << "Admin: admin/admin123\n";
    cout << "Doctor: doctor1/doc123\n";
    cout << "Nurse: nurse1/nurse123\n";
    cout << "Receptionist: reception/rec123\n";
    cout << "Emergency: emergency/emer123\n";
    cout << "==========================================\n";
}

bool performLogin() {
    char username[30], password[30];
    int attempts = 0;
    const int maxAttempts = 3;
    
    while (attempts < maxAttempts) {
        displayLoginMenu();
        
        cout << "\nEnter Username: ";
        cin >> username;
        
        cout << "Enter Password: ";
        cin >> password;
        
        if (authenticateUser(username, password)) {
            cout << "\nLogin Successful!\n";
            cout << "Welcome, " << currentUsername << " (" << currentUserRole << ")\n";
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            return true;
        } else {
            attempts++;
            cout << "\nInvalid credentials! ";
            cout << "Attempts remaining: " << (maxAttempts - attempts) << endl;
            
            if (attempts < maxAttempts) {
                cout << "Press Enter to try again...";
                cin.ignore();
                cin.get();
            }
        }
    }
    
    cout << "\nToo many failed attempts. Access denied!\n";
    return false;
}

void logout() {
    cout << "\nLogging out " << currentUsername << "...\n";
    stringCopy(currentUsername, "");
    stringCopy(currentUserRole, "");
    cout << "Logged out successfully!\n";
}

void initializeSystem() {
    // Initialize users first
    initializeUsers();
    
    // Initialize some sample data
    
    // Sample doctors - using individual field assignment
    doctors[0].doctorId = 1;
    stringCopy(doctors[0].name, "Dr. Smith");
    stringCopy(doctors[0].specialization, "Cardiology");
    stringCopy(doctors[0].phone, "1234567890");
    doctors[0].isAvailable = true;
    doctors[0].patientsAssigned = 0;
    
    doctors[1].doctorId = 2;
    stringCopy(doctors[1].name, "Dr. Johnson");
    stringCopy(doctors[1].specialization, "Neurology");
    stringCopy(doctors[1].phone, "1234567891");
    doctors[1].isAvailable = true;
    doctors[1].patientsAssigned = 0;
    
    doctors[2].doctorId = 3;
    stringCopy(doctors[2].name, "Dr. Brown");
    stringCopy(doctors[2].specialization, "Emergency");
    stringCopy(doctors[2].phone, "1234567892");
    doctors[2].isAvailable = true;
    doctors[2].patientsAssigned = 0;
    
    doctors[3].doctorId = 4;
    stringCopy(doctors[3].name, "Dr. Wilson");
    stringCopy(doctors[3].specialization, "Surgery");
    stringCopy(doctors[3].phone, "1234567893");
    doctors[3].isAvailable = true;
    doctors[3].patientsAssigned = 0;
    
    doctors[4].doctorId = 5;
    stringCopy(doctors[4].name, "Dr. Davis");
    stringCopy(doctors[4].specialization, "Emergency");
    stringCopy(doctors[4].phone, "1234567894");
    doctors[4].isAvailable = true;
    doctors[4].patientsAssigned = 0;
    
    doctorCount = 5;
    
    // Sample rooms
    for (int i = 0; i < 50; i++) {
        rooms[i].roomNumber = i + 1;
        if (i < 10) {
            stringCopy(rooms[i].roomType, "ICU");
            rooms[i].dailyCharge = 3000;
        } else if (i < 20) {
            stringCopy(rooms[i].roomType, "Emergency");
            rooms[i].dailyCharge = 2000;
        } else {
            stringCopy(rooms[i].roomType, "General");
            rooms[i].dailyCharge = 1000;
        }
        rooms[i].isOccupied = false;
        rooms[i].patientId = 0;
    }
    roomCount = 50;
    
    // Sample medicines - using individual field assignment
    medicines[0].medicineId = 1;
    stringCopy(medicines[0].name, "Paracetamol");
    medicines[0].quantity = 100;
    medicines[0].price = 50;
    stringCopy(medicines[0].expiryDate, "2025-12-31");
    
    medicines[1].medicineId = 2;
    stringCopy(medicines[1].name, "Aspirin");
    medicines[1].quantity = 50;
    medicines[1].price = 30;
    stringCopy(medicines[1].expiryDate, "2025-11-30");
    
    medicines[2].medicineId = 3;
    stringCopy(medicines[2].name, "Antibiotics");
    medicines[2].quantity = 75;
    medicines[2].price = 200;
    stringCopy(medicines[2].expiryDate, "2025-10-15");
    
    medicines[3].medicineId = 4;
    stringCopy(medicines[3].name, "Adrenaline");
    medicines[3].quantity = 25;
    medicines[3].price = 500;
    stringCopy(medicines[3].expiryDate, "2025-09-30");
    
    medicines[4].medicineId = 5;
    stringCopy(medicines[4].name, "Morphine");
    medicines[4].quantity = 15;
    medicines[4].price = 800;
    stringCopy(medicines[4].expiryDate, "2025-08-15");
    
    medicineCount = 5;
    
    // Sample ambulances - using individual field assignment
    ambulances[0].ambulanceId = 1;
    stringCopy(ambulances[0].driverName, "John Doe");
    stringCopy(ambulances[0].vehicleNumber, "AMB-001");
    ambulances[0].isAvailable = true;
    stringCopy(ambulances[0].currentLocation, "Hospital Parking");
    ambulances[0].emergencyId = 0;
    
    ambulances[1].ambulanceId = 2;
    stringCopy(ambulances[1].driverName, "Jane Smith");
    stringCopy(ambulances[1].vehicleNumber, "AMB-002");
    ambulances[1].isAvailable = true;
    stringCopy(ambulances[1].currentLocation, "Hospital Parking");
    ambulances[1].emergencyId = 0;
    
    ambulances[2].ambulanceId = 3;
    stringCopy(ambulances[2].driverName, "Mike Johnson");
    stringCopy(ambulances[2].vehicleNumber, "AMB-003");
    ambulances[2].isAvailable = true;
    stringCopy(ambulances[2].currentLocation, "Hospital Parking");
    ambulances[2].emergencyId = 0;
    
    ambulances[3].ambulanceId = 4;
    stringCopy(ambulances[3].driverName, "Sarah Wilson");
    stringCopy(ambulances[3].vehicleNumber, "AMB-004");
    ambulances[3].isAvailable = true;
    stringCopy(ambulances[3].currentLocation, "Hospital Parking");
    ambulances[3].emergencyId = 0;
    
    ambulances[4].ambulanceId = 5;
    stringCopy(ambulances[4].driverName, "David Brown");
    stringCopy(ambulances[4].vehicleNumber, "AMB-005");
    ambulances[4].isAvailable = true;
    stringCopy(ambulances[4].currentLocation, "Hospital Parking");
    ambulances[4].emergencyId = 0;
    
    ambulanceCount = 5;
}

// Patient management functions
void addPatient() {
    if (!hasPermission("Admin") && !hasPermission("Receptionist") && !hasPermission("Nurse")) {
        cout << "Access denied! You don't have permission to add patients.\n";
        return;
    }
    
    if (patientCount >= MAX_PATIENTS) {
        cout << "Maximum patients limit reached!\n";
        return;
    }
    
    Patient newPatient;
    newPatient.patientId = patientCount + 1;
    
    cout << "\n--- Add New Patient ---\n";
    cout << "Enter patient name: ";
    cin.ignore();
    cin.getline(newPatient.name, 50);
    
    cout << "Enter age: ";
    newPatient.age = getValidIntegerInput();
    
    cout << "Enter gender: ";
    cin >> newPatient.gender;
    
    cout << "Enter phone: ";
    cin >> newPatient.phone;
    
    cout << "Enter address: ";
    cin.ignore();
    cin.getline(newPatient.address, 100);
    
    cout << "Enter disease: ";
    cin.getline(newPatient.disease, 50);
    
    newPatient.isAdmitted = false;
    newPatient.roomNumber = 0;
    newPatient.doctorId = 0;
    
    patients[patientCount] = newPatient;
    patientHash.insert(newPatient.patientId);
    visitHistory.push(newPatient.patientId);
    patientCount++;
    
    // Save to file
    savePatientsToFile();
    
    cout << "Patient added successfully! Patient ID: " << newPatient.patientId << endl;
}

void searchPatient() {
    int searchId;
    cout << "\nEnter Patient ID to search: ";
    searchId = getValidIntegerInput();
    
    if (patientHash.search(searchId)) {
        for (int i = 0; i < patientCount; i++) {
            if (patients[i].patientId == searchId) {
                cout << "\n--- Patient Found ---\n";
                cout << "ID: " << patients[i].patientId << endl;
                cout << "Name: " << patients[i].name << endl;
                cout << "Age: " << patients[i].age << endl;
                cout << "Gender: " << patients[i].gender << endl;
                cout << "Phone: " << patients[i].phone << endl;
                cout << "Disease: " << patients[i].disease << endl;
                cout << "Admitted: " << (patients[i].isAdmitted ? "Yes" : "No") << endl;
                if (patients[i].isAdmitted) {
                    cout << "Room Number: " << patients[i].roomNumber << endl;
                }
                return;
            }
        }
    } else {
        cout << "Patient not found!\n";
    }
}

void admitPatient() {
    if (!hasPermission("Admin") && !hasPermission("Doctor") && !hasPermission("Nurse")) {
        cout << "Access denied! You don't have permission to admit patients.\n";
        return;
    }
    
    int patientId;
    cout << "\nEnter Patient ID to admit: ";
    patientId = getValidIntegerInput();
    
    // Find patient
    int patientIndex = -1;
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].patientId == patientId) {
            patientIndex = i;
            break;
        }
    }
    
    if (patientIndex == -1) {
        cout << "Patient not found!\n";
        return;
    }
    
    if (patients[patientIndex].isAdmitted) {
        cout << "Patient is already admitted!\n";
        return;
    }
    
    // Find available room
    int roomIndex = -1;
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isOccupied) {
            roomIndex = i;
            break;
        }
    }
    
    if (roomIndex == -1) {
        cout << "No rooms available!\n";
        return;
    }
    
    // Admit patient
    patients[patientIndex].isAdmitted = true;
    patients[patientIndex].roomNumber = rooms[roomIndex].roomNumber;
    rooms[roomIndex].isOccupied = true;
    rooms[roomIndex].patientId = patientId;
    
    // Save to files
    savePatientsToFile();
    saveRoomsToFile();
    
    cout << "Patient admitted successfully! Room Number: " << rooms[roomIndex].roomNumber << endl;
}

void dischargePatient() {
    if (!hasPermission("Admin") && !hasPermission("Doctor")) {
        cout << "Access denied! You don't have permission to discharge patients.\n";
        return;
    }
    
    int patientId;
    cout << "\nEnter Patient ID to discharge: ";
    patientId = getValidIntegerInput();
    
    // Find patient
    int patientIndex = -1;
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].patientId == patientId) {
            patientIndex = i;
            break;
        }
    }
    
    if (patientIndex == -1) {
        cout << "Patient not found!\n";
        return;
    }
    
    if (!patients[patientIndex].isAdmitted) {
        cout << "Patient is not admitted!\n";
        return;
    }
    
    // Find and free room
    int roomNumber = patients[patientIndex].roomNumber;
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber) {
            rooms[i].isOccupied = false;
            rooms[i].patientId = 0;
            break;
        }
    }
    
    patients[patientIndex].isAdmitted = false;
    patients[patientIndex].roomNumber = 0;
    
    // Save to files
    savePatientsToFile();
    saveRoomsToFile();
    
    cout << "Patient discharged successfully!\n";
}


// Appointment functions
void scheduleAppointment() {
    if (!hasPermission("Admin") && !hasPermission("Receptionist") && !hasPermission("Doctor")) {
        cout << "Access denied! You don't have permission to schedule appointments.\n";
        return;
    }
    
    if (appointmentQueue.size >= MAX_APPOINTMENTS) {
        cout << "Appointment queue is full!\n";
        return;
    }
    
    Appointment newApp;
    newApp.appointmentId = appointmentQueue.size + 1;
    
    cout << "\n--- Schedule Appointment ---\n";
    cout << "Enter Patient ID: ";
    newApp.patientId = getValidIntegerInput();
    
    cout << "Enter Doctor ID: ";
    newApp.doctorId = getValidIntegerInput();
    
    cout << "Enter date (DD-MM-YYYY): ";
    cin >> newApp.date;
    
    cout << "Enter time (HH:MM): ";
    cin >> newApp.time;
    
    cout << "Enter priority (1=Emergency, 2=Urgent, 3=Normal): ";
    newApp.priority = getValidIntegerInput();
    
    newApp.isCompleted = false;
    
    appointmentQueue.insert(newApp);
    cout << "Appointment scheduled successfully! Appointment ID: " << newApp.appointmentId << endl;
}

void processNextAppointment() {
    if (!hasPermission("Admin") && !hasPermission("Doctor") && !hasPermission("Nurse")) {
        cout << "Access denied! You don't have permission to process appointments.\n";
        return;
    }
    
    Appointment nextApp = appointmentQueue.extractMin();
    if (nextApp.appointmentId == 0) {
        cout << "No appointments in queue!\n";
        return;
    }
    
    cout << "\n--- Processing Appointment ---\n";
    cout << "Appointment ID: " << nextApp.appointmentId << endl;
    cout << "Patient ID: " << nextApp.patientId << endl;
    cout << "Doctor ID: " << nextApp.doctorId << endl;
    cout << "Date: " << nextApp.date << endl;
    cout << "Time: " << nextApp.time << endl;
    cout << "Priority: " << nextApp.priority << endl;
    cout << "Appointment processed successfully!\n";
}

// Doctor management
void addDoctor() {
    if (!hasPermission("Admin")) {
        cout << "Access denied! You don't have permission to add doctors.\n";
        return;
    }
    
    if (doctorCount >= MAX_DOCTORS) {
        cout << "Maximum doctors limit reached!\n";
        return;
    }
    
    Doctor newDoctor;
    newDoctor.doctorId = doctorCount + 1;
    
    cout << "\n--- Add New Doctor ---\n";
    cout << "Enter doctor name: ";
    cin.ignore();
    cin.getline(newDoctor.name, 50);
    
    cout << "Enter specialization: ";
    cin.getline(newDoctor.specialization, 50);
    
    cout << "Enter phone: ";
    cin.getline(newDoctor.phone, 15);
    
    newDoctor.isAvailable = true;
    newDoctor.patientsAssigned = 0;
    
    doctors[doctorCount] = newDoctor;
    doctorCount++;
    
    // Save to file
    saveDoctorsToFile();
    
    cout << "Doctor added successfully! Doctor ID: " << newDoctor.doctorId << endl;
}

void updateDoctor() {
    if (!hasPermission("Admin")) {
        cout << "Access denied! You don't have permission to update doctor information.\n";
        return;
    }
    
    int doctorId;
    cout << "\nEnter Doctor ID to update: ";
    doctorId = getValidIntegerInput();
    
    // Find doctor
    int doctorIndex = -1;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].doctorId == doctorId) {
            doctorIndex = i;
            break;
        }
    }
    
    if (doctorIndex == -1) {
        cout << "Doctor not found!\n";
        return;
    }
    
    cout << "\n--- Current Doctor Information ---\n";
    cout << "Name: " << doctors[doctorIndex].name << endl;
    cout << "Specialization: " << doctors[doctorIndex].specialization << endl;
    cout << "Phone: " << doctors[doctorIndex].phone << endl;
    cout << "Available: " << (doctors[doctorIndex].isAvailable ? "Yes" : "No") << endl;
    
    int updateChoice;
    cout << "\n--- What would you like to update? ---\n";
    cout << "1. Name\n";
    cout << "2. Specialization\n";
    cout << "3. Phone\n";
    cout << "4. Availability Status\n";
    cout << "5. Cancel\n";
    cout << "Enter choice: ";
    cin >> updateChoice;
    
    switch(updateChoice) {
        case 1:
            cout << "Enter new name: ";
            cin.ignore();
            cin.getline(doctors[doctorIndex].name, 50);
            break;
        case 2:
            cout << "Enter new specialization: ";
            cin.ignore();
            cin.getline(doctors[doctorIndex].specialization, 50);
            break;
        case 3:
            cout << "Enter new phone: ";
            cin.ignore();
            cin.getline(doctors[doctorIndex].phone, 15);
            break;
        case 4: {
            char availability;
            cout << "Is doctor available? (y/n): ";
            cin >> availability;
            doctors[doctorIndex].isAvailable = (availability == 'y' || availability == 'Y');
            break;
        }
        case 5:
            cout << "Update cancelled.\n";
            return;
        default:
            cout << "Invalid choice!\n";
            return;
    }
    
    // Save to file
    saveDoctorsToFile();
    
    cout << "Doctor information updated successfully!\n";
}


void searchDoctor() {
    int searchId;
    cout << "\nEnter Doctor ID to search: ";
    searchId = getValidIntegerInput();
    
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].doctorId == searchId) {
            cout << "\n--- Doctor Found ---\n";
            cout << "ID: " << doctors[i].doctorId << endl;
            cout << "Name: " << doctors[i].name << endl;
            cout << "Specialization: " << doctors[i].specialization << endl;
            cout << "Phone: " << doctors[i].phone << endl;
            cout << "Available: " << (doctors[i].isAvailable ? "Yes" : "No") << endl;
            cout << "Patients Assigned: " << doctors[i].patientsAssigned << endl;
            return;
        }
    }
    cout << "Doctor not found!\n";
}

void displayDoctors() {
    cout << "\n--- Available Doctors ---\n";
    bool hasAvailable = false;
    
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].isAvailable) {
            hasAvailable = true;
            cout << "ID: " << doctors[i].doctorId 
                 << ", Name: " << doctors[i].name
                 << ", Specialization: " << doctors[i].specialization
                 << ", Phone: " << doctors[i].phone
                 << ", Patients Assigned: " << doctors[i].patientsAssigned
                  << ", Availability: " << (doctors[i].isAvailable ? "Yes" : "No") << endl;
        }
    }
    
    if (!hasAvailable) {
        cout << "No doctors are currently available.\n";
    }
}

// Room management
void displayRoomStatus() {
    cout << "\n--- Room Status ---\n";
    int occupied = 0;
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].isOccupied) {
            occupied++;
            cout << "Room " << rooms[i].roomNumber 
                 << " - Occupied by Patient ID: " << rooms[i].patientId << endl;
        }
    }
    cout << "Total Rooms: " << roomCount << endl;
    cout << "Occupied: " << occupied << endl;
    cout << "Available: " << (roomCount - occupied) << endl;
}

// Medicine inventory
void displayMedicineInventory() {
    cout << "\n--- Medicine Inventory ---\n";
    for (int i = 0; i < medicineCount; i++) {
        cout << "ID: " << medicines[i].medicineId
             << ", Name: " << medicines[i].name
             << ", Quantity: " << medicines[i].quantity
             << ", Price: " << medicines[i].price
             << ", Expiry: " << medicines[i].expiryDate << endl;
    }
}

void updateMedicineStock() {
    if (!hasPermission("Admin") && !hasPermission("Nurse")) {
        cout << "Access denied! You don't have permission to update medicine stock.\n";
        return;
    }
    
    int medicineId, newQuantity;
    cout << "\nEnter Medicine ID to update: ";
    medicineId = getValidIntegerInput();
    
    for (int i = 0; i < medicineCount; i++) {
        if (medicines[i].medicineId == medicineId) {
            cout << "Current quantity: " << medicines[i].quantity << endl;
            cout << "Enter new quantity: ";
            cin >> newQuantity;
            medicines[i].quantity = newQuantity;
            
            // Save to file
            saveMedicinesToFile();
            
            cout << "Medicine stock updated successfully!\n";
            return;
        }
    }
    cout << "Medicine not found!\n";
}

// Billing system
void generateBill() {
    if (!hasPermission("Admin") && !hasPermission("Receptionist")) {
        cout << "Access denied! You don't have permission to generate bills.\n";
        return;
    }
    
    int patientId;
    cout << "\nEnter Patient ID for billing: ";
    patientId = getValidIntegerInput();
    
    // Find patient
    int patientIndex = -1;
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].patientId == patientId) {
            patientIndex = i;
            break;
        }
    }
    
    if (patientIndex == -1) {
        cout << "Patient not found!\n";
        return;
    }
    
    Bill newBill;
    newBill.billId = billCount + 1;
    newBill.patientId = patientId;
    
    // Check if patient was involved in emergency
    bool hasEmergency = false;
    char emergencyType[50] = "";
    char severity[20] = "";
    
    for (int i = 0; i < emergencyCount; i++) {
        if (emergencies[i].patientId == patientId) {
            hasEmergency = true;
            stringCopy(emergencyType, emergencies[i].emergencyType);
            stringCopy(severity, emergencies[i].severity);
            break;
        }
    }
    
    // Calculate charges based on emergency or regular treatment
    if (hasEmergency) {
        cout << "\n--- Emergency Case Detected ---\n";
        cout << "Emergency Type: " << emergencyType << endl;
        cout << "Severity: " << severity << endl;
        
        // Emergency consultation fees based on severity
        if (stringCompareIgnoreCase(severity, "critical") == 0) {
            newBill.consultationFee = 2000;
        } else if (stringCompareIgnoreCase(severity, "high") == 0) {
            newBill.consultationFee = 1500;
        } else if (stringCompareIgnoreCase(severity, "medium") == 0) {
            newBill.consultationFee = 1000;
        } else {
            newBill.consultationFee = 700;
        }
        
        // Emergency medicine charges
        newBill.medicineCharges = 500;
        
        // Ambulance charges
        newBill.medicineCharges += 800; // Using medicine charges field for total additional charges including ambulance
        
    } else {
        // Regular consultation
        newBill.consultationFee = 500;
        newBill.medicineCharges = 200;
    }
    
    // Room charges
    newBill.roomCharges = 0;
    if (patients[patientIndex].isAdmitted) {
        int roomNumber = patients[patientIndex].roomNumber;
        for (int i = 0; i < roomCount; i++) {
            if (rooms[i].roomNumber == roomNumber) {
                newBill.roomCharges = rooms[i].dailyCharge;
                break;
            }
        }
    }
    
    newBill.totalAmount = newBill.consultationFee + newBill.roomCharges + newBill.medicineCharges;
    newBill.isPaid = false;
    
    bills[billCount] = newBill;
    billCount++;
    
    // Save to file
    saveBillsToFile();
    
    cout << "\n--- Bill Generated ---\n";
    cout << "Bill ID: " << newBill.billId << endl;
    cout << "Patient ID: " << newBill.patientId << endl;
    cout << "Patient Name: " << patients[patientIndex].name << endl;
    if (hasEmergency) {
        cout << "Bill Type: EMERGENCY" << endl;
        cout << "Emergency Type: " << emergencyType << endl;
        cout << "Severity: " << severity << endl;
    } else {
        cout << "Bill Type: REGULAR" << endl;
    }
    cout << "Consultation Fee: " << newBill.consultationFee << endl;
    cout << "Room Charges: " << newBill.roomCharges << endl;
    if (hasEmergency) {
        cout << "Emergency Services & Medicine: " << newBill.medicineCharges << endl;
    } else {
        cout << "Medicine Charges: " << newBill.medicineCharges << endl;
    }
    cout << "Total Amount: " << newBill.totalAmount << endl;
    cout << "Payment Status: " << (newBill.isPaid ? "PAID" : "PENDING") << endl;
}


// Emergency Management System
void reportEmergency() {
    if (!hasPermission("Admin") && !hasPermission("Emergency") && !hasPermission("Doctor") && !hasPermission("Nurse")) {
        cout << "Access denied! You don't have permission to report emergencies.\n";
        return;
    }
    
    if (emergencyCount >= MAX_EMERGENCIES) {
        cout << "Emergency system is full!\n";
        return;
    }
    
    Emergency newEmergency;
    newEmergency.emergencyId = emergencyCount + 1;
    
    cout << "\n--- Report Emergency ---\n";
    cout << "Enter Patient ID (0 if new patient): ";
    newEmergency.patientId = getValidIntegerInput();
    
    // Handle new patient creation
    if (newEmergency.patientId == 0) {
        if (patientCount >= MAX_PATIENTS) {
            cout << "Cannot create new patient - maximum limit reached!\n";
            return;
        }
        
        Patient newPatient;
        newPatient.patientId = patientCount + 1;
        
        cout << "\n--- Creating New Emergency Patient ---\n";
        cout << "Enter patient name: ";
        cin.ignore();
        cin.getline(newPatient.name, 50);
        
        cout << "Enter age: ";
        cin >> newPatient.age;
        
        cout << "Enter gender: ";
        cin >> newPatient.gender;
        
        cout << "Enter phone: ";
        cin >> newPatient.phone;
        
        cout << "Enter address: ";
        cin.ignore();
        cin.getline(newPatient.address, 100);
        
        // Set emergency as disease initially
        stringCopy(newPatient.disease, "Emergency Case");
        
        newPatient.isAdmitted = false;
        newPatient.roomNumber = 0;
        newPatient.doctorId = 0;
        
        // Add patient to array and update counter
        patients[patientCount] = newPatient;
        patientHash.insert(newPatient.patientId);
        visitHistory.push(newPatient.patientId);
        patientCount++;
        
        // Save patient data
        savePatientsToFile();
        
        // Update emergency with new patient ID
        newEmergency.patientId = newPatient.patientId;
        
        cout << "New patient created with ID: " << newPatient.patientId << endl;
    } else {
        // Verify existing patient ID
        bool patientExists = false;
        for (int i = 0; i < patientCount; i++) {
            if (patients[i].patientId == newEmergency.patientId) {
                patientExists = true;
                break;
            }
        }
        
        if (!patientExists) {
            cout << "Patient ID not found! Please enter a valid Patient ID or use 0 for new patient.\n";
            return;
        }
    }
    
    cout << "Enter emergency type (Accident/Heart Attack/Stroke/Burns/Other): ";
    cin.ignore();
    cin.getline(newEmergency.emergencyType, 50);
    
    cout << "Enter severity (Critical/High/Medium/Low): ";
    cin.getline(newEmergency.severity, 20);
    
    cout << "Enter location: ";
    cin.getline(newEmergency.location, 100);
    
    cout << "Enter reported time (HH:MM): ";
    cin.getline(newEmergency.reportedTime, 20);
    
    cout << "Enter notes: ";
    cin.getline(newEmergency.notes, 200);
    
    newEmergency.ambulanceId = 0;
    newEmergency.isResolved = false;
    newEmergency.assignedDoctorId = 0;
    
    emergencies[emergencyCount] = newEmergency;
    emergencyCount++;
    
    // Save to file
    saveEmergenciesToFile();
    
    cout << "Emergency reported successfully! Emergency ID: " << newEmergency.emergencyId << endl;
    cout << "Patient ID: " << newEmergency.patientId << endl;
    
    // Auto-assign ambulance if available
    assignAmbulance(newEmergency.emergencyId);
    
    // Auto-assign emergency doctor if available
    assignEmergencyDoctor(newEmergency.emergencyId);
}

void assignAmbulance(int emergencyId) {
    // Find available ambulance
    int ambulanceIndex = -1;
    for (int i = 0; i < ambulanceCount; i++) {
        if (ambulances[i].isAvailable) {
            ambulanceIndex = i;
            break;
        }
    }
    
    if (ambulanceIndex == -1) {
        cout << "No ambulances available at the moment!\n";
        return;
    }
    
    // Find emergency
    for (int i = 0; i < emergencyCount; i++) {
        if (emergencies[i].emergencyId == emergencyId) {
            emergencies[i].ambulanceId = ambulances[ambulanceIndex].ambulanceId;
            ambulances[ambulanceIndex].isAvailable = false;
            ambulances[ambulanceIndex].emergencyId = emergencyId;
            stringCopy(ambulances[ambulanceIndex].currentLocation, emergencies[i].location);
            
            cout << "Ambulance " << ambulances[ambulanceIndex].ambulanceId 
                 << " assigned to emergency " << emergencyId << endl;
            cout << "Driver: " << ambulances[ambulanceIndex].driverName << endl;
            cout << "Vehicle: " << ambulances[ambulanceIndex].vehicleNumber << endl;
            break;
        }
    }
}

void assignEmergencyDoctor(int emergencyId) {
    // Static variable to keep track of last assigned doctor for round-robin
    static int lastAssignedIndex = -1;
    
    // Find available emergency doctor using round-robin
    int doctorIndex = -1;
    int startIndex = (lastAssignedIndex + 1) % doctorCount;
    
    // First pass: look for emergency doctors
    for (int i = 0; i < doctorCount; i++) {
        int currentIndex = (startIndex + i) % doctorCount;
        if (doctors[currentIndex].isAvailable && 
            stringCompareIgnoreCase(doctors[currentIndex].specialization, "emergency") == 0) {
            doctorIndex = currentIndex;
            lastAssignedIndex = currentIndex;
            break;
        }
    }
    
    // Second pass: if no emergency doctors, look for surgery doctors
    if (doctorIndex == -1) {
        for (int i = 0; i < doctorCount; i++) {
            int currentIndex = (startIndex + i) % doctorCount;
            if (doctors[currentIndex].isAvailable && 
                stringCompareIgnoreCase(doctors[currentIndex].specialization, "surgery") == 0) {
                doctorIndex = currentIndex;
                lastAssignedIndex = currentIndex;
                break;
            }
        }
    }
    
    // Third pass: if still no doctor found, assign any available doctor
    if (doctorIndex == -1) {
        for (int i = 0; i < doctorCount; i++) {
            int currentIndex = (startIndex + i) % doctorCount;
            if (doctors[currentIndex].isAvailable) {
                doctorIndex = currentIndex;
                lastAssignedIndex = currentIndex;
                break;
            }
        }
    }
    
    if (doctorIndex == -1) {
        cout << "No doctors available at the moment!\n";
        return;
    }
    
    // Assign doctor to emergency
    for (int i = 0; i < emergencyCount; i++) {
        if (emergencies[i].emergencyId == emergencyId) {
            emergencies[i].assignedDoctorId = doctors[doctorIndex].doctorId;
            doctors[doctorIndex].patientsAssigned++;
            
            cout << doctors[doctorIndex].name 
                 << " (" << doctors[doctorIndex].specialization << ")"
                 << " assigned to emergency " << emergencyId << endl;
            break;
        }
    }
}

void displayActiveEmergencies() {
    cout << "\n--- Active Emergencies ---\n";
    bool hasActive = false;
    
    for (int i = 0; i < emergencyCount; i++) {
        if (!emergencies[i].isResolved) {
            hasActive = true;
            cout << "Emergency ID: " << emergencies[i].emergencyId << endl;
            cout << "Patient ID: " << emergencies[i].patientId << endl;
            cout << "Type: " << emergencies[i].emergencyType << endl;
            cout << "Severity: " << emergencies[i].severity << endl;
            cout << "Location: " << emergencies[i].location << endl;
            cout << "Time: " << emergencies[i].reportedTime << endl;
            cout << "Ambulance ID: " << emergencies[i].ambulanceId << endl;
            cout << "Assigned Doctor ID: " << emergencies[i].assignedDoctorId << endl;
            cout << "Notes: " << emergencies[i].notes << endl;
            cout << "------------------------\n";
        }
    }
    
    if (!hasActive) {
        cout << "No active emergencies at the moment.\n";
    }
}

void resolveEmergency() {
    if (!hasPermission("Admin") && !hasPermission("Emergency") && !hasPermission("Doctor")) {
        cout << "Access denied! You don't have permission to resolve emergencies.\n";
        return;
    }
    
    int emergencyId;
    cout << "\nEnter Emergency ID to resolve: ";
    emergencyId = getValidIntegerInput();
    
    // Find emergency
    int emergencyIndex = -1;
    for (int i = 0; i < emergencyCount; i++) {
        if (emergencies[i].emergencyId == emergencyId && !emergencies[i].isResolved) {
            emergencyIndex = i;
            break;
        }
    }
    
    if (emergencyIndex == -1) {
        cout << "Active emergency not found!\n";
        return;
    }
    
    // Mark emergency as resolved
    emergencies[emergencyIndex].isResolved = true;
    
    // Free up ambulance
    int ambulanceId = emergencies[emergencyIndex].ambulanceId;
    for (int i = 0; i < ambulanceCount; i++) {
        if (ambulances[i].ambulanceId == ambulanceId) {
            ambulances[i].isAvailable = true;
            ambulances[i].emergencyId = 0;
            stringCopy(ambulances[i].currentLocation, "Hospital Parking");
            break;
        }
    }
    
    // Free up doctor
    int doctorId = emergencies[emergencyIndex].assignedDoctorId;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].doctorId == doctorId) {
            doctors[i].patientsAssigned--;
            break;
        }
    }
    
    // Save to files
    saveEmergenciesToFile();
    saveAmbulancesToFile();
    saveDoctorsToFile();
    
    cout << "Emergency resolved successfully!\n";
    cout << "Ambulance and doctor have been freed up.\n";
    
    // Check if patient needs admission and is not already admitted
    int patientId = emergencies[emergencyIndex].patientId;
    bool patientAlreadyAdmitted = false;
    
    if (patientId > 0) {
        // Check if patient is already admitted
        for (int i = 0; i < patientCount; i++) {
            if (patients[i].patientId == patientId && patients[i].isAdmitted) {
                patientAlreadyAdmitted = true;
                cout << "Patient is already admitted in Room " << patients[i].roomNumber << endl;
                break;
            }
        }
        
        if (!patientAlreadyAdmitted) {
            char admitChoice;
            cout << "Does patient need admission? (y/n): ";
            cin >> admitChoice;
            
            if (admitChoice == 'y' || admitChoice == 'Y') {
                // Find emergency room
                int roomIndex = -1;
                for (int i = 0; i < roomCount; i++) {
                    if (!rooms[i].isOccupied && stringCompareIgnoreCase(rooms[i].roomType, "emergency") == 0) {
                        roomIndex = i;
                        break;
                    }
                }
                
                if (roomIndex != -1) {
                    // Find patient and admit
                    for (int i = 0; i < patientCount; i++) {
                        if (patients[i].patientId == patientId) {
                            patients[i].isAdmitted = true;
                            patients[i].roomNumber = rooms[roomIndex].roomNumber;
                            rooms[roomIndex].isOccupied = true;
                            rooms[roomIndex].patientId = patientId;
                            
                            // Save to files
                            savePatientsToFile();
                            saveRoomsToFile();
                            
                            cout << "Patient admitted to Emergency Room " << rooms[roomIndex].roomNumber << endl;
                            break;
                        }
                    }
                } else {
                    cout << "No emergency rooms available for admission!\n";
                }
            }
        }
    }
}


void displayAmbulanceStatus() {
    cout << "\n--- Ambulance Fleet Status ---\n";
    int available = 0;
    
    for (int i = 0; i < ambulanceCount; i++) {
        cout << "Ambulance ID: " << ambulances[i].ambulanceId << endl;
        cout << "Driver: " << ambulances[i].driverName << endl;
        cout << "Vehicle: " << ambulances[i].vehicleNumber << endl;
        cout << "Status: " << (ambulances[i].isAvailable ? "Available" : "On Duty") << endl;
        cout << "Location: " << ambulances[i].currentLocation << endl;
        
        if (!ambulances[i].isAvailable) {
            cout << "Assigned Emergency ID: " << ambulances[i].emergencyId << endl;
        } else {
            available++;
        }
        cout << "------------------------\n";
    }
    
    cout << "Total Ambulances: " << ambulanceCount << endl;
    cout << "Available: " << available << endl;
    cout << "On Duty: " << (ambulanceCount - available) << endl;
}

void emergencyStatistics() {
    cout << "\n--- Emergency Statistics ---\n";
    
    int totalEmergencies = emergencyCount;
    int activeEmergencies = 0;
    int resolvedEmergencies = 0;
    int criticalCases = 0;
    int highPriorityCases = 0;
    
    for (int i = 0; i < emergencyCount; i++) {
        if (emergencies[i].isResolved) {
            resolvedEmergencies++;
        } else {
            activeEmergencies++;
        }
        
        if (stringCompare(emergencies[i].severity, "Critical") == 0) {
            criticalCases++;
        } else if (stringCompare(emergencies[i].severity, "High") == 0) {
            highPriorityCases++;
        }
    }
    
    cout << "Total Emergencies Reported: " << totalEmergencies << endl;
    cout << "Active Emergencies: " << activeEmergencies << endl;
    cout << "Resolved Emergencies: " << resolvedEmergencies << endl;
    cout << "Critical Cases: " << criticalCases << endl;
    cout << "High Priority Cases: " << highPriorityCases << endl;
    
    // Ambulance statistics
    int availableAmbulances = 0;
    for (int i = 0; i < ambulanceCount; i++) {
        if (ambulances[i].isAvailable) {
            availableAmbulances++;
        }
    }
    
    cout << "Available Ambulances: " << availableAmbulances << "/" << ambulanceCount << endl;
    
    // Emergency doctor statistics
    int emergencyDoctors = 0;
    for (int i = 0; i < doctorCount; i++) {
        if (stringCompare(doctors[i].specialization, "Emergency") == 0) {
            emergencyDoctors++;
        }
    }
    
    cout << "Emergency Doctors: " << emergencyDoctors << endl;
}

void searchEmergencyByType() {
    char searchType[50];
    cout << "\nEnter emergency type to search: ";
    cin.getline(searchType, 50);
    
    cout << "\n--- Emergencies of Type: " << searchType << " ---\n";
    bool found = false;
    
    for (int i = 0; i < emergencyCount; i++) {
        // Convert both strings to lowercase for comparison
        char emergencyTypeLower[50];
        char searchTypeLower[50];
        
        // Convert emergency type to lowercase
        int j = 0;
        while (emergencies[i].emergencyType[j] != '\0') {
            if (emergencies[i].emergencyType[j] >= 'A' && emergencies[i].emergencyType[j] <= 'Z') {
                emergencyTypeLower[j] = emergencies[i].emergencyType[j] + ('a' - 'A');
            } else {
                emergencyTypeLower[j] = emergencies[i].emergencyType[j];
            }
            j++;
        }
        emergencyTypeLower[j] = '\0';
        
        // Convert search type to lowercase
        j = 0;
        while (searchType[j] != '\0') {
            if (searchType[j] >= 'A' && searchType[j] <= 'Z') {
                searchTypeLower[j] = searchType[j] + ('a' - 'A');
            } else {
                searchTypeLower[j] = searchType[j];
            }
            j++;
        }
        searchTypeLower[j] = '\0';
        
        // Check if searchType is a substring of emergencyType
        bool isSubstring = false;
        int emergencyLen = 0;
        int searchLen = 0;
        
        // Calculate lengths
        while (emergencyTypeLower[emergencyLen] != '\0') emergencyLen++;
        while (searchTypeLower[searchLen] != '\0') searchLen++;
        
        // Substring search
        for (int k = 0; k <= emergencyLen - searchLen; k++) {
            bool match = true;
            for (int l = 0; l < searchLen; l++) {
                if (emergencyTypeLower[k + l] != searchTypeLower[l]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                isSubstring = true;
                break;
            }
        }
        
        if (isSubstring) {
            found = true;
            cout << "Emergency ID: " << emergencies[i].emergencyId << endl;
            cout << "Patient ID: " << emergencies[i].patientId << endl;
            cout << "Emergency Type: " << emergencies[i].emergencyType << endl;
            cout << "Severity: " << emergencies[i].severity << endl;
            cout << "Status: " << (emergencies[i].isResolved ? "Resolved" : "Active") << endl;
            cout << "Location: " << emergencies[i].location << endl;
            cout << "Time: " << emergencies[i].reportedTime << endl;
            cout << "------------------------\n";
        }
    }
    
    if (!found) {
        cout << "No emergencies found containing: " << searchType << endl;
    }
}

// Main menu functions
// Replace the displayMainMenu() function with this role-specific version:
void displayMainMenu() {
    cout << "\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n";
    cout << "Logged in as: " << currentUsername << " (" << currentUserRole << ")\n";
    cout << "================================================\n";
    
    if (stringCompare(currentUserRole, "Admin") == 0) {
        cout << "1. Patient Management\n";
        cout << "2. Appointment Management\n";
        cout << "3. Doctor Management\n";
        cout << "4. Room Management\n";
        cout << "5. Medicine Inventory\n";
        cout << "6. Billing System\n";
        cout << "7. Emergency Management\n";
        cout << "8. Reports\n";
        cout << "9. Logout\n";
        cout << "10. Exit\n";
    }
    else if (stringCompare(currentUserRole, "Doctor") == 0) {
        cout << "1. Patient Management\n";
        cout << "2. Appointment Management\n";
        cout << "3. View Doctor Schedule\n";
        cout << "4. Emergency Management\n";
        cout << "5. Reports\n";
        cout << "6. Logout\n";
        cout << "7. Exit\n";
    }
    else if (stringCompare(currentUserRole, "Nurse") == 0) {
        cout << "1. Patient Management\n";
        cout << "2. Medicine Inventory\n";
        cout << "3. Room Management\n";
        cout << "4. Emergency Management\n";
        cout << "5. Reports\n";
        cout << "6. Logout\n";
        cout << "7. Exit\n";
    }
    else if (stringCompare(currentUserRole, "Receptionist") == 0) {
        cout << "1. Patient Management\n";
        cout << "2. Appointment Management\n";
        cout << "3. Billing System\n";
        cout << "4. Room Status\n";
        cout << "5. Reports\n";
        cout << "6. Logout\n";
        cout << "7. Exit\n";
    }
    else if (stringCompare(currentUserRole, "Emergency") == 0) {
        cout << "1. Emergency Management\n";
        cout << "2. Ambulance Status\n";
        cout << "3. Emergency Reports\n";
        cout << "4. Logout\n";
        cout << "5. Exit\n";
    }
    
    cout << "Enter your choice: ";
}

void patientMenu() {
    int choice;
    do {
        cout << "\n--- Patient Management ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Admit Patient\n";
        cout << "4. Discharge Patient\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: addPatient(); break;
            case 2: searchPatient(); break;
            case 3: admitPatient(); break;
            case 4: dischargePatient(); break;
            case 5: return;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
}

void doctorMenu() {
    int choice;
    do {
        cout << "\n--- Doctor Management ---\n";
        cout << "1. Add Doctor\n";
        cout << "2. Search Doctor\n";
        cout << "3. Display All Doctors\n";
        cout << "4. Update Doctor\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: addDoctor(); break;
            case 2: searchDoctor(); break;
            case 3: displayDoctors(); break;
            case 4: updateDoctor(); break;
            case 5: return;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
}

void appointmentMenu() {
    int choice;
    do {
        cout << "\n--- Appointment Management ---\n";
        cout << "1. Schedule Appointment\n";
        cout << "2. Process Next Appointment\n";
        cout << "3. View Appointment Queue\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: scheduleAppointment(); break;
            case 2: processNextAppointment(); break;
            case 3: appointmentQueue.displayQueue(); break;
            case 4: return;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 4);
}

void medicineMenu() {
    int choice;
    do {
        cout << "\n--- Medicine Inventory ---\n";
        cout << "1. Display Inventory\n";
        cout << "2. Update Stock\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: displayMedicineInventory(); break;
            case 2: updateMedicineStock(); break;
            case 3: return;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 3);
}

void emergencyMenu() {
    int choice;
    do {
        cout << "\n--- Emergency Management ---\n";
        cout << "1. Report Emergency\n";
        cout << "2. View Active Emergencies\n";
        cout << "3. Resolve Emergency\n";
        cout << "4. Ambulance Status\n";
        cout << "5. Emergency Statistics\n";
        cout << "6. Search by Emergency Type\n";
        cout << "7. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: reportEmergency(); break;
            case 2: displayActiveEmergencies(); break;
            case 3: resolveEmergency(); break;
            case 4: displayAmbulanceStatus(); break;
            case 5: emergencyStatistics(); break;
            case 6: searchEmergencyByType(); break;
            case 7: return;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 7);
}

void reportsMenu() {
    int choice;
    do {
        cout << "\n--- Reports ---\n";
        cout << "1. Recent Patient Visits\n";
        cout << "2. Room Status\n";
        cout << "3. Doctor List\n";
        cout << "4. Emergency Statistics\n";
        cout << "5. Ambulance Fleet Status\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: visitHistory.displayRecentPatients(); break;
            case 2: displayRoomStatus(); break;
            case 3: displayDoctors(); break;
            case 4: emergencyStatistics(); break;
            case 5: displayAmbulanceStatus(); break;
            case 6: return;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 6);
}

// Add these new menu functions after the existing menu functions:

void adminMainMenu() {
    int choice;
    do {
        displayMainMenu();
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: patientMenu(); break;
            case 2: appointmentMenu(); break;
            case 3: doctorMenu(); break; 
            case 4: displayRoomStatus(); break;
            case 5: medicineMenu(); break;
            case 6: generateBill(); break;
            case 7: emergencyMenu(); break;
            case 8: reportsMenu(); break;
            case 9: 
                logout();
                return;
            case 10: 
                cout << "Thank you for using Hospital Management System!\n";
                exit(0);
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    } while(true);
}


void doctorMainMenu() {
    int choice;
    do {
        displayMainMenu();
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: patientMenu(); break;
            case 2: appointmentMenu(); break;
            case 3: displayDoctors(); break;
            case 4: emergencyMenu(); break;
            case 5: reportsMenu(); break;
            case 6: 
                logout();
                return;
            case 7: 
                cout << "Thank you for using Hospital Management System!\n";
                exit(0);
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    } while(true);
}

void nurseMainMenu() {
    int choice;
    do {
        displayMainMenu();
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: patientMenu(); break;
            case 2: medicineMenu(); break;
            case 3: displayRoomStatus(); break;
            case 4: emergencyMenu(); break;
            case 5: reportsMenu(); break;
            case 6: 
                logout();
                return;
            case 7: 
                cout << "Thank you for using Hospital Management System!\n";
                exit(0);
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    } while(true);
}

void receptionistMainMenu() {
    int choice;
    do {
        displayMainMenu();
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: patientMenu(); break;
            case 2: appointmentMenu(); break;
            case 3: generateBill(); break;
            case 4: displayRoomStatus(); break;
            case 5: reportsMenu(); break;
            case 6: 
                logout();
                return;
            case 7: 
                cout << "Thank you for using Hospital Management System!\n";
                exit(0);
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    } while(true);
}

void emergencyMainMenu() {
    int choice;
    do {
        displayMainMenu();
        choice = getValidIntegerInput();
        
        switch(choice) {
            case 1: emergencyMenu(); break;
            case 2: displayAmbulanceStatus(); break;
            case 3: emergencyStatistics(); break;
            case 4: 
                logout();
                return;
            case 5: 
                cout << "Thank you for using Hospital Management System!\n";
                exit(0);
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    } while(true);
}

int main() {
    createDataFolder(); // Create hospital_data folder if it doesn't exist
    loadAllDataFromFiles(); // Load existing data from files
    
    // Only initialize if no data was loaded
    if (userCount == 0) {
        initializeSystem();
        saveAllDataToFiles(); // Save initial data
    }
    
    // Login loop
    while (true) {
        if (!performLogin()) {
            cout << "Exiting system...\n";
            saveAllDataToFiles(); // Save data before exit
            return 0;
        }
        
        // Route to appropriate menu based on user role
        if (stringCompare(currentUserRole, "Admin") == 0) {
            adminMainMenu();
        }
        else if (stringCompare(currentUserRole, "Doctor") == 0) {
            doctorMainMenu();
        }
        else if (stringCompare(currentUserRole, "Nurse") == 0) {
            nurseMainMenu();
        }
        else if (stringCompare(currentUserRole, "Receptionist") == 0) {
            receptionistMainMenu();
        }
        else if (stringCompare(currentUserRole, "Emergency") == 0) {
            emergencyMainMenu();
        }
        else {
            cout << "Unknown user role. Logging out...\n";
            logout();
        }
    }
    
    return 0;
}