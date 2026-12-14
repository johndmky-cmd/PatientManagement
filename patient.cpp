 #include<iostream>
 #include<iomanip>
 #include<limits>
 #include<algorithm>
 #include<cctype>
 #include<fstream>
 #include<sstream>
 #include<ctime>
using namespace std;

struct Patient{
    string name;
    string id;
    int age;
    string gender;
    float weight;
    string address;
    string phonenumber;
    string emergencycontact;
    string bloodtype;
    string nationality;
    string medicalhistory;
    string progresslogs;
    float labFee = 0;
    float medicationFee = 0;
    float otherFee = 0;
    float totalPayment = 0;
    string paymentDate;
    bool isPaid = false;
    string appointmentdate;
    string appointmenttime;
    bool hasAppointment = false;

};
// Checks if string is empty or only spaces
bool isEmptyOrSpaces(const string &str){
    return str.empty() || all_of(str.begin(),str.end(),[](char c){return isspace(c);});
    }
    // Convert string to lowercase
  string tolowerstring(string s){
    transform(s.begin() , s.end(), s.begin(),
         [](unsigned char c){return tolower(c);} );
    return s;
 }  
 //convering first letter to capital
 string capitalizeFullname(string s){
    s = tolowerstring(s);
    bool newword = true;
    for (char &c :s){
        if (isspace(static_cast<unsigned char>(c))){
            newword = true ;
        }else if(newword){
            c = toupper(static_cast<unsigned char>(c));
            newword = false;
        }
    }
    return s;
   
 }
 //for knowing the current time and date
string getcurrentDateTime() {
    time_t now = time(nullptr);
    tm *ltm = localtime(&now);

    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);
    return string(buffer);
}
  // Add new patients dynamically and validate input
