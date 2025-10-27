#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

// Base User class demonstrating Inheritance
class User {
protected:
    string userId;
    string name;
    string email;
    string password;
    
public:
    // Constructor
    User(string id = "", string n = "", string e = "", string p = "") 
        : userId(id), name(n), email(e), password(p) {}
    
    // Virtual destructor
    virtual ~User() {}
    
    // Pure virtual function - Polymorphism
    virtual void displayMenu() = 0;
    virtual string getUserType() = 0;
    
    // Getter methods - Encapsulation
    string getUserId() const { return userId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    
    // Setter methods
    void setName(const string& n) { name = n; }
    void setEmail(const string& e) { email = e; }
    
    // Friend function for password verification
    friend bool verifyPassword(const User& user, const string& pass);
};

// Friend function implementation
bool verifyPassword(const User& user, const string& pass) {
    return user.password == pass;
}

// Patient class inheriting from User
class Patient : public User {
private:
    string phoneNumber;
    int age;
    string bloodGroup;
    string medicalHistory;
    
public:
    // Constructor with member initialization list
    Patient(string id = "", string n = "", string e = "", string p = "", 
            string phone = "", int a = 0, string bg = "", string history = "")
        : User(id, n, e, p), phoneNumber(phone), age(a), bloodGroup(bg), medicalHistory(history) {}
    
    // Implementing virtual functions
    void displayMenu() override {
        cout << "\n=== PATIENT MENU ===" << endl;
        cout << "1. View Profile" << endl;
        cout << "2. Book Appointment" << endl;
        cout << "3. View Medical History" << endl;
        cout << "4. View Bills" << endl;
        cout << "5. Logout" << endl;
    }
    
    string getUserType() override { return "Patient"; }
    
    // Getters
    string getPhoneNumber() const { return phoneNumber; }
    int getAge() const { return age; }
    string getBloodGroup() const { return bloodGroup; }
    string getMedicalHistory() const { return medicalHistory; }
    
    // Setters
    void setPhoneNumber(const string& phone) { phoneNumber = phone; }
    void setAge(int a) { age = a; }
    void setBloodGroup(const string& bg) { bloodGroup = bg; }
    void addMedicalHistory(const string& history) { 
        medicalHistory += history + "\n"; 
    }
    
    // Operator overloading for comparison
    bool operator==(const Patient& other) const {
        return userId == other.userId;
    }
    
    // Display patient info
    void displayInfo() const {
        cout << "\n--- Patient Information ---" << endl;
        cout << "ID: " << userId << endl;
        cout << "Name: " << name << endl;
        cout << "Email: " << email << endl;
        cout << "Phone: " << phoneNumber << endl;
        cout << "Age: " << age << endl;
        cout << "Blood Group: " << bloodGroup << endl;
        cout << "Medical History: " << medicalHistory << endl;
    }
};

// Doctor class inheriting from User
class Doctor : public User {
private:
    string specialization;
    string qualification;
    int experience;
    vector<string> availableSlots;
    
public:
    Doctor(string id = "", string n = "", string e = "", string p = "",
           string spec = "", string qual = "", int exp = 0)
        : User(id, n, e, p), specialization(spec), qualification(qual), experience(exp) {}
    
    void displayMenu() override {
        cout << "\n=== DOCTOR MENU ===" << endl;
        cout << "1. View Profile" << endl;
        cout << "2. View Appointments" << endl;
        cout << "3. Update Patient Records" << endl;
        cout << "4. Manage Schedule" << endl;
        cout << "5. Logout" << endl;
    }
    
    string getUserType() override { return "Doctor"; }
    
    // Getters
    string getSpecialization() const { return specialization; }
    string getQualification() const { return qualification; }
    int getExperience() const { return experience; }
    
    void displayInfo() const {
        cout << "\n--- Doctor Information ---" << endl;
        cout << "ID: " << userId << endl;
        cout << "Name: " << name << endl;
        cout << "Specialization: " << specialization << endl;
        cout << "Qualification: " << qualification << endl;
        cout << "Experience: " << experience << " years" << endl;
    }
};

// Admin class inheriting from User
class Admin : public User {
public:
    Admin(string id = "", string n = "", string e = "", string p = "")
        : User(id, n, e, p) {}
    
    void displayMenu() override {
        cout << "\n=== ADMIN MENU ===" << endl;
        cout << "1. Manage Doctors" << endl;
        cout << "2. Manage Patients" << endl;
        cout << "3. View All Appointments" << endl;
        cout << "4. Generate Reports" << endl;
        cout << "5. System Statistics" << endl;
        cout << "6. Logout" << endl;
    }
    
