#include <iostream>
#include <fstream>
#include <conio.h>
#include <vector>
#include <string>
#include <unistd.h>  // For sleep function

using namespace std;

class Voter {
private:
    int voterId;
    string name;
    int age;
    string place;

public:
    void setVoterDetails(int id, string n, int a, string p) {
        voterId = id;
        name = n;
        age = a;
        place = p;
    }

    int getVoterId() {
        return voterId;
    }

    string getName() {
        return name;
    }

    int getAge() {
        return age;
    }

    string getPlace() {
        return place;
    }
};

class Candidate {
private:
    string name;
    int age;
    int id;

public:
    void setCandidateDetails(string n, int a, int d) {
        name = n;
        age = a;
        id = d;
    }

    string getName() {
        return name;
    }

    int getAge() {
        return age;
    }

    int getId() {
        return id;
    }
};

class Party {
private:
    string name;
    string position;

public:
    void setPartyDetails(string n, string p) {
        name = n;
        position = p;
    }

    string getName() {
        return name;
    }

    string getPosition() {
        return position;
    }
};

class Opening {
private:
    char au[10], ap[10], ch[10], choice[10];
    bool isLoggedIn;
    Candidate candidate;
    Party party;
    vector<Candidate> candidates;
    vector<Party> parties;
    vector<Voter> voters;

public:
    Opening() {
        isLoggedIn = false;
    }

    void start() {
        int a;
        cout << "_______________________________ Welcome to Voting Management System __________________________________\n";
        sleep(2);
        system("CLS");

    startMenu:  // Label for goto statement

        do {
            system("CLS");
            cout << "1. Admin\n";
            cout << "2. User\n";
            cout << "Please choose your option: ";
            cin >> a;
            system("CLS");

            const char* x = "username";
            const char* y = "admin";

            switch (a) {
                case 1: {
                    cout << "______________________WELCOME TO THE ADMIN MODULE________________________________________\n";

                    do {
                        cout << "Enter your username: ";
                        cin >> au;
                        cout << "Enter your password: ";
                        int i = 0;
                        while (true) {
                            char c = _getch();
                            if (c == '\r') {
                                ap[i] = '\0';
                                break;
                            } else if (c == '\b') {
                                if (i > 0) {
                                    i--;
                                    cout << "\b \b"; // Backspace effect
                                }
                            } else {
                                ap[i++] = c;
                                cout << "*";  // Mask password characters
                            }
                        }

                        if (strcmp(x, au) == 0 && strcmp(y, ap) == 0) {
                            cout << "\nLogin successful\n";
                            sleep(2);
                            system("CLS");
                            isLoggedIn = true;
                        } else {
                            cout << "\nIncorrect username or password.\n";
                            cout << "Do you want to retry? [yes/no]: ";
                            cin >> ch;
                        }
                    } while (ch[0] == 'y' && !isLoggedIn);

                    if (isLoggedIn) {
                        adminModule();
                    }
                    break;
                }
                case 2: {
                    userModule();
                    break;
                }
                default: {
                    cout << "Invalid option, please choose a valid option.\n";
                    cout << "Do you want to continue? [yes/no]: ";
                    cin >> choice;
                }
            }
        } while (choice[0] == 'y');
    }

    void adminModule() {
        do {
            cout << "1. Add Candidate\n";
            cout << "2. Remove Candidate\n";
            cout << "3. View Candidates\n";
            cout << "4. Add Party\n";
            cout << "5. Remove Party\n";
            cout << "6. View Party\n";
            cout << "7. Add Voter\n";
            cout << "8. View Voters\n";
            cout << "9. Exit Admin Module\n";
            cout << "Please choose an option: ";
            int option;
            cin >> option;

            switch (option) {
                case 1:
                    addCandidate();
                    break;
                case 2:
                    removeCandidate();
                    break;
                case 3:
                    viewCandidates();
                    break;
                case 4:
                    addParty();
                    break;
                case 5:
                    removeParty();
                    break;
                case 6:
                    viewParties();
                    break;
                case 7:
                    addVoter();
                    break;
                case 8:
                    viewVoters();
                    break;
                case 9:
                    cout << "Exiting Admin Module...\n";
                    isLoggedIn = false;
                    system("CLS");
                    return;
                default:
                    cout << "Invalid option, please try again.\n";
                    break;
            }

            if (isLoggedIn) {
                cout << "Do you want to continue in Admin Module? [yes/no]: ";
                cin >> ch;
            }
        } while (ch[0] == 'y');
    }

    void userModule() {
        do {
            system("CLS");
            cout << "______________________ USER MODULE ______________________\n";
            cout << "1. Vote\n";
            cout << "2. View Results\n";
            cout << "3. Back to Main Menu\n";
            cout << "Enter your choice: ";
            int choice;
            cin >> choice;

            switch (choice) {
                case 1:
                   
                
                    break;
                case 2:
                  
                    break;
                case 3:
                    return;
                default:
                    cout << "Invalid choice! Please try again.\n";
                    sleep(2);
            }
        } while (true);
    }