void registerpatient(struct Patient *&p,int &n ) {
    int num;
    cout << "======Registration======\n";
    cout << "How many patients do you want to register ? ";
    
    while (!(cin >> num) || num <= 0) {
        cout << "Invalid number! Enter a positive integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Patient *temp = new Patient[n + num];
    for (int i = 0; i < n; i++)
        temp[i] = p[i]; // copy old patients
    delete[] p;
    p = temp;

    for (int i = n; i < n + num; i++) {
        while (true) {
            cout << "Enter name of patient: " <<"#" << i+1 << "->";
            getline(cin, p[i].name);
            if (!isEmptyOrSpaces(p[i].name)) break;
            cout << "Name cannot be empty or spaces only!\n";
        }

        while (true) {
            cout << "Enter ID of patient: ";
            getline(cin, p[i].id);
            if (!isEmptyOrSpaces(p[i].id)) break;
            cout << "ID cannot be empty or spaces only!\n";
        }

        // AGE
        while (true) {
            cout << "Enter age of patient: ";
            if (cin >> p[i].age && p[i].age > 0 && p[i].age < 150) break;
            cout << "Invalid age! Enter a valid number between 1 and 150.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
        

string gender;

while (true) {
    cout << "Enter gender (Male or Female): ";
    cin >> gender;

    // convert whole input to lowercase safely
    for (char &c : gender) {
        c = tolower(static_cast<unsigned char>(c));
    }

    if (gender == "male") {
        p[i].gender = "Male";
        break;
    }
    else if (gender == "female") {
        p[i].gender = "Female";
        break;
    }
    else {
        cout << "Invalid input! Please enter Male or Female\n";
    }
}


// weight
    while(true){
         cout<<"Enter weight of patient (kg) :" ;
       if(cin>>p[i].weight && p[i].weight > 0){
                 break;
      }else{
          cout<<"Invalid weight! Enter a postive number.\n";
           cin.clear();
             cin.ignore(numeric_limits<streamsize>::max(),'\n');
}
}   
 
        // ADDRESS
        while (true) {
            cout << "Enter address: ";
            getline(cin, p[i].address);
            if (!isEmptyOrSpaces(p[i].address)) break;
            cout << "Address cannot be empty or spaces only!\n";
        }

        // PHONE NUMBER
        string phone;
        while (true) {
            cout << "Enter phone number (10 digits): ";
            cin >> phone;
            bool valid = true;
            
          if (phone.length() != 10){
            valid = false;
          }  
          // digit only check
          for (char c : phone){
            if (!isdigit(static_cast<unsigned char>(c))){
                valid = false;
                break;
            }
          }if (valid){
            p[i].phonenumber = phone;
            break;
          } else {
            cout << "Invalid phone number! Must be exacltly 10 digits.\n";
          }
        }

        // EMERGENCY CONTACT
        string  emergencycontact;
        while (true){
            cout << "Enter emergency cotact (10 digits): ";
            cin >> emergencycontact;
            bool valid = true;
           if (emergencycontact.length() != 10) {
            valid = false;
           }
           for(char c : emergencycontact){
            if(!isdigit(static_cast<unsigned char>(c))){
                valid = false;
                break;
            }
        }if(valid){
                p[i].emergencycontact = emergencycontact;
                break;
            }else{
                cout << "Invalid Emergency contact ! must be exacltly 10 digits.\n ";
            }
           }
    

 string bloodtype;
        while(true){
            cout << "Enter Blood type (A-,A+,B-,B+,AB-,AB+,O-,O+ ) :";
            cin >> bloodtype;

            for (char &c : bloodtype){
                c = toupper(static_cast<unsigned char>(c));
            }

          if(bloodtype == "A+" || bloodtype == "A-" || bloodtype == "B+" || bloodtype == "B-" ||
               bloodtype == "AB+" || bloodtype == "AB-" || bloodtype == "O+" || bloodtype == "O-"){
                 p[i].bloodtype = bloodtype;
         break;
    } else {
        cout << "Invalid input! please enter a valid blood type.\n";
        cin.clear();
        cin.ignore(1000,'\n');
    }
}// NATIONALITY
        while (true) {
            cout << "Enter nationality: ";
            getline(cin, p[i].nationality);
            if (!isEmptyOrSpaces(p[i].nationality)) break;
            cout << "Nationality cannot be empty or spaces only!\n";
        }

        // MEDICAL HISTORY
        while (true) {
            cout << "Enter Medical History & Examination(Patient Symptoms or Previous Diagnosis) : ";
            getline(cin, p[i].medicalhistory);
            if (!isEmptyOrSpaces(p[i].medicalhistory)) break;
            cout << "Medical history cannot be empty or spaces only!\n";
        }

        // PROGRESS LOGS
        while (true) {
            cout << "Enter progress logs(follow up notes (Doctor or Nurse)): ";
            string log;
             getline(cin,log);
            if (!isEmptyOrSpaces(log)) {
                p[i].progresslogs = "[" + getcurrentDateTime() + "] " + log;
                 break;
                }
            cout << "Progress logs cannot be empty or spaces only!\n";
        }

        cout << "--------------------------------------------------------\n";
    }

    n += num;
}
       
// Display all stored patient information
 void listofpatient(struct Patient *p,int  &n) {
    if(n == 0){
        cout << "No patients to display.\n";
        return;}
    cout<<"\n======list of patient======\n";
for (int i=0;i<n;i++){
      cout << left << setw(20) << "NAME"                          << setw(20)<<capitalizeFullname(p[i].name)<<endl;
      cout << left << setw(20)  <<"Id"                            << setw(20)<<p[i].id<<endl;
      cout << left << setw(20)  << "AGE"                          << setw(20)<<p[i].age<<endl;
      cout << left << setw(20) << "GENDER"                        << setw(20)<<capitalizeFullname(p[i].gender)<<endl; 
      cout << left << setw(20) << "WEIGHT(kg)"                    << setw(20)<<p[i].weight<< endl;   
      cout << left << setw(20) << "ADDRESS"                       << setw(20)<<capitalizeFullname(p[i].address)<<endl;  
      cout << left << setw(20) << "PHONENUMBER"                   << setw(20)<<p[i].phonenumber << endl; 
      cout << left << setw(20) << "EMERGENCYCONTACT"              << setw(20)<<p[i].emergencycontact<<endl;
      cout << left << setw(20) << "BLOODTYPE"                     << setw(20)<<p[i].bloodtype<<endl;
      cout << left << setw(20) << "NATIONALITY"                   << setw(20)<<capitalizeFullname(p[i].nationality)<<endl;
      cout << left << setw(20) << "MEDICALHISTORY"                << setw(20)<<capitalizeFullname(p[i].medicalhistory)<<endl;
      cout << left << setw(20) << "PROGRESSLOGS"                  << setw(20)<<capitalizeFullname(p[i].progresslogs)<<endl;
      cout <<"\n-----------------------------------------------------------------------\n";
     

}
}
 

 // Display details of a single patient
void displaypatientsearchResult(const Patient &p) {
    cout << left  << setw(20) << "Name:"               << capitalizeFullname(p.name) << endl;
    cout << left  << setw(20) << "ID:"                 << p.id << endl;
    cout << left  << setw(20) << "Age:"                << p.age << endl;
    cout << left  << setw(20) << "Gender:"             << capitalizeFullname(p.gender) << endl;
    cout << left  << setw(20) << "Weight (kg):"        << p.weight << endl;
    cout << left  << setw(20) << "Address:"            << capitalizeFullname(p.address) << endl;
    cout << left  << setw(20) << "Phone:"              << p.phonenumber << endl;
    cout << left  << setw(20) << "Emergency Contact:"  << p.emergencycontact << endl;
    cout << left  << setw(20) << "Blood Type:"         << capitalizeFullname(p.bloodtype) << endl;
    cout << left  << setw(20) << "Nationality:"        << capitalizeFullname(p.nationality) << endl;
    cout << left  << setw(20) << "Medical History:"    << capitalizeFullname(p.medicalhistory) << endl;
    cout << left  << setw(20) << "Progress Logs:"      << capitalizeFullname(p.progresslogs) << endl;
    cout << "\n===================================\n";
}

// search by name or id (case-insensitive)
 
 void searchbynameorId(Patient *p, int &n){
    if(n == 0){
        cout << "No patients to search.\n";
        cout << "please  add patients first!\n";
        return;
    }
    string key ;
    cout << "\n====== search patient ======\n";
    cout << "Enter patient Name or Id:";
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    getline(cin,key);

    if (key.empty()){
        cout << " search key cannot be empty.\n";
        return;
    }
    key = tolowerstring(key);
    bool found = false;

    for(int i=0; i<n; i++){
        if (tolowerstring(p[i].name) ==key || tolowerstring(p[i].id) == key){
            displaypatientsearchResult(p[i]);
            found = true;
            break;
        }
    }
  if (!found){
    cout << "    Patient not found.\n ";
  }
 }
   // Update existing patient information
 void updatepatient(Patient *p, int &n) {
    if (n == 0) {
        cout << "\n===== Update Patient Info =====\n";
        cout << "No patients to update.\n";
        return;
    }

    string key;
    cout << "\n====== Update Patient ======\n";
    cout << "Enter patient Name or ID: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, key);

    string searchKey = tolowerstring(key);
    bool found = false;

    for (int i = 0; i < n; i++) {
        if (tolowerstring(p[i].name) == searchKey || tolowerstring(p[i].id) == searchKey) {

            found = true;

            cout << "\nPatient found!\n";
            displaypatientsearchResult(p[i]);

            cout << "\nEnter new data (leave empty to keep current value):\n";

            string input;

            cout << "Name (" << p[i].name << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].name = input;

            cout << "Id (" << p[i].id  << "): ";
            getline(cin,input);
            if(!input.empty()) p[i].id = input;

            cout << "Age (" << p[i].age << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].age = stoi(input);

            cout << "Gender (" << p[i].gender << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].gender = input;

            cout << "Weight (" << p[i].weight << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].weight = stoi(input);

            cout << "Address (" << p[i].address << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].address = input;

            cout << "Phone (" << p[i].phonenumber << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].phonenumber = (input);

            cout << "Emergency Contact (" << p[i].emergencycontact << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].emergencycontact = stoi(input);

            cout << "Blood Type (" << p[i].bloodtype << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].bloodtype = input;

            cout << "Nationality (" << p[i].nationality << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].nationality = input;

            cout << "Medical History (" << p[i].medicalhistory << "): ";
            getline(cin, input);
            if (!input.empty()) p[i].medicalhistory = input;

            cout << "Progress Logs (follow-up notes) (" << p[i].progresslogs << "): ";
            getline(cin, input);
            if (!input.empty()){
                string timestamp = getcurrentDateTime();
                if (!p[i].progresslogs.empty()) p[i].progresslogs +="\n";

                p[i].progresslogs += "[" + timestamp + "]" + input;
            }

            cout << "\nPatient updated successfully!\n";
             displaypatientsearchResult(p[i]);
            return;
        }
    }

    if (!found) {
        cout << "Patient not found.\n";
    }
}
// delete one or all patient records
    void Deletepatient(Patient *p, int &n) {
    if (n == 0) {
        cout << "No patients to delete.\n";
        return;
    }

    int choice;
    cout << "\n=========== DELETE PATIENT ===========\n";
    cout << "1. Delete ONE patient\n";
    cout << "2. Delete ALL patients\n";
    cout << "Choose an option: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        return;
    }

    // -------- DELETE ONE --------
    if (choice == 1) {
        string key;
        cout << "\nEnter patient Name or ID to delete: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, key);

        string searchKey = tolowerstring(key);
        int index = -1;

        for (int i = 0; i < n; i++) {
            if (tolowerstring(p[i].name) == searchKey ||
                tolowerstring(p[i].id) == searchKey) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            cout << "Patient not found.\n";
            return;
        }

        // Shift left
        for (int i = index; i < n - 1; i++) {
            p[i] = p[i + 1];
        }

        n--;
        cout << "Patient deleted successfully.\n";
    }

    // -------- DELETE ALL --------
    else if (choice == 2) {
        char confirm;
        cout << "\n This will delete ALL patient records!\n";
        cout << "Are you sure? (y/n): ";
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            n = 0;   // logical deletion
            cout << "All patient records deleted successfully.\n";
        } else {
            cout << "Operation cancelled.\n";
        }
    }

    else {
        cout << "Invalid option.\n";
    }
}
    // Book, view, or cancel appointments