    string getUserType() override { return "Admin"; }
};

// Appointment class
class Appointment {
private:
    string appointmentId;
    string patientId;
    string doctorId;
    string date;
    string time;
    string status;
    
public:
    Appointment(string appId = "", string pId = "", string dId = "",
                string d = "", string t = "", string s = "Scheduled")
        : appointmentId(appId), patientId(pId), doctorId(dId), 
          date(d), time(t), status(s) {}
    
    // Getters
    string getAppointmentId() const { return appointmentId; }
    string getPatientId() const { return patientId; }
    string getDoctorId() const { return doctorId; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getStatus() const { return status; }
    
    // Setters
    void setStatus(const string& s) { status = s; }
    
    void displayAppointment() const {
        cout << "Appointment ID: " << appointmentId << endl;
        cout << "Patient ID: " << patientId << endl;
        cout << "Doctor ID: " << doctorId << endl;
        cout << "Date: " << date << endl;
        cout << "Time: " << time << endl;
        cout << "Status: " << status << endl;
        cout << "------------------------" << endl;
    }
};

// Bill class
class Bill {
private:
    string billId;
    string patientId;
    double consultationFee;
    double medicineCharges;
    double totalAmount;
    string date;
    
public:
    Bill(string bId = "", string pId = "", double consult = 0.0, 
         double medicine = 0.0, string d = "")
        : billId(bId), patientId(pId), consultationFee(consult), 
          medicineCharges(medicine), date(d) {
        totalAmount = consultationFee + medicineCharges;
    }
    
    // Operator overloading for addition
    Bill operator+(const Bill& other) const {
        Bill result;
        result.totalAmount = this->totalAmount + other.totalAmount;
        return result;
    }
    
    void displayBill() const {
        cout << "\n--- BILL DETAILS ---" << endl;
        cout << "Bill ID: " << billId << endl;
        cout << "Patient ID: " << patientId << endl;
        cout << "Consultation Fee: $" << fixed << setprecision(2) << consultationFee << endl;
        cout << "Medicine Charges: $" << fixed << setprecision(2) << medicineCharges << endl;
        cout << "Total Amount: $" << fixed << setprecision(2) << totalAmount << endl;
        cout << "Date: " << date << endl;
    }
    
    double getTotalAmount() const { return totalAmount; }
};

// Template class for generic operations
template<typename T>
class MediTrackList {
private:
    vector<T> items;
    
public:
    void addItem(const T& item) {
        items.push_back(item);
    }
    
    bool removeItem(const string& id) {
        auto it = find_if(items.begin(), items.end(), 
                         [&id](const T& item) { return item.getUserId() == id; });
        if (it != items.end()) {
            items.erase(it);
            return true;
        }
        return false;
    }
    
    T* findItem(const string& id) {
        auto it = find_if(items.begin(), items.end(),
                         [&id](const T& item) { return item.getUserId() == id; });
        return (it != items.end()) ? &(*it) : nullptr;
    }
    
    void displayAll() const {
        for (const auto& item : items) {
            item.displayInfo();
            cout << endl;
        }
    }
    
    int getCount() const { return items.size(); }
    
    vector<T>& getItems() { return items; }
};

// Main Hospital Management System class
class MediTrackSystem {
private:
    MediTrackList<Patient> patients;
    MediTrackList<Doctor> doctors;
    MediTrackList<Admin> admins;
    vector<Appointment> appointments;
    vector<Bill> bills;
    User* currentUser;
    
public:
    // Constructor
    MediTrackSystem() : currentUser(nullptr) {
        initializeSystem();
    }
    
    // Destructor
    ~MediTrackSystem() {
        saveData();
    }
    
    void initializeSystem() {
        // Add default admin
        admins.addItem(Admin("ADM001", "System Admin", "admin@meditrack.com", "admin123"));
        
        // Add sample doctors
        doctors.addItem(Doctor("DOC001", "Dr. John Smith", "john@meditrack.com", "doc123", 
                              "Cardiology", "MBBS, MD", 10));
        doctors.addItem(Doctor("DOC002", "Dr. Sarah Johnson", "sarah@meditrack.com", "doc456",
                              "Neurology", "MBBS, DM", 8));
        
        // Add sample patient
        patients.addItem(Patient("PAT001", "Alice Brown", "alice@email.com", "pat123",
                               "9876543210", 25, "O+", "No major history"));
    }
    
