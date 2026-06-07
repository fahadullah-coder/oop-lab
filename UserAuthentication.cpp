#include "UserAuthentication.h"

// ============================================================
//  UserAuthentication.cpp
// ============================================================

// Simple hash: just reverses string + adds length (student-level)
string UserAuthentication::hashPassword(string pw) {
    string hashed = "";
    for(int i = (int)pw.size()-1; i >= 0; i--)
        hashed += pw[i];
    hashed += to_string(pw.size());
    return hashed;
}

UserAuthentication::UserAuthentication()
    : username("admin"), passwordHash(hashPassword("admin123")),
      role("admin"), isLoggedIn(false) {}

UserAuthentication::UserAuthentication(string user, string password, string r)
    : username(user), passwordHash(hashPassword(password)),
      role(r), isLoggedIn(false) {}

UserAuthentication::~UserAuthentication() {}

string UserAuthentication::getUsername() const { return username; }
string UserAuthentication::getRole() const { return role; }
bool UserAuthentication::getIsLoggedIn() const { return isLoggedIn; }

bool UserAuthentication::login(string user, string password) {
    if(user == username && hashPassword(password) == passwordHash) {
        isLoggedIn = true;
        cout<<"[Auth] Login successful. Welcome, "<<username<<"! Role: "<<role<<endl;
        return true;
    }
    cout<<"[Auth] Login FAILED. Invalid credentials."<<endl;
    return false;
}

void UserAuthentication::logout() {
    isLoggedIn = false;
    cout<<"[Auth] '"<<username<<"' has been logged out."<<endl;
}

bool UserAuthentication::verifyRole(string requiredRole) const {
    if(role == requiredRole || role == "admin") {
        return true;
    }
    cout<<"[Auth] Access denied. Required role: "<<requiredRole<<" | Your role: "<<role<<endl;
    return false;
}

void UserAuthentication::grantGuestAccess(string guestName, string code, string expiry) {
    GuestAccess g;
    g.guestName = guestName;
    g.accessCode = code;
    g.expiryTime = expiry;
    guestList.push_back(g);
    cout<<"[Auth] Guest access granted to '"<<guestName<<"' (code: "<<code<<", expires: "<<expiry<<")"<<endl;
}

void UserAuthentication::listGuests() const {
    cout<<"--- Guest Access List ---"<<endl;
    if(guestList.empty()) {
        cout<<"  No guests registered."<<endl;
    } else {
        for(int i = 0; i < (int)guestList.size(); i++) {
            cout<<"  ["<<i+1<<"] "<<guestList[i].guestName
                <<" | Code: "<<guestList[i].accessCode
                <<" | Expires: "<<guestList[i].expiryTime<<endl;
        }
    }
    cout<<"-------------------------"<<endl;
}

bool UserAuthentication::verifyGuestCode(string code) const {
    for(const GuestAccess &g : guestList) {
        if(g.accessCode == code) {
            cout<<"[Auth] Guest code verified for: "<<g.guestName<<endl;
            return true;
        }
    }
    cout<<"[Auth] Guest code invalid."<<endl;
    return false;
}

void UserAuthentication::changePassword(string oldPw, string newPw) {
    if(hashPassword(oldPw) == passwordHash) {
        passwordHash = hashPassword(newPw);
        cout<<"[Auth] Password changed successfully."<<endl;
    } else {
        cout<<"[Auth] Password change failed. Old password incorrect."<<endl;
    }
}
