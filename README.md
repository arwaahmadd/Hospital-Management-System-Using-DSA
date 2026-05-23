# Hospital Management System Using DSA

A comprehensive console-based Hospital Management System developed in C++ using core Data Structures and Algorithms concepts. The system is designed to streamline hospital operations including patient management, emergency handling, appointment scheduling, billing, room allocation, and medicine inventory management.

---

## Project Overview

This project simulates a real-world hospital environment with multiple interconnected modules and role-based access control. The application focuses on efficient data management, fast searching, priority-based processing, and persistent storage using file handling.

The project follows a modular and object-oriented design approach while implementing practical DSA concepts in a real-world scenario.

---

## Core Features

### Patient Management
- Add and search patients
- Admit and discharge patients
- Maintain patient records
- Track patient visit history

### Doctor Management
- Add and manage doctors
- Track doctor specialization and availability
- Automatic emergency doctor assignment

### Appointment Scheduling
- Priority-based appointment handling
- Emergency, urgent, and normal queues
- Queue processing and visualization

### Emergency Management
- Emergency case reporting
- Ambulance auto-assignment
- Severity-based emergency handling
- Emergency status tracking

### Room Allocation
- ICU, Emergency, and General room management
- Real-time occupancy tracking
- Automatic room assignment

### Medicine Inventory
- Medicine stock management
- Expiry date tracking
- Inventory updates
- Price management

### Billing System
- Consultation billing
- Emergency billing
- Medicine and room charges
- Payment status tracking

### Role-Based Access Control
Different access levels for:
- Admin
- Doctor
- Nurse
- Receptionist
- Emergency Staff

---

## Data Structures Used

| Data Structure | Purpose |
|----------------|---------|
| Hash Table | Fast patient record lookup |
| Stack | Recent patient visit history |
| Priority Queue | Emergency and appointment handling |
| Arrays | Structured data storage |
| Linked Lists | Dynamic data management |

---

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling
- Data Structures & Algorithms
- Console-Based User Interface

---

## File Persistence

The system uses binary file handling to store:
- Patient records
- Doctor information
- Appointment data
- Billing records
- Emergency reports
- Medicine inventory

This ensures that all data remains saved even after the program is closed.

---

## System Modules

- Patient Module
- Doctor Module
- Appointment Module
- Billing Module
- Emergency Module
- Ambulance Module
- Room Management Module
- Medicine Inventory Module
- Reporting Module

---

## How to Run

### Compile

```bash
g++ main.cpp -o hms
```

### Run

```bash
./hms
```

---

## Future Improvements

- GUI-based interface
- Database integration (MySQL/SQLite)
- Web application deployment
- Mobile application support
- Real-time notifications
- Graphical analytics dashboard

---

## Academic Context

This project was developed as a Data Structures & Algorithms semester project to demonstrate practical implementation of:
- Hash Tables
- Stacks
- Priority Queues
- File Handling
- Modular System Design
- Object-Oriented Programming

---

## License

This project is developed for academic and learning purposes.