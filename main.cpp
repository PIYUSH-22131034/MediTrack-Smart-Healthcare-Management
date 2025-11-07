#include <iostream>
#include <fstream>
using namespace std;
struct Address {
    string city;
    string state;
};
class Person {
protected:
    string name;
    int age;
    Address addr;
    const int uniqueID;
    static int id_counter;
public:
    Person() : name(""), age(0), uniqueID(++id_counter) {
        cout << "Person Default Constructor: ID " << uniqueID << endl;
    }
    Person(string n, int a, string c, string s)
        : name(n), age(a), uniqueID(++id_counter) {
        addr.city = c;
        addr.state = s;
        cout << "Person Parameterized Constructor: ID " << uniqueID << endl;
    }
    virtual void show(ofstream& fout) {
        fout << "Name: " << name << endl;
        fout << "Age: " << age << endl;
        fout << "City: " << addr.city << endl;
        fout << "State: " << addr.state << endl;
        fout << "UID: " << uniqueID << endl;
    }
    static int getCount() {
        return id_counter;
    }
    virtual ~Person() {
        cout << "Person Destructor: ID " << uniqueID << endl;
    }
};
int Person::id_counter = 0;
class Doctor : public Person {
    string specialization;
public:
    Doctor() : Person(), specialization("None") {
        cout << "Doctor Default Constructor\n";
    }
    Doctor(string n, int a, string c, string s, string spe)
        : Person(n, a, c, s), specialization(spe) {
        cout << "Doctor Parameterized Constructor: " << name << endl;
    }
    void show(ofstream& fout) override {
        fout << "[Doctor]" << endl;
        Person::show(fout);
        fout << "Specialization: " << specialization << endl << endl;
    }
    void prescribe(ofstream& fout, const string& medicine) {
        fout << name << " prescribed medicine: " << medicine << endl << endl;
    }
    ~Doctor() {
        cout << "Doctor Destructor: " << name << endl;
    }
};
class Medicine {
    string name;
    int qty;
    double price;
    friend void displayMedicineDetails(const Medicine& med);
public:
    Medicine(string n = "None", int q = 0, double p = 0.0) : name(n), qty(q), price(p) {
        cout << "Medicine Constructor: " << name << endl;
    }
    void show(ofstream& fout) {
        fout << "[Medicine]" << endl;
        fout << "Name: " << name << endl;
        fout << "Stock: " << qty << endl;
        fout << "Price: " << price << endl << endl;
    }
    double getPrice() const { return price; }
    string getName() const { return name; }
    Medicine& operator+=(int q) {
        qty += q;
        return *this;
    }
    ~Medicine() {
        cout << "Medicine Destructor: " << name << endl;
    }
};
void displayMedicineDetails(const Medicine& med) {
    cout << "Friend Function Access - Medicine: " << med.name << ", Stock: " << med.qty << ", Price: " << med.price << endl;
}
class Patient : public Person {
    string disease;
    int patientNo;
    static int patient_count;
    bool discharged;
    string recoveryTime;
    string prescribedMedicine;
    double totalBill;
public:
    Patient() : Person(), disease("N/A"), patientNo(++patient_count), discharged(false), recoveryTime("Not Discharged"), totalBill(0) {
        cout << "Patient Default Constructor\n";
    }
    Patient(string n, int a, string c, string s, string dis)
        : Person(n, a, c, s), disease(dis), patientNo(++patient_count), discharged(false), recoveryTime("Not Discharged"), totalBill(0) {
        cout << "Patient Parameterized Constructor: " << name << endl;
    }
    void prescribeMedicine(Medicine m) {
        prescribedMedicine = m.getName();
        totalBill += m.getPrice();
    }
    void dischargePatient(string recovery, ofstream& fout) {
        discharged = true;
        recoveryTime = recovery;
        fout << name << " has been discharged with recovery time: " << recoveryTime << endl << endl;
    }
    void show(ofstream& fout) override {
        fout << "[Patient]" << endl;
        Person::show(fout);
        fout << "Disease: " << disease << endl;
        fout << "Patient No: " << patientNo << endl;
        fout << "Discharged: " << (discharged ? "Yes" : "No") << endl;
        fout << "Recovery Time: " << recoveryTime << endl;
        fout << "Prescribed Medicine: " << prescribedMedicine << endl;
        fout << "Total Bill: " << totalBill << endl << endl;
    }
    ~Patient() {
        cout << "Patient Destructor: " << name << endl;
    }
};
int Patient::patient_count = 0;
class Admin : public Doctor, public Patient {
public:
    Admin() : Doctor("AdminDoc", 35, "Delhi", "Delhi", "All"),
              Patient("AdminPat", 30, "Noida", "UP", "N/A") {
        cout << "Admin Constructor\n";
    }
    void show(ofstream& fout) override {
        fout << "[Admin] Admin has both Doctor and Patient roles\n\n";
        Doctor::show(fout);
        Patient::show(fout);
    }
    ~Admin() {
        cout << "Admin Destructor\n";
    }
};
template <typename T>
T add(T a, T b) {
    return a + b;
}
template <typename T1, typename T2>
class Pair {
    T1 first;
    T2 second;
public:
    Pair(T1 f, T2 s) : first(f), second(s) {
        cout << "Pair Template Constructor\n";
    }
    void show() {
        cout << "First: " << first << ", Second: " << second << endl;
    }
    ~Pair() {
        cout << "Pair Template Destructor\n";
    }
};
int main() {
    try {
        cout << "Enter output file path: ";
        string file_path;
        getline(cin, file_path);
        ofstream fout(file_path.c_str());
        if (!fout.is_open())
            throw "File could not be opened!";
        Doctor* doc = nullptr;
        Patient* pat = nullptr;
        Medicine med;
        Admin admin;
        doc = new Doctor("Dr. Arun Kumar", 45, "Mumbai", "Maharashtra", "Cardiology");
        pat = new Patient("Rohit Sharma", 30, "Mumbai", "Maharashtra", "Hypertension");
        med = Medicine("Paracetamol", 100, 10.5);
        pat->prescribeMedicine(med);

        fout << "=== Initial Sample Data ===\n";
        doc->show(fout);
        pat->show(fout);
        med.show(fout);
        admin.show(fout);
        fout << "==========================\n\n";

        int choice;
        do {
            cout << "\n=== Smart MediTrack HealthSystem Menu ===\n";
            cout << "1. Add Doctor\n2. Add Patient\n3. Add Medicine\n4. Show All\n5. Doctor Prescribe\n"
                 << "6. Discharge Patient\n7. Friend Function Demo\n8. Template Sum Demo\n9. Template Pair Demo\n0. Exit\n";
            cout << "Enter choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid Input, enter a number\n";
                continue;
            }
            cin.ignore();
            if (choice == 1) {
                string n, c, s, spe;
                int a;
                cout << "Doctor Name: "; getline(cin, n);
                cout << "Age: "; cin >> a; cin.ignore();
                cout << "City: "; getline(cin, c);
                cout << "State: "; getline(cin, s);
                cout << "Specialization: "; getline(cin, spe);
                delete doc;
                doc = new Doctor(n, a, c, s, spe);
                doc->show(fout);
                fout << "-----------------------\n\n";
                cout << "Doctor Added\n";
            } else if (choice == 2) {
                string n, c, s, dis;
                int a;
                cout << "Patient Name: "; getline(cin, n);
                cout << "Age: "; cin >> a; cin.ignore();
                cout << "City: "; getline(cin, c);
                cout << "State: "; getline(cin, s);
                cout << "Disease: "; getline(cin, dis);
                delete pat;
                pat = new Patient(n, a, c, s, dis);
                pat->show(fout);
                fout << "-----------------------\n\n";
                cout << "Patient Added\n";
            } else if (choice == 3) {
                string mn;
                int q;
                double price;
                cout << "Medicine Name: "; getline(cin, mn);
                cout << "Quantity: "; cin >> q; cin.ignore();
                cout << "Price: "; cin >> price; cin.ignore();
                med = Medicine(mn, q, price);
                med.show(fout);
                fout << "-----------------------\n\n";
                cout << "Medicine Added\n";
            } else if (choice == 4) {
                fout << "===== Summary =====\n\n";
                if (doc) doc->show(fout);
                if (pat) pat->show(fout);
                med.show(fout);
                admin.show(fout);
                fout << "===================\n\n";
                cout << "Records written to file\n";
            } else if (choice == 5) {
                string medname;
                cout << "Medicine to prescribe: "; getline(cin, medname);
                if (doc) doc->prescribe(fout, medname);
                if (pat) pat->prescribeMedicine(med);
                fout << "-----------------------\n\n";
                cout << "Prescription done\n";
            } else if (choice == 6) {
                string recovery;
                cout << "Enter recovery time: "; getline(cin, recovery);
                if (pat) pat->dischargePatient(recovery, fout);
                fout << "-----------------------\n\n";
                cout << "Patient discharged\n";
            } else if (choice == 7) {
                displayMedicineDetails(med);
            } else if (choice == 8) {
                cout << "Sum of 5 and 10 = " << add<int>(5, 10) << endl;
                cout << "Sum of 3.5 and 4.5 = " << add<double>(3.5, 4.5) << endl;
            } else if (choice == 9) {
                Pair<int, string> p1(1, "One");
                p1.show();
                Pair<double, double> p2(3.14, 2.71);
                p2.show();
            } else if (choice == 0) {
                cout << "Exiting...\n";
                fout << "--- Program Exit ---\n\n";
            } else {
                cout << "Invalid choice\n";
            }
        } while (choice != 0);

        fout.close();
        delete doc;
        delete pat;
    }
    catch (const char* msg) {
        cerr << "Error: " << msg << endl;
    }
    return 0;
}