    void addCandidate() {
        string name;
        int age, id;
        cout << "Enter candidate name: ";
        cin >> name;
        cout << "Enter candidate age: ";
        cin >> age;
        cout << "Enter candidate ID: ";
        cin >> id;
        Candidate newCandidate;
        newCandidate.setCandidateDetails(name, age, id);
        candidates.push_back(newCandidate);
        cout << "Candidate added successfully!\n";

        ofstream file("candidates.txt", ios::app);
        if (file.is_open()) {
            file << "Candidate ID: " << id << ", Name: " << name << ", Age: " << age << endl;
            file.close();
        } else {
            cout << "Unable to open file\n";
        }
    }

    void removeCandidate() {
        ifstream file("candidates.txt");
        if (file.is_open()) {
            string line;
            cout << "List of candidates:\n";
            int count = 1;
            while (getline(file, line)) {
                cout << count << ". " << line << endl;
                count++;
            }
            file.close();

            int removeIndex;
            cout << "Enter the serial number of the candidate to remove: ";
            cin >> removeIndex;

            ifstream inputFile("candidates.txt");
            ofstream outputFile("temp.txt");
            int lineNumber = 1;
            while (getline(inputFile, line)) {
                if (lineNumber != removeIndex) {
                    outputFile << line << endl;
                }
                lineNumber++;
            }
            inputFile.close();
            outputFile.close();

            remove("candidates.txt");
            rename("temp.txt", "candidates.txt");

            cout << "Candidate removed successfully!\n";
        } else {
            cout << "Unable to open file\n";
        }
    }

    void viewCandidates() {
        ifstream file("candidates.txt");
        if (file.is_open()) {
            string line;
            cout << "List of candidates:\n";
            while (getline(file, line)) {
                cout << line << endl;
            }
            file.close();
        } else {
            cout << "Unable to open file\n";
        }
    }

    void addParty() {
        string partyName, partyPosition;
        cout << "Enter party name: ";
        cin.ignore();
        getline(cin, partyName);
        cout << "Enter party position: ";
        getline(cin, partyPosition);
        Party newParty;
        newParty.setPartyDetails(partyName, partyPosition);
        parties.push_back(newParty);

        ofstream file("Parties.txt", ios::app);
        if (file.is_open()) {
            file << "Party Name: " << partyName << ", Party Position: " << partyPosition << endl;
            file.close();
        } else {
            cout << "Unable to open file\n";
        }
    }

    void removeParty() {
        ifstream file("Parties.txt");
        if (file.is_open()) {
            string line;
            cout << "List of parties:\n";
            int count = 1;
            while (getline(file, line)) {
                cout << count << ". " << line << endl;
                count++;
            }
            file.close();

            int removeIndex;
            cout << "Enter the serial number of the party to remove: ";
            cin >> removeIndex;

            ifstream inputFile("Parties.txt");
            ofstream outputFile("temp2.txt");
            int lineNumber = 1;
            while (getline(inputFile, line)) {
                if (lineNumber != removeIndex) {
                    outputFile << line << endl;
                }
                lineNumber++;
            }
            inputFile.close();
            outputFile.close();

            remove("Parties.txt");
            rename("temp2.txt", "Parties.txt");

            cout << "Party removed successfully!\n";
        } else {
            cout << "Unable to open file\n";
        }
    }

    void viewParties() {
        ifstream file("Parties.txt");
        if (file.is_open()) {
            string line;
            cout << "List of parties:\n";
            while (getline(file, line)) {
                cout << line << endl;
            }
            file.close();
        } else {
            cout << "Unable to open file\n";
        }
    }

    void addVoter() {
        int id, age;
        string name, place;

        cout << "Enter Voter ID: ";
        cin >> id;
        cout << "Enter Voter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Voter Age: ";
        cin >> age;
        cout << "Enter Voter Place: ";
        cin.ignore();
        getline(cin, place);

        Voter newVoter;
        newVoter.setVoterDetails(id, name, age, place);
        voters.push_back(newVoter);

        ofstream file("voters.txt", ios::app);
        if (file.is_open()) {
            file << "Voter ID: " << id << ", Name: " << name << ", Age: " << age << ", Place: " << place << endl;
            file.close();
        } else {
            cout << "Unable to open file\n";
        }

        cout << "Voter added successfully!\n";
    }

    void viewVoters() {
        ifstream file("voters.txt");
        if (file.is_open()) {
            string line;
            cout << "List of voters:\n";
            while (getline(file, line)) {
                cout << line << endl;
            }
            file.close();
        } else {
            cout << "Unable to open file\n";
        }
    }
};

int main() {
    Opening opening;
    opening.start();
    return 0;
}
