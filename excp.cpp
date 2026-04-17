#include<bits/stdc++.h>
using namespace std;


class Level_1 {
public:
    virtual void showAccess() = 0; 
};


class Level_2 : virtual public Level_1 {
public:
    void student_Id() {
        cout << "Student ID: IT24632" << endl;
    }
    
    void showAccess() override {
        cout << "Access: Level 2 Granted." << endl;
    }
};


class Level_3 : virtual public Level_2 {
public:
    void showAccess() override {
        cout << "Access: Level 3 (Enhanced) Granted." << endl;
    }
};


class Level_4 : virtual public Level_2 {
public:
    void checkUserName(string name) {
        try {
            int length = 0;
            while (name[length] != '\0') length++; 

            if (name[0] >= '0' && name[0] <= '9') {
                throw "Exception: Name cannot start with a digit!";
            }

            bool isLetter = (name[0] >= 'A' && name[0] <= 'Z') || (name[0] >= 'a' && name[0] <= 'z');
            if (!isLetter) {
                throw "Exception: Name must start with an alphabetic character!";
            }

            for (int i = 0; i < length; i++) {
                if (name[i] == ' ') {
                    throw "Exception: Spaces are not allowed in the username!";
                }
            }

            if (length != 8) {
                throw "Exception: Username must be exactly 8 characters long!";
            }

            // Verify all characters are alphanumeric
            for (int i = 0; i < length; i++) {
                bool charIsAlphaNum = (name[i] >= 'A' && name[i] <= 'Z') || 
                                      (name[i] >= 'a' && name[i] <= 'z') || 
                                      (name[i] >= '0' && name[i] <= '9');
                if (!charIsAlphaNum) {
                    throw "Exception: Username contains invalid special characters!";
                }
            }

            cout << "Username '" << name << "' validated successfully!" << endl;
        } 

        catch (const char* msg) {
            cout << "Caught Error: " << msg << endl;
        }
    }
};

// Level 5: Multiple Inheritance (Diamond Structure)
class Level_5 : public Level_3, public Level_4 {
public:
    // Resolving ambiguity for showAccess
    void showAccess() override {
        cout << "Access: Level 5 (Root/Administrative) Granted." << endl;
    }
};

int main() {
    // Level 5 object running and passing values
    Level_5 userObj;

    cout << "--- Level 2 Data ---" << endl;
    userObj.student_Id();

    cout << "\n--- Level 4 Validation (Exception Handling) ---" << endl;
    
    // Testing logic
    cout << "Test 1 (Starts with digit): ";
    userObj.checkUserName("1shakil");

    cout << "Test 2 (Contains space): ";
    userObj.checkUserName("shakil haque");

    cout << "Test 3 (Wrong length): ";
    userObj.checkUserName("shakil1");

    cout << "Test 4 (Valid): ";
    userObj.checkUserName("shakil420");

    cout << "\n--- Level 5 Ambiguity Resolution ---" << endl;
    userObj.showAccess();

    return 0;
}