void appointmentmenu(Patient *p,int &n) {
    if (n == 0) {
        cout << "No patients available.\n";
        return;
    }
    string key;
    cout << "\n========== APPOINTMENT MENU ==========\n";
    cout << "Enter patient Name or ID: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, key);

    key = tolowerstring(key);
    int idx = -1;

    for (int i = 0; i < n; i++) {
        if (tolowerstring(p[i].name) == key ||
            tolowerstring(p[i].id) == key) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "Patient not found.\n";
        return;
    }

    int choice;
    cout << "\nPatient: " << capitalizeFullname(p[idx].name) << endl;
    cout << "1. Book Appointment\n";
    cout << "2. View Appointment\n";
    cout << "3. Cancel Appointment\n";
    cout << "Choose option: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice) {

        case 1:
            cout << "Enter appointment date (YYYY-MM-DD): ";
            getline(cin, p[idx].appointmentdate);

            cout << "Enter appointment time (HH:MM): ";
            getline(cin, p[idx].appointmenttime);

            p[idx].hasAppointment = true;
            cout << "Appointment booked successfully.\n";
            break;

        case 2:
             if  (!p[idx].hasAppointment) {
                cout << "No appointment scheduled.\n";
            } else {
                cout << "\n--- Appointment Details ---\n";
                cout << "Date: " << p[idx].appointmentdate << endl;
                cout << "Time: " << p[idx].appointmenttime << endl;
            }
            break;

        case 3:
            if (!p[idx].hasAppointment) {
                cout << "No appointment to cancel.\n";
            } else {
                p[idx].hasAppointment = false;
                p[idx].appointmentdate = "";
                p[idx].appointmenttime = "";
                cout << "Appointment cancelled successfully.\n";
            }
            break;

        default:
            cout << "Invalid option.\n";
    }
}
// laboratory, medication, and other payment
void paymentMenu(Patient *p, int &n) {
    if (n == 0) {
        cout << "No patients available.\n";
        return;
    }

    string key;
    cout << "\n=========== PAYMENT MENU ===========\n";
    cout << "Enter Patient Name or ID: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, key);

    key = tolowerstring(key);
    int idx = -1;

    for (int i = 0; i < n; i++) {
        if (tolowerstring(p[i].name) == key || tolowerstring(p[i].id) == key) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "Patient not found.\n";
        return;
    }

    int choice;
    bool done = false;

    while (!done) {
        cout << "\nPatient: " << capitalizeFullname(p[idx].name)
             << " | ID: " << p[idx].id << endl;

        cout << "Current Total: " << p[idx].totalPayment << "\n\n";

        cout << "1. Add Laboratory Fee\n";
        cout << "2. Add Medication Fee\n";
        cout << "3. Add Other Charges\n";
        cout << "4. View Payment Summary\n";
        cout << "5. Finalize Payment\n";
        cout << "Choose option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        float amount;

        switch (choice) {
            case 1:
                cout << "Enter Laboratory Fee: ";
                cin >> amount;
                if (amount >= 0) p[idx].labFee += amount;
                break;

            case 2:
                cout << "Enter Medication Fee: ";
                cin >> amount;
                if (amount >= 0) p[idx].medicationFee += amount;
                break;

            case 3:
                cout << "Enter Other Charges: ";
                cin >> amount;
                if (amount >= 0) p[idx].otherFee += amount;
                break;

            case 4:
                cout << "\n--- Payment Summary ---\n";
                cout << "Lab Fee(in birr): " << p[idx].labFee << endl;
                cout << "Medication Fee(in birr): " << p[idx].medicationFee << endl;
                cout << "Other Fee(in birr): " << p[idx].otherFee << endl;
                cout << "Total(in birr): " << p[idx].totalPayment << endl;
                break;

            case 5:
                p[idx].totalPayment =
                    p[idx].labFee +
                    p[idx].medicationFee +
                    p[idx].otherFee;

                p[idx].paymentDate = getcurrentDateTime();
                p[idx].isPaid = true;

                cout << "\nPayment finalized successfully!\n";
                done = true;
                break;

            default:
                cout << "Invalid option.\n";
        }
    }
    cout << "\nReturning to main menu\n";
    return ;
}
  // Save all patient data to file
