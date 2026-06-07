#include <iostream>
#include <string>
#include <limits>
using namespace std;

#include "UserAuthentication.h"
#include "SmartHome.h"
#include "SmartLight.h"
#include "Thermostat.h"
#include "SecurityCamera.h"
#include "SmartLock.h"
#include "SmartSpeaker.h"
#include "Room.h"
#include "Automation.h"
#include "EnergyLog.h"

// ============================================================
//  main.cpp
//  Smart Home Device Simulator
//  Entry point with authentication and full interactive menu
// ============================================================

// --- Helper: clear input buffer ---
void clearBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// --- Beautiful ASCII banner ---
void printBanner() {
    cout<<endl;
    cout<<"  *=======================================================*"<<endl;
    cout<<"  |                                                       |"<<endl;
    cout<<"  |       _____                      _     _   _         |"<<endl;
    cout<<"  |      / ____|                    | |   | | | |        |"<<endl;
    cout<<"  |     | (___  _ __ ___   __ _ _ __| |_  | |_| | ___   |"<<endl;
    cout<<"  |      \\___ \\| '_ ` _ \\ / _` | '__| __|  \\   // / _ \\ |"<<endl;
    cout<<"  |      ____) | | | | | | (_| | |  | |_    | | | (_) ||"<<endl;
    cout<<"  |     |_____/|_| |_| |_|\\__,_|_|   \\__|   |_|  \\___/ |"<<endl;
    cout<<"  |                                                       |"<<endl;
    cout<<"  |       H O M E    D E V I C E    S I M U L A T O R   |"<<endl;
    cout<<"  |                                                       |"<<endl;
    cout<<"  |            [ Powered by OOP & C++ ]                  |"<<endl;
    cout<<"  |                                                       |"<<endl;
    cout<<"  *=======================================================*"<<endl;
    cout<<endl;
}

// --- Login screen ---
void printLoginBanner() {
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<"  |                  USER AUTHENTICATION                  |"<<endl;
    cout<<"  |             Please log in to continue                 |"<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<endl;
}

// --- Section divider ---
void printDivider(string title) {
    cout<<endl;
    cout<<"  ========================================================"<<endl;
    cout<<"   >> "<<title<<endl;
    cout<<"  ========================================================"<<endl;
}

// --- Main menu ---
void printMainMenu() {
    cout<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<"  |                    MAIN MENU                          |"<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<"  |  1. Device Management                                 |"<<endl;
    cout<<"  |  2. Room Management                                   |"<<endl;
    cout<<"  |  3. Automation Rules                                  |"<<endl;
    cout<<"  |  4. Energy Monitoring                                 |"<<endl;
    cout<<"  |  5. Security & Access Control                         |"<<endl;
    cout<<"  |  6. Voice Command Simulation                          |"<<endl;
    cout<<"  |  7. Guest Access Management                           |"<<endl;
    cout<<"  |  8. Home Summary                                      |"<<endl;
    cout<<"  |  9. Logout                                            |"<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<"  Enter choice: ";
}

// --- Device sub-menu ---
void printDeviceMenu() {
    cout<<endl;
    cout<<"  +----------------------------+"<<endl;
    cout<<"  |     DEVICE MANAGEMENT      |"<<endl;
    cout<<"  +----------------------------+"<<endl;
    cout<<"  | 1. Add SmartLight          |"<<endl;
    cout<<"  | 2. Add Thermostat          |"<<endl;
    cout<<"  | 3. Add SecurityCamera      |"<<endl;
    cout<<"  | 4. Add SmartLock           |"<<endl;
    cout<<"  | 5. Add SmartSpeaker        |"<<endl;
    cout<<"  | 6. List All Devices        |"<<endl;
    cout<<"  | 7. View Device Status      |"<<endl;
    cout<<"  | 8. Generate All Reports    |"<<endl;
    cout<<"  | 9. Remove a Device         |"<<endl;
    cout<<"  | 0. Back                    |"<<endl;
    cout<<"  +----------------------------+"<<endl;
    cout<<"  Enter choice: ";
}

// ===========================================================
//  MAIN
// ===========================================================
int main() {
    printBanner();

    // --- Authentication setup ---
    // Two default accounts: owner and admin
    UserAuthentication owner("Arslan", "home123", "owner");
    UserAuthentication adminAcc("admin", "admin123", "admin");

    printLoginBanner();

    bool authenticated = false;
    int loginAttempts = 0;

    while(!authenticated && loginAttempts < 3) {
        string inputUser, inputPass;
        cout<<"  Username: ";
        cin>>inputUser;
        cout<<"  Password: ";
        cin>>inputPass;
        cout<<endl;

        if(owner.login(inputUser, inputPass)) {
            authenticated = true;
        } else if(adminAcc.login(inputUser, inputPass)) {
            authenticated = true;
        } else {
            loginAttempts++;
            cout<<"  ["<<(3 - loginAttempts)<<" attempts remaining]"<<endl<<endl;
        }
    }

    if(!authenticated) {
        cout<<"  [SYSTEM] Too many failed attempts. Exiting."<<endl;
        return 1;
    }

    cout<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<"  |         ACCESS GRANTED - Welcome to SmartHome         |"<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;

    // --- Initialize SmartHome ---
    SmartHome *home = new SmartHome("SH001", "Arslan", "HomeNet_5G");

    // --- Pre-load sample devices on heap ---
    SmartLight *light1 = new SmartLight("SL001", "Living Room Light", "Living Room",
                                        "v2.1", 75, 4000, "#FFFFFF");
    SmartLight *light2 = new SmartLight("SL002", "Bedroom Light", "Bedroom",
                                        "v2.0", 50, 3000, "#FFE4B5");
    Thermostat *thermo = new Thermostat("TH001", "Main Thermostat", "Hallway",
                                        "v1.5", 22.0, 19.5, "auto");
    SecurityCamera *cam = new SecurityCamera("SC001", "Front Door Cam", "Entrance",
                                             "v3.0", "1080p", 7, 120);
    SmartLock *lock1 = new SmartLock("LK001", "Front Door Lock", "Entrance",
                                     "v1.2", 5.0, "idle", "4521");
    SmartSpeaker *speaker = new SmartSpeaker("SP001", "Living Room Speaker", "Living Room",
                                             "v4.0", 15.0, "idle", 60);

    // Register devices in SmartHome
    home->addDevice(light1);
    home->addDevice(light2);
    home->addDevice(thermo);
    home->addDevice(cam);
    home->addDevice(lock1);
    home->addDevice(speaker);

    // Pre-load rooms using new (heap)
    Room *living = new Room("RM001", "Living Room", 1);
    Room *bedroom = new Room("RM002", "Bedroom", 2);
    Room *entrance = new Room("RM003", "Entrance", 1);

    living->addDevice(light1);
    living->addDevice(speaker);
    bedroom->addDevice(light2);
    bedroom->addDevice(thermo);
    entrance->addDevice(cam);
    entrance->addDevice(lock1);

    home->addRoom(living);
    home->addRoom(bedroom);
    home->addRoom(entrance);

    // Pre-load automation
    Automation *auto1 = new Automation("RULE001", "motion_detected", "22:00");
    auto1->addAction("Turn on SmartLight at 30%");
    auto1->addAction("Start SecurityCamera recording");
    auto1->activate();
    home->addAutomation(auto1);

    Automation *auto2 = new Automation("RULE002", "sunrise", "06:00");
    auto2->addAction("Set Thermostat to cool mode at 20C");
    auto2->addAction("Unlock Front Door");
    auto2->activate();
    home->addAutomation(auto2);

    // Pre-load energy log
    EnergyLog *elog1 = new EnergyLog("EL001", "SL001");
    elog1->recordUsage("SL001", 1.2, "2026-06-01 08:00");
    elog1->recordUsage("SL001", 0.9, "2026-06-02 09:00");
    EnergyLog *elog2 = new EnergyLog("EL002", "TH001");
    elog2->recordUsage("TH001", 3.5, "2026-06-01 00:00");
    home->addEnergyLog(elog1);
    home->addEnergyLog(elog2);

    // --- Speaker connected services ---
    speaker->addConnectedService("Spotify");
    speaker->addConnectedService("SmartHome Hub");

    // ===========================================================
    //  MAIN INTERACTIVE LOOP
    // ===========================================================
    int mainChoice = -1;
    bool running = true;

    while(running) {
        printMainMenu();
        cin>>mainChoice;
        clearBuffer();

        switch(mainChoice) {

        // ============ 1. DEVICE MANAGEMENT ============
        case 1: {
            int devChoice = -1;
            bool devRunning = true;
            while(devRunning) {
                printDeviceMenu();
                cin>>devChoice;
                clearBuffer();

                if(devChoice == 1) {
                    // Add SmartLight
                    printDivider("Add SmartLight");
                    string id, name, loc, fw, hex;
                    int bright, ct;
                    cout<<"  Device ID    : "; cin>>id; clearBuffer();
                    cout<<"  Name         : "; getline(cin, name);
                    cout<<"  Location     : "; getline(cin, loc);
                    cout<<"  Firmware     : "; cin>>fw; clearBuffer();
                    cout<<"  Brightness(0-100): "; cin>>bright; clearBuffer();
                    cout<<"  Color Temp(K): "; cin>>ct; clearBuffer();
                    cout<<"  Hex Color    : "; cin>>hex; clearBuffer();
                    SmartLight *nl = new SmartLight(id, name, loc, fw, bright, ct, hex);
                    home->addDevice(nl);

                } else if(devChoice == 2) {
                    // Add Thermostat
                    printDivider("Add Thermostat");
                    string id, name, loc, fw, mode;
                    double target, current;
                    cout<<"  Device ID    : "; cin>>id; clearBuffer();
                    cout<<"  Name         : "; getline(cin, name);
                    cout<<"  Location     : "; getline(cin, loc);
                    cout<<"  Firmware     : "; cin>>fw; clearBuffer();
                    cout<<"  Target Temp  : "; cin>>target; clearBuffer();
                    cout<<"  Current Temp : "; cin>>current; clearBuffer();
                    cout<<"  Mode(heat/cool/auto): "; cin>>mode; clearBuffer();
                    Thermostat *nt = new Thermostat(id, name, loc, fw, target, current, mode);
                    home->addDevice(nt);

                } else if(devChoice == 3) {
                    // Add SecurityCamera
                    printDivider("Add SecurityCamera");
                    string id, name, loc, fw, res;
                    int sens, angle;
                    cout<<"  Device ID    : "; cin>>id; clearBuffer();
                    cout<<"  Name         : "; getline(cin, name);
                    cout<<"  Location     : "; getline(cin, loc);
                    cout<<"  Firmware     : "; cin>>fw; clearBuffer();
                    cout<<"  Resolution   : "; cin>>res; clearBuffer();
                    cout<<"  Sensitivity(1-10): "; cin>>sens; clearBuffer();
                    cout<<"  Angle(degrees): "; cin>>angle; clearBuffer();
                    SecurityCamera *nc = new SecurityCamera(id, name, loc, fw, res, sens, angle);
                    home->addDevice(nc);

                } else if(devChoice == 4) {
                    // Add SmartLock
                    printDivider("Add SmartLock");
                    string id, name, loc, fw, code;
                    cout<<"  Device ID    : "; cin>>id; clearBuffer();
                    cout<<"  Name         : "; getline(cin, name);
                    cout<<"  Location     : "; getline(cin, loc);
                    cout<<"  Firmware     : "; cin>>fw; clearBuffer();
                    cout<<"  Access Code  : "; cin>>code; clearBuffer();
                    SmartLock *nl2 = new SmartLock(id, name, loc, fw, 5.0, "idle", code);
                    home->addDevice(nl2);

                } else if(devChoice == 5) {
                    // Add SmartSpeaker
                    printDivider("Add SmartSpeaker");
                    string id, name, loc, fw;
                    int vol;
                    cout<<"  Device ID    : "; cin>>id; clearBuffer();
                    cout<<"  Name         : "; getline(cin, name);
                    cout<<"  Location     : "; getline(cin, loc);
                    cout<<"  Firmware     : "; cin>>fw; clearBuffer();
                    cout<<"  Volume(0-100): "; cin>>vol; clearBuffer();
                    SmartSpeaker *ns = new SmartSpeaker(id, name, loc, fw, 15.0, "idle", vol);
                    home->addDevice(ns);

                } else if(devChoice == 6) {
                    printDivider("All Devices");
                    home->listAllDevices();

                } else if(devChoice == 7) {
                    printDivider("Device Status");
                    string id;
                    cout<<"  Enter Device ID: "; cin>>id; clearBuffer();
                    SmartDevice *dev = home->findDevice(id);
                    if(dev != nullptr)
                        dev->getStatus();
                    else
                        cout<<"  [!] Device not found."<<endl;

                } else if(devChoice == 8) {
                    home->generateAllReports();

                } else if(devChoice == 9) {
                    printDivider("Remove Device");
                    string id;
                    cout<<"  Enter Device ID to remove: "; cin>>id; clearBuffer();
                    home->removeDevice(id);

                } else if(devChoice == 0) {
                    devRunning = false;
                } else {
                    cout<<"  [!] Invalid choice."<<endl;
                }
            }
            break;
        }

        // ============ 2. ROOM MANAGEMENT ============
        case 2: {
            printDivider("Room Management");
            cout<<"  1. List all rooms"<<endl;
            cout<<"  2. View room status"<<endl;
            cout<<"  3. Add new room"<<endl;
            cout<<"  4. Assign device to room"<<endl;
            cout<<"  5. Turn off all in a room"<<endl;
            cout<<"  Enter choice: ";
            int rc; cin>>rc; clearBuffer();

            if(rc == 1) {
                home->listRooms();
            } else if(rc == 2) {
                string id;
                cout<<"  Room ID: "; cin>>id; clearBuffer();
                Room *r = home->findRoomByID(id);
                if(r) r->getRoomStatus();
                else cout<<"  [!] Room not found."<<endl;
            } else if(rc == 3) {
                string id, name; int floor;
                cout<<"  Room ID  : "; cin>>id; clearBuffer();
                cout<<"  Room Name: "; getline(cin, name);
                cout<<"  Floor    : "; cin>>floor; clearBuffer();
                Room *nr = new Room(id, name, floor);
                home->addRoom(nr);
            } else if(rc == 4) {
                string rid, did;
                cout<<"  Room ID  : "; cin>>rid; clearBuffer();
                cout<<"  Device ID: "; cin>>did; clearBuffer();
                Room *r = home->findRoomByID(rid);
                SmartDevice *d = home->findDevice(did);
                if(r && d) r->addDevice(d);
                else cout<<"  [!] Room or Device not found."<<endl;
            } else if(rc == 5) {
                string rid;
                cout<<"  Room ID: "; cin>>rid; clearBuffer();
                Room *r = home->findRoomByID(rid);
                if(r) r->turnAllOff();
                else cout<<"  [!] Room not found."<<endl;
            }
            break;
        }

        // ============ 3. AUTOMATION RULES ============
        case 3: {
            printDivider("Automation Rules");
            cout<<"  1. List all rules"<<endl;
            cout<<"  2. Add new rule"<<endl;
            cout<<"  3. Activate/Deactivate rule"<<endl;
            cout<<"  4. Simulate trigger evaluation"<<endl;
            cout<<"  Enter choice: ";
            int ac; cin>>ac; clearBuffer();

            if(ac == 1) {
                home->listAutomations();
            } else if(ac == 2) {
                string id, cond, time, action;
                cout<<"  Rule ID   : "; cin>>id; clearBuffer();
                cout<<"  Condition : "; getline(cin, cond);
                cout<<"  Time(HH:MM): "; cin>>time; clearBuffer();
                Automation *na = new Automation(id, cond, time);
                cout<<"  Action    : "; clearBuffer(); getline(cin, action);
                na->addAction(action);
                na->activate();
                home->addAutomation(na);
            } else if(ac == 3) {
                cout<<"  (Demo) Evaluating all rules with condition 'motion_detected' at '22:00':"<<endl;
                home->runAllAutomations("motion_detected", "22:00");
            } else if(ac == 4) {
                string cond, time;
                cout<<"  Condition: "; getline(cin, cond);
                cout<<"  Time     : "; cin>>time; clearBuffer();
                home->runAllAutomations(cond, time);
            }
            break;
        }

        // ============ 4. ENERGY MONITORING ============
        case 4: {
            printDivider("Energy Monitoring");
            cout<<"  1. View energy dashboard"<<endl;
            cout<<"  2. Record usage manually"<<endl;
            cout<<"  3. Compare to average"<<endl;
            cout<<"  Enter choice: ";
            int ec; cin>>ec; clearBuffer();

            if(ec == 1) {
                home->getEnergyDashboard();
            } else if(ec == 2) {
                string logID, devID, ts;
                double kwh;
                cout<<"  Log ID   : "; cin>>logID; clearBuffer();
                cout<<"  Device ID: "; cin>>devID; clearBuffer();
                cout<<"  kWh      : "; cin>>kwh; clearBuffer();
                cout<<"  Timestamp: "; getline(cin, ts);
                EnergyLog *nel = new EnergyLog(logID, devID);
                nel->recordUsage(devID, kwh, ts);
                home->addEnergyLog(nel);
            } else if(ec == 3) {
                double avg;
                cout<<"  Average kWh: "; cin>>avg; clearBuffer();
                cout<<"  [Using first log for comparison]"<<endl;
                elog1->compareToAverage(avg);
            }
            break;
        }

        // ============ 5. SECURITY & ACCESS CONTROL ============
        case 5: {
            printDivider("Security & Access Control");
            cout<<"  1. Lock front door"<<endl;
            cout<<"  2. Unlock front door (code)"<<endl;
            cout<<"  3. View access history"<<endl;
            cout<<"  4. Start camera recording"<<endl;
            cout<<"  5. Capture snapshot"<<endl;
            cout<<"  6. Set motion sensitivity"<<endl;
            cout<<"  Enter choice: ";
            int sc; cin>>sc; clearBuffer();

            if(sc == 1) {
                lock1->lock();
            } else if(sc == 2) {
                string code;
                cout<<"  Enter access code: "; cin>>code; clearBuffer();
                if(lock1->verifyCode(code))
                    lock1->unlock();
            } else if(sc == 3) {
                lock1->getAccessHistory();
            } else if(sc == 4) {
                cam->startRecording();
            } else if(sc == 5) {
                cam->captureSnapshot();
            } else if(sc == 6) {
                int sens;
                cout<<"  Sensitivity(1-10): "; cin>>sens; clearBuffer();
                cam->setMotionAlert(sens);
            }
            break;
        }

        // ============ 6. VOICE COMMAND SIMULATION ============
        case 6: {
            printDivider("Voice Command Simulation");
            cout<<"  Type a voice command (e.g. 'turn on living room light')"<<endl;
            cout<<"  > ";
            string cmd;
            getline(cin, cmd);
            speaker->processVoiceCommand(cmd);

            // Demonstrate operator== overloading
            cout<<endl;
            cout<<"  [Demo] Operator== comparison:"<<endl;
            SmartDevice *d1 = home->findDevice("SL001");
            SmartDevice *d2 = home->findDevice("SL002");
            if(d1 && d2) {
                if(*d1 == *d2)
                    cout<<"  Devices SL001 and SL002 are the SAME device."<<endl;
                else
                    cout<<"  Devices SL001 and SL002 are DIFFERENT devices."<<endl;
            }
            break;
        }

        // ============ 7. GUEST ACCESS MANAGEMENT ============
        case 7: {
            printDivider("Guest Access Management");
            cout<<"  1. Grant guest access"<<endl;
            cout<<"  2. List guests"<<endl;
            cout<<"  3. Verify guest code"<<endl;
            cout<<"  Enter choice: ";
            int gc; cin>>gc; clearBuffer();

            if(gc == 1) {
                string gname, code, expiry;
                cout<<"  Guest Name: "; getline(cin, gname);
                cout<<"  Code      : "; cin>>code; clearBuffer();
                cout<<"  Expires   : "; cin>>expiry; clearBuffer();
                owner.grantGuestAccess(gname, code, expiry);
            } else if(gc == 2) {
                owner.listGuests();
            } else if(gc == 3) {
                string code;
                cout<<"  Guest Code: "; cin>>code; clearBuffer();
                owner.verifyGuestCode(code);
            }
            break;
        }

        // ============ 8. HOME SUMMARY ============
        case 8: {
            home->displayHomeSummary();
            // Template demo
            cout<<endl;
            cout<<"  [Template Demo] findDevice<SmartLight>(\"SL001\"):"<<endl;
            SmartLight *found = home->findDeviceByType<SmartLight>("SL001");
            if(found) {
                cout<<"  Found SmartLight: "<<found->getName()
                    <<" | Brightness: "<<found->getBrightness()<<"%"<<endl;
            }
            cout<<endl;
            cout<<"  [Operator<< Demo] Printing device via stream:"<<endl;
            SmartDevice *d = home->findDevice("TH001");
            if(d) cout<<"  "<<*d<<endl;
            break;
        }

        // ============ 9. LOGOUT ============
        case 9: {
            owner.logout();
            running = false;
            break;
        }

        default:
            cout<<"  [!] Invalid option. Please choose 1-9."<<endl;
        }
    }

    cout<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<"  |       Thank you for using Smart Home Simulator        |"<<endl;
    cout<<"  |                    Goodbye!                           |"<<endl;
    cout<<"  +-------------------------------------------------------+"<<endl;
    cout<<endl;

    // SmartHome destructor frees all heap memory
    delete home;

    return 0;
}