    void displayMainMenu() {
        cout << "\n╔══════════════════════════════════════╗" << endl;
        cout << "║        MEDITRACK SYSTEM              ║" << endl;
        cout << "║    Smart Healthcare Management       ║" << endl;
        cout << "╚══════════════════════════════════════╝" << endl;
        cout << "\n1. Patient Login" << endl;
        cout << "2. Doctor Login" << endl;
        cout << "3. Admin Login" << endl;
        cout << "4. Patient Registration" << endl;
        cout << "5. Exit" << endl;
        cout << "\nEnter your choice: ";
    }
    
    // Exception handling for login
    User* login(const string& userId, const string& password, const string& userType) {
        try {
            if (userType == "Patient") {
                Patient* p = patients.findItem(userId);
                if (p && verifyPassword(*p, password)) return p;
            }
            else if (userType == "Doctor") {
                Doctor* d = doctors.findItem(userId);
                if (d && verifyPassword(*d, password)) return d;
            }
            else if (userType == "Admin") {
                Admin* a = admins.findItem(userId);
                if (a && verifyPassword(*a, password)) return a;
            }
            throw runtime_error("Invalid credentials or user type");
        }
        catch (const exception& e) {
            cout << "Login Error: " << e.what() << endl;
            return nullptr;
        }
    }
    
    void registerPatient() {
        string id, name, email, password, phone, bloodGroup;
        int age;
        
        cout << "\n=== PATIENT REGISTRATION ===" << endl;
        cout << "Enter Patient ID: ";
        cin >> id;
        
        // Check if ID already exists
        if (patients.findItem(id)) {
            cout << "Patient ID already exists!" << endl;
            return;
        }
        
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Email: ";
        cin >> email;
        cout << "Enter Password: ";
        cin >> password;
        cout << "Enter Phone Number: ";
        cin >> phone;
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Blood Group: ";
        cin >> bloodGroup;
        
        Patient newPatient(id, name, email, password, phone, age, bloodGroup, "");
        patients.addItem(newPatient);
        
        cout << "Patient registered successfully!" << endl;
    }
    
    void bookAppointment() {
        if (!currentUser || currentUser->getUserType() != "Patient") {
            cout << "Only patients can book appointments!" << endl;
            return;
        }
        
        cout << "\n=== AVAILABLE DOCTORS ===" << endl;
        doctors.displayAll();
        
        string doctorId, date, time;
        cout << "Enter Doctor ID: ";
        cin >> doctorId;
        
        if (!doctors.findItem(doctorId)) {
            cout << "Doctor not found!" << endl;
            return;
        }
        
        cout << "Enter Date (DD/MM/YYYY): ";
        cin >> date;
        cout << "Enter Time (HH:MM): ";
        cin >> time;
        
        string appointmentId = "APP" + to_string(appointments.size() + 1);
        Appointment newAppointment(appointmentId, currentUser->getUserId(), 
                                 doctorId, date, time, "Scheduled");
        appointments.push_back(newAppointment);
        
        cout << "Appointment booked successfully!" << endl;
        cout << "Appointment ID: " << appointmentId << endl;
    }
    
    void viewAppointments() {
        if (!currentUser) return;
        
        cout << "\n=== APPOINTMENTS ===" << endl;
        bool found = false;
        
        for (const auto& app : appointments) {
            if (currentUser->getUserType() == "Patient" && 
                app.getPatientId() == currentUser->getUserId()) {
                app.displayAppointment();
                found = true;
            }
            else if (currentUser->getUserType() == "Doctor" && 
                     app.getDoctorId() == currentUser->getUserId()) {
                app.displayAppointment();
                found = true;
            }
            else if (currentUser->getUserType() == "Admin") {
                app.displayAppointment();
                found = true;
            }
        }
        
        if (!found) {
            cout << "No appointments found." << endl;
        }
    }
    
    void generateBill() {
        if (!currentUser || currentUser->getUserType() != "Admin") {
            cout << "Only admin can generate bills!" << endl;
            return;
        }
        
        string patientId;
        double consultationFee, medicineCharges;
        
        cout << "Enter Patient ID: ";
        cin >> patientId;
        
        if (!patients.findItem(patientId)) {
            cout << "Patient not found!" << endl;
            return;
        }
        
        cout << "Enter Consultation Fee: $";
        cin >> consultationFee;
        cout << "Enter Medicine Charges: $";
        cin >> medicineCharges;
        
        string billId = "BILL" + to_string(bills.size() + 1);
        string date = "Today"; // In real implementation, use actual date
        
        Bill newBill(billId, patientId, consultationFee, medicineCharges, date);
        bills.push_back(newBill);
        
        cout << "Bill generated successfully!" << endl;
        newBill.displayBill();
    }
    
