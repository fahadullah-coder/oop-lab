#ifndef USERAUTHENTICATION_H
#define USERAUTHENTICATION_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ============================================================
//  UserAuthentication.h
//  Standalone class for login, role management, guest access
// ============================================================

struct GuestAccess {
    string guestName;
    string accessCode;
    string expiryTime; // e.g. "23:59"
};

class UserAuthentication {
private:
    string username;
    string passwordHash; // stores password directly (simplified)
    string role;         // "owner", "guest", "admin"
    bool isLoggedIn;
    vector<GuestAccess> guestList;

    string hashPassword(string pw); // simple hash simulation

public:
    UserAuthentication();
    UserAuthentication(string user, string password, string r);
    ~UserAuthentication();

    // Getters
    string getUsername() const;
    string getRole() const;
    bool getIsLoggedIn() const;

    // Auth methods
    bool login(string user, string password);
    void logout();
    bool verifyRole(string requiredRole) const;
    void grantGuestAccess(string guestName, string code, string expiry);
    void listGuests() const;
    bool verifyGuestCode(string code) const;
    void changePassword(string oldPw, string newPw);
};

#endif
