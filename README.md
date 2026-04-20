# Hospital-Management-System-Ai
This is a comprehensive hospital management system that stores data of doctors and nurses specialization of doctors their rosters checks availibilty of doctors assigns doctors to patients check patient is critical or non critical records data of all in files and helps in sorting through bubble sort. 
Hospital Management System (DSA Project)
​This is a comprehensive Command Line Interface (CLI) application built in C++ to manage hospital workflows. The project demonstrates the practical application of Data Structures and Algorithms (DSA) to solve real-world problems like patient prioritization, staff scheduling, and history tracking.
​🚀 Key Features
​Staff Management: Efficiently add and track Doctors and Nurses with unique identifiers.
​Patient Registration: Record detailed patient information including age, disease, and severity level.
​Emergency Triage: An automated system that ensures critical patients receive medical attention before non-emergency cases.
​Duty Rosters: Assign specific shifts (Morning, Evening, or Night) to medical staff.
​Persistent Storage: Integrated file handling that saves all data to .txt files, ensuring no data loss between sessions.
​Search & Sort: Built-in capability to find records by ID or organize them alphabetically by name.
​🛠️ Data Structures Implementation
​In this project, specific data structures were chosen based on the functional requirements of a hospital environment:
​Linked Lists for Patient Records
The patient database is managed using a Singly Linked List. This was chosen because patient arrivals are unpredictable; a linked list provides dynamic memory allocation, allowing the database to grow or shrink as needed without the limitations of a fixed-size array.
​Priority Queue for the Waiting Area
The system uses a custom Priority Queue to manage the waiting line. Patients are sorted based on their "Critical" status. If two patients have the same status, the system defaults to a First-Come, First-Served (FCFS) approach using a token counter. This ensures that life-threatening cases are always prioritized.
​Stack for Served Patient History
A Stack is implemented to track recently treated patients. Following the Last-In, First-Out (LIFO) principle, the stack allows administrators to view the most recently served patient at the top of the history log, which is ideal for tracking immediate past activities.
​Arrays for Staff and Operations
Fixed-size arrays are utilized for Doctors, Nurses, and Rosters. Since hospital staff numbers are generally more consistent than patient volume, arrays provide fast, constant-time access to staff records and scheduling data.
​Algorithms for Organization
The project implements the Bubble Sort algorithm to organize staff and patient lists alphabetically. Additionally, utility functions use linear search to quickly locate specific records using unique IDs.
​📂 File Handling Details
​The application automatically manages the following database files:
​doctors.txt - Stores doctor profiles and availability.
​nurses.txt - Stores nurse names and shift details.
​patients.txt - Maintains the permanent record of all registered patients.
​appointments.txt - Tracks scheduled meetings between patients and doctors.
​rosters.txt - Saves the current staff duty schedule