    void viewStatistics() {
        if (!currentUser || currentUser->getUserType() != "Admin") {
            cout << "Access denied!" << endl;
            return;
        }
        
        cout << "\n=== SYSTEM STATISTICS ===" << endl;
        cout << "Total Patients: " << patients.getCount() << endl;
        cout << "Total Doctors: " << doctors.getCount() << endl;
        cout << "Total Appointments: " << appointments.size() << endl;
        cout << "Total Bills: " << bills.size() << endl;
        
        double totalRevenue = 0.0;
        for (const auto& bill : bills) {
            totalRevenue += bill.getTotalAmount();
        }
        cout << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << endl;
    }
    
    void saveData() {
        // File handling - save data to files
        ofstream file("meditrack_data.txt");
        if (file.is_open()) {
            file << "MediTrack System Data Saved Successfully\n";
            file << "Patients: " << patients.getCount() << "\n";
            file << "Doctors: " << doctors.getCount() << "\n";
            file << "Appointments: " << appointments.size() << "\n";
            file.close();
        }
    }
    
    void handleUserSession() {
        if (!currentUser) return;
        
        int choice;
        do {
            currentUser->displayMenu();
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    if (currentUser->getUserType() == "Patient") {
                        Patient* p = static_cast<Patient*>(currentUser);
                        p->displayInfo();
                    }
                    else if (currentUser->getUserType() == "Doctor") {
                        Doctor* d = static_cast<Doctor*>(currentUser);
                        d->displayInfo();
                    }
                    break;
                    
                case 2:
                    if (currentUser->getUserType() == "Patient") {
                        bookAppointment();
                    }
                    else {
                        viewAppointments();
                    }
                    break;
                    
                case 3:
                    if (currentUser->getUserType() == "Admin") {
                        viewAppointments();
                    }
                    break;
                    
                case 4:
                    if (currentUser->getUserType() == "Admin") {
                        generateBill();
                    }
                    break;
                    
                case 5:
                    if (currentUser->getUserType() == "Admin") {
                        viewStatistics();
                    }
                    else {
                        choice = 6; // Logout
                    }
                    break;
                    
                case 6:
                    cout << "Logging out..." << endl;
                    currentUser = nullptr;
                    break;
                    
                default:
                    cout << "Invalid choice!" << endl;
            }
        } while (choice != 6 && choice != 5);
    }
    
    void run() {
        int choice;
        string userId, password;
        
        do {
            displayMainMenu();
            cin >> choice;
            
            switch (choice) {
                case 1: // Patient Login
                    cout << "Enter Patient ID: ";
                    cin >> userId;
                    cout << "Enter Password: ";
                    cin >> password;
                    currentUser = login(userId, password, "Patient");
                    if (currentUser) {
                        cout << "Welcome, " << currentUser->getName() << "!" << endl;
                        handleUserSession();
                    }
                    break;
                    
                case 2: // Doctor Login
                    cout << "Enter Doctor ID: ";
                    cin >> userId;
                    cout << "Enter Password: ";
                    cin >> password;
                    currentUser = login(userId, password, "Doctor");
                    if (currentUser) {
                        cout << "Welcome, Dr. " << currentUser->getName() << "!" << endl;
                        handleUserSession();
                    }
                    break;
                    
                case 3: // Admin Login
                    cout << "Enter Admin ID: ";
                    cin >> userId;
                    cout << "Enter Password: ";
                    cin >> password;
                    currentUser = login(userId, password, "Admin");
                    if (currentUser) {
                        cout << "Welcome, " << currentUser->getName() << "!" << endl;
                        handleUserSession();
                    }
                    break;
                    
                case 4: // Patient Registration
                    registerPatient();
                    break;
                    
                case 5:
                    cout << "Thank you for using MediTrack System!" << endl;
                    break;
                    
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        } while (choice != 5);
    }
};

// Main function
int main() {
    try {
        MediTrackSystem system;
        system.run();
    }
    catch (const exception& e) {
        cout << "System Error: " << e.what() << endl;
    }
    
    return 0;
}
