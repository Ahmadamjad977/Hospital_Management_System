#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Patient
{
private:
    int patientID;
    string name;
    int age;
    string gender;
    string disease;
    string doctor;
    string appointmentDate;

public:
    Patient() {}

    Patient(int id,
            string n,
            int a,
            string g,
            string dis,
            string doc,
            string appDate)
    {
        patientID = id;
        name = n;
        age = a;
        gender = g;
        disease = dis;
        doctor = doc;
        appointmentDate = appDate;
    }

    int getID() const
    {
        return patientID;
    }

    string getName() const
    {
        return name;
    }

    int getAge() const
    {
        return age;
    }

    string getGender() const
    {
        return gender;
    }

    string getDisease() const
    {
        return disease;
    }

    string getDoctor() const
    {
        return doctor;
    }

    string getAppointmentDate() const
    {
        return appointmentDate;
    }

    void setDisease(string d)
    {
        disease = d;
    }

    void setDoctor(string d)
    {
        doctor = d;
    }

    void setAppointmentDate(string a)
    {
        appointmentDate = a;
    }

    void display() const
    {
        cout << "\n================================";
        cout << "\nPatient ID       : " << patientID;
        cout << "\nName             : " << name;
        cout << "\nAge              : " << age;
        cout << "\nGender           : " << gender;
        cout << "\nDisease          : " << disease;
        cout << "\nDoctor           : " << doctor;
        cout << "\nAppointment Date : " << appointmentDate;
        cout << "\n================================\n";
    }
};

class HospitalManagementSystem
{
private:
    vector<Patient> patients;

public:
    void loadPatients()
    {
        patients.clear();

        ifstream file("patients.txt");

        int id;
        string name;
        int age;
        string gender;
        string disease;
        string doctor;
        string appointmentDate;

        while (file >> id)
        {
            file.ignore();

            getline(file, name);

            file >> age;
            file.ignore();

            getline(file, gender);
            getline(file, disease);
            getline(file, doctor);
            getline(file, appointmentDate);

            patients.push_back(
                Patient(
                    id,
                    name,
                    age,
                    gender,
                    disease,
                    doctor,
                    appointmentDate));
        }

        file.close();
    }

    void savePatients()
    {
        ofstream file("patients.txt");

        for (auto &p : patients)
        {
            file << p.getID() << endl;
            file << p.getName() << endl;
            file << p.getAge() << endl;
            file << p.getGender() << endl;
            file << p.getDisease() << endl;
            file << p.getDoctor() << endl;
            file << p.getAppointmentDate() << endl;
        }

        file.close();
    }

    int findPatient(int id)
    {
        for (int i = 0; i < patients.size(); i++)
        {
            if (patients[i].getID() == id)
                return i;
        }

        return -1;
    }

    void addPatient()
    {
        int id;
        string name;
        int age;
        string gender;
        string disease;
        string doctor;
        string appointmentDate;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        if (findPatient(id) != -1)
        {
            cout << "Patient ID Already Exists!\n";
            return;
        }

        cin.ignore();

        cout << "Enter Patient Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter Gender: ";
        getline(cin, gender);

        cout << "Enter Disease: ";
        getline(cin, disease);

        cout << "Enter Doctor Name: ";
        getline(cin, doctor);

        cout << "Enter Appointment Date: ";
        getline(cin, appointmentDate);

        patients.push_back(
            Patient(
                id,
                name,
                age,
                gender,
                disease,
                doctor,
                appointmentDate));

        savePatients();

        cout << "\nPatient Added Successfully!\n";
    }

    void viewPatients()
    {
        if (patients.empty())
        {
            cout << "\nNo Patient Records Found.\n";
            return;
        }

        for (auto &p : patients)
        {
            p.display();
        }
    }

    void searchPatient()
    {
        int id;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        int index = findPatient(id);

        if (index == -1)
        {
            cout << "Patient Not Found!\n";
            return;
        }

        patients[index].display();
    }

    void updatePatient()
    {
        int id;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        int index = findPatient(id);

        if (index == -1)
        {
            cout << "Patient Not Found!\n";
            return;
        }

        cin.ignore();

        string disease;
        string doctor;
        string appointment;

        cout << "Enter New Disease: ";
        getline(cin, disease);

        cout << "Enter New Doctor: ";
        getline(cin, doctor);

        cout << "Enter New Appointment Date: ";
        getline(cin, appointment);

        patients[index].setDisease(disease);
        patients[index].setDoctor(doctor);
        patients[index].setAppointmentDate(appointment);

        savePatients();

        cout << "\nPatient Record Updated Successfully!\n";
    }

    void deletePatient()
    {
        int id;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        int index = findPatient(id);

        if (index == -1)
        {
            cout << "Patient Not Found!\n";
            return;
        }

        patients.erase(patients.begin() + index);

        savePatients();

        cout << "\nPatient Deleted Successfully!\n";
    }

    void bookAppointment()
    {
        int id;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        int index = findPatient(id);

        if (index == -1)
        {
            cout << "Patient Not Found!\n";
            return;
        }

        cin.ignore();

        string date;

        cout << "Enter Appointment Date: ";
        getline(cin, date);

        patients[index].setAppointmentDate(date);

        savePatients();

        cout << "\nAppointment Booked Successfully!\n";
    }
};

int main()
{
    HospitalManagementSystem hospital;

    hospital.loadPatients();

    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n HOSPITAL MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Add Patient";
        cout << "\n2. View All Patients";
        cout << "\n3. Search Patient";
        cout << "\n4. Update Patient Record";
        cout << "\n5. Delete Patient";
        cout << "\n6. Book Appointment";
        cout << "\n7. Exit";
        cout << "\n====================================";
        cout << "\nEnter Choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            hospital.addPatient();
            break;

        case 2:
            hospital.viewPatients();
            break;

        case 3:
            hospital.searchPatient();
            break;

        case 4:
            hospital.updatePatient();
            break;

        case 5:
            hospital.deletePatient();
            break;

        case 6:
            hospital.bookAppointment();
            break;

        case 7:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}