void savetofile(Patient *p, int &n) { 
    ofstream  outfile("Patient.txt");

    if(!outfile){ 
        cout <<" Error : could not open file for saving.\n";
        return;
}
  
 for(int i=0;i<n;i++){
      outfile   << p[i].name << "|" 
                << p[i].id << "|"
                << p[i].age << "|"
                << p[i].gender << "|"
                << p[i].weight << "|"
                << p[i].address << "|"
                << p[i].phonenumber << "|"
                << p[i].emergencycontact << "|"
                << p[i].bloodtype << "|"
                << p[i].nationality << "|"
                << p[i].medicalhistory << "|"
                << p[i].progresslogs << "|"
                << p[i].labFee << "|"
                << p[i].medicationFee << "|"
                 << p[i].otherFee << "|"
                 << p[i].totalPayment << "|"
                 << p[i].paymentDate << "|"
                 << p[i].isPaid << "|"
                 << p[i].appointmentdate << "|"
                 << p[i].appointmenttime << "|"
                 << p[i].hasAppointment << "\n";
    }

 outfile.close();
}
      // Load patient data from file at program start
void loadfromfile(Patient *&p , int &n){
    ifstream infile("patient.txt");

    if(!infile) {
     p = nullptr;
     n = 0; // file does not exist yet (first run)
      return;}
      p = nullptr;
      n =0;

string line;

    while(getline(infile,line)){
        if (line.empty() )continue;//skip empty lines
     
        Patient temp ;
        stringstream ss (line);

        getline(ss,temp.name , '|');
        getline(ss,temp.id ,'|');
        
        ss >> temp.age; ss.ignore();
        getline(ss,temp.gender,'|');

        ss >> temp.weight; ss.ignore();
        getline(ss,temp.address,'|');
        getline(ss,temp.phonenumber,'|');

        getline(ss,temp.emergencycontact,'|'); 
        getline(ss,temp.bloodtype,'|');
        getline(ss,temp.nationality,'|');
        getline(ss,temp.medicalhistory,'|');
        getline(ss,temp.progresslogs,'|');

        ss >> temp.labFee; ss.ignore();
        ss >> temp.medicationFee; ss.ignore();
        ss >> temp.otherFee; ss.ignore();
        ss >> temp.totalPayment; ss.ignore();

        getline(ss, temp.paymentDate, '|');
        ss >> temp.isPaid;

       getline(ss, temp.appointmentdate, '|');
       getline(ss, temp.appointmenttime, '|');
       ss >> temp.hasAppointment;



       Patient *newArr = new Patient[n + 1];
        for (int i = 0; i < n; i++)
            newArr[i] = p[i];

        newArr[n] = temp;

        delete[] p;
        p = newArr;
        n++;
    }
  infile.close();
}
 // Display system and developer information
void info(){
        cout << "=============== ABOUT THE SYSTEM ================\n";
        cout << "This is a Patient Records Management System designed to help\n";
        cout << "healthcare professionals manage patient records efficiently.\n";
        cout << "Features include:\n";
        cout << "- Registering new patients\n";
        cout << "- Searching for patients by name or id\n";
        cout << "- Logging patient Progress\n";
        cout << "- Editing patient profiles\n";
        cout << "- Deleting patient records\n";
        cout << "- Viewing system statistics\n";
        cout << "- as also having and seeing appointement\n";
        cout << "For more information, please refer to the documentation.\n";
        cout << "==================================================\n";
        cout << "Developed by: \n";
        cout << "- Eden Tesfaye                UUR01387/17\n";
        cout << "- Fenet Dereje                UUR01627/17\n";
        cout << "- Kassahun Ayalew              UUR 01750/17\n";
        cout << "- sinemister mekonen          UUR02464/17\n";      
        cout << "- Tinbit Betselot             UUR01672/17\n";
        cout << "- Yohannes Dereje             UUR01688/17\n";
        cout << "- Leul seyum                  Uur 02242/17\n";
        cout << "==================================================\n";
        cout << "Patient Records Management System.\n";
        cout << "Written in C++.\n";
        cout << "==================================================\n";
}
int main(){
    Patient *p = nullptr;
       int n=0 ;
    loadfromfile(p,n); // Load data when program starts
    int choice;
while(true) {
   // Main menu
    cout<<"\n============== Patient information system===============\n";
    cout<<"1. Register patient\n";
    cout<<"2. List of  patients\n";
    cout<<"3. Search patients\n";
    cout<<"4. Update patients\n";
    cout<<"5. Delete patients\n";
    cout<<"6. Payment Menu\n";
    cout<<"7. patient Appointment menu\n ";
    cout<<"8. Information about the system\n";
    cout<<"9. Exit\n";
    cout<<"choose an option : ";

   if (!(cin >> choice)){
    cin.clear();
    cin.ignore(1000,'\n');
    cout<<"Invalid input! Enter a number.\n";
    continue;
   }
    switch(choice){
        case 1:registerpatient(p,n);
                savetofile(p,n);
                break;
        case 2:listofpatient(p,n); break;
        case 3:searchbynameorId(p,n);break;
        case 4:updatepatient(p,n);
               savetofile(p,n);
                break;
        case 5: Deletepatient(p,n);
               savetofile(p,n);
                break;
        case 6:  
                paymentMenu(p, n);
                savetofile(p, n);
                break;
        case 7:appointmentmenu(p,n);
               savetofile(p,n);
               break;

        case 8: info();
               savetofile;
                break;
        case 9: 
            savetofile(p,n);
            delete[] p; 
            cout << "Exiting program.\n"; 
            return 0;
        default: cout << "Invalid choice!\n";
    } 
}
}       