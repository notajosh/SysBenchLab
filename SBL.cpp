#include <iostream>
#include "SBL.h"

using namespace std;

// Formatting Helpers

string padRight(string text, int width){
    string result = "";
    int len = text.length();

    if (len > width){
        for (int i = 0; i < width - 2; i++){
            result = result + text[i];
        }
        result = result + "..";
    } else{
        result = text;
        for (int i = len; i < width; i++){
            result = result + " ";
        }
    }
    return result;
}

void printLine(char ch, int length){
    for (int i = 0; i < length; i++){
        cout << ch;
    }
    cout << endl;
}

// Initialization & Allocation

void createLists(ListPC &LPC, ListSW &LSW, ListRel &LR){
    LPC.first = nullptr;
    LSW.first = nullptr;
    LSW.last = nullptr;
    LR.first = nullptr;
}

adrPC allocPC(infoPC data){
    adrPC p = new elmPC;
    p->info = data;
    p->next = nullptr;
    return p;
}

adrSW allocSW(infoSW data){
    adrSW s = new elmSW;
    s->info = data;
    s->next = nullptr;
    return s;
}

adrRel allocRel(infoRel data, adrPC P, adrSW S){
    adrRel r = new elmRel;
    r->info = data;
    r->pointerPC = P;
    r->pointerSW = S;
    r->next = nullptr;
    return r;
}

// --- Insertion ---

void insertFirstPC(ListPC &LPC, adrPC P){
    if (P != nullptr){
        P->next = LPC.first;
        LPC.first = P;
    }
}

void insertFirstRel(ListRel &LR, adrRel R){
    if (R != nullptr){
        R->next = LR.first;
        LR.first = R;
    }
}

void insertLastSW(ListSW &LSW, adrSW S){
    if (S != nullptr){
        if (LSW.first == nullptr){
            LSW.first = S;
            LSW.last = S;
        } else{
            LSW.last->next = S;
            LSW.last = S;
        }
    }
}

// Unique Lookups

adrPC findPC(ListPC LPC, string id){
    adrPC P = LPC.first;
    while (P != nullptr){
        if (P->info.idPC == id){
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adrSW findSW(ListSW LSW, string idOrName){
    adrSW S = LSW.first;
    while (S != nullptr){
        if (S->info.idSW == idOrName || S->info.name == idOrName){
            return S;
        }
        S = S->next;
    }
    return nullptr;
}

adrRel findRel(ListRel LR, string idPC, string idOrNameSW){
    adrRel R = LR.first;
    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerSW != nullptr){
            if (R->pointerPC->info.idPC == idPC &&
                (R->pointerSW->info.idSW == idOrNameSW || R->pointerSW->info.name == idOrNameSW)){
                return R;
            }
        }
        R = R->next;
    }
    return nullptr;
}

// Single Record Previews

void printSinglePC(adrPC P){
    if (P != nullptr){
        printLine('-', 44);
        cout << "  CURRENT PC DATA" << endl;
        printLine('-', 44);
        cout << "  " << padRight("PC ID", 14) << ": " << P->info.idPC << endl;
        cout << "  " << padRight("Room", 14) << ": " << P->info.room << endl;
        cout << "  " << padRight("Brand", 14) << ": " << P->info.brand << endl;
        cout << "  " << padRight("CPU", 14) << ": " << P->info.cpu << endl;
        printLine('-', 44);
    }
}

void printSingleSW(adrSW S){
    if (S != nullptr){
        printLine('-', 44);
        cout << "  CURRENT SOFTWARE DATA" << endl;
        printLine('-', 44);
        cout << "  " << padRight("Software ID", 14) << ": " << S->info.idSW << endl;
        cout << "  " << padRight("Name", 14) << ": " << S->info.name << endl;
        cout << "  " << padRight("Category", 14) << ": " << S->info.category << endl;
        printLine('-', 44);
    }
}

void printSingleRel(adrRel R){
    if (R != nullptr && R->pointerPC != nullptr && R->pointerSW != nullptr){
        printLine('-', 48);
        cout << "  CURRENT INSTALLATION DATA" << endl;
        printLine('-', 48);
        cout << "  " << padRight("Relation ID", 16) << ": " << R->info.idRel << endl;
        cout << "  " << padRight("PC", 16) << ": " << R->pointerPC->info.idPC << " (" << R->pointerPC->info.room << ")" << endl;
        cout << "  " << padRight("Software", 16) << ": " << R->pointerSW->info.name << " (" << R->pointerSW->info.idSW << ")" << endl;
        cout << "  " << padRight("Version", 16) << ": " << R->info.version << endl;
        cout << "  " << padRight("License Status", 16) << ": " << R->info.licenseStatus << endl;
        printLine('-', 48);
    }
}

// Updates

void updatePC(ListPC &LPC, string idPC, string newRoom, string newBrand, string newCPU){
    adrPC P = findPC(LPC, idPC);
    if (P != nullptr){
        if (newRoom != ""){
            P->info.room = newRoom;
        }
        if (newBrand != ""){
            P->info.brand = newBrand;
        }
        if (newCPU != ""){
            P->info.cpu = newCPU;
        }
    }
}

void updateSW(ListSW &LSW, string idOrName, string newName, string newCategory){
    adrSW S = findSW(LSW, idOrName);
    if (S != nullptr){
        if (newName != ""){
            S->info.name = newName;
        }
        if (newCategory != ""){
            S->info.category = newCategory;
        }
    }
}

void updateRel(ListRel &LR, string idPC, string idOrNameSW, string newVersion, string newLicense){
    adrRel R = findRel(LR, idPC, idOrNameSW);
    if (R != nullptr){
        if (newVersion != ""){
            R->info.version = newVersion;
        }
        if (newLicense != ""){
            R->info.licenseStatus = newLicense;
        }
    }
}

void updateAllRelBySW(ListRel &LR, string idOrNameSW, string newVersion, string newLicense){
    adrRel R = LR.first;
    while (R != nullptr){
        if (R->pointerSW != nullptr &&
            (R->pointerSW->info.idSW == idOrNameSW || R->pointerSW->info.name == idOrNameSW)){
            if (newVersion != ""){
                R->info.version = newVersion;
            }
            if (newLicense != ""){
                R->info.licenseStatus = newLicense;
            }
        }
        R = R->next;
    }
}

// Deletion

void deleteRel(ListRel &LR, string idPC, string idOrNameSW){
    adrRel R = LR.first;
    adrRel prev = nullptr;
    bool found = false;

    while (R != nullptr && !found){
        if (R->pointerPC != nullptr && R->pointerSW != nullptr &&
            R->pointerPC->info.idPC == idPC &&
            (R->pointerSW->info.idSW == idOrNameSW || R->pointerSW->info.name == idOrNameSW)){
            found = true;
        } else{
            prev = R;
            R = R->next;
        }
    }

    if (found){
        if (prev == nullptr){
            LR.first = R->next;
        } else{
            prev->next = R->next;
        }
        R->pointerPC = nullptr;
        R->pointerSW = nullptr;
        R->next = nullptr;
        delete R;
    }
}

void deleteAllRelByPC(ListRel &LR, string idPC){
    adrRel R = LR.first;
    adrRel prev = nullptr;

    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerPC->info.idPC == idPC){
            adrRel del = R;
            if (prev == nullptr){
                LR.first = R->next;
                R = LR.first;
            } else{
                prev->next = R->next;
                R = prev->next;
            }
            del->pointerPC = nullptr;
            del->pointerSW = nullptr;
            del->next = nullptr;
            delete del;
        } else{
            prev = R;
            R = R->next;
        }
    }
}

void deleteAllRelBySW(ListRel &LR, string idOrNameSW){
    adrRel R = LR.first;
    adrRel prev = nullptr;

    while (R != nullptr){
        if (R->pointerSW != nullptr &&
            (R->pointerSW->info.idSW == idOrNameSW || R->pointerSW->info.name == idOrNameSW)){
            adrRel del = R;
            if (prev == nullptr){
                LR.first = R->next;
                R = LR.first;
            } else{
                prev->next = R->next;
                R = prev->next;
            }
            del->pointerPC = nullptr;
            del->pointerSW = nullptr;
            del->next = nullptr;
            delete del;
        } else{
            prev = R;
            R = R->next;
        }
    }
}

void deletePC(ListPC &LPC, ListRel &LR, string idPC){
    deleteAllRelByPC(LR, idPC);

    adrPC P = LPC.first;
    adrPC prev = nullptr;
    bool found = false;

    while (P != nullptr && !found){
        if (P->info.idPC == idPC){
            found = true;
        } else{
            prev = P;
            P = P->next;
        }
    }

    if (found){
        if (prev == nullptr){
            LPC.first = P->next;
        } else{
            prev->next = P->next;
        }
        P->next = nullptr;
        delete P;
    }
}

void deleteSW(ListSW &LSW, ListRel &LR, string idOrNameSW){
    deleteAllRelBySW(LR, idOrNameSW);

    adrSW S = LSW.first;
    adrSW prev = nullptr;
    bool found = false;

    while (S != nullptr && !found){
        if (S->info.idSW == idOrNameSW || S->info.name == idOrNameSW){
            found = true;
        } else{
            prev = S;
            S = S->next;
        }
    }

    if (found){
        if (S == LSW.first && S == LSW.last){
            LSW.first = nullptr;
            LSW.last = nullptr;
        } else if (S == LSW.first){
            LSW.first = S->next;
        } else{
            prev->next = S->next;
            if (S == LSW.last){
                LSW.last = prev;
            }
        }
        S->next = nullptr;
        delete S;
    }
}

// Display & Filtered Reports

void printAllPC(ListPC LPC){
    adrPC P = LPC.first;
    if (P == nullptr){
        cout << "No PC data available." << endl;
        return;
    }

    printLine('=', 58);
    cout << "  ALL REGISTERED PCs" << endl;
    printLine('=', 58);
    cout << "  " << padRight("ID PC", 10)
         << padRight("Room", 14)
         << padRight("Brand", 14)
         << padRight("CPU", 18) << endl;
    cout << "  ";
    printLine('-', 54);

    while (P != nullptr){
        cout << "  " << padRight(P->info.idPC, 10)
             << padRight(P->info.room, 14)
             << padRight(P->info.brand, 14)
             << padRight(P->info.cpu, 18) << endl;
        P = P->next;
    }
    printLine('=', 58);
}

void printAllSW(ListSW LSW){
    adrSW S = LSW.first;
    if (S == nullptr){
        cout << "No software data available." << endl;
        return;
    }

    printLine('=', 52);
    cout << "  ALL REGISTERED SOFTWARE" << endl;
    printLine('=', 52);
    cout << "  " << padRight("ID SW", 10)
         << padRight("Software Name", 24)
         << padRight("Category", 16) << endl;
    cout << "  ";
    printLine('-', 48);

    while (S != nullptr){
        cout << "  " << padRight(S->info.idSW, 10)
             << padRight(S->info.name, 24)
             << padRight(S->info.category, 16) << endl;
        S = S->next;
    }
    printLine('=', 52);
}

void printAllRel(ListRel LR){
    adrRel R = LR.first;
    if (R == nullptr){
        cout << "No installation data available." << endl;
        return;
    }

    printLine('=', 76);
    cout << "  ALL SOFTWARE INSTALLATIONS" << endl;
    printLine('=', 76);
    cout << "  " << padRight("Rel ID", 10)
         << padRight("ID PC", 10)
         << padRight("Room", 12)
         << padRight("Software", 18)
         << padRight("Version", 11)
         << padRight("License", 13) << endl;
    cout << "  ";
    printLine('-', 72);

    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerSW != nullptr){
            cout << "  " << padRight(R->info.idRel, 10)
                 << padRight(R->pointerPC->info.idPC, 10)
                 << padRight(R->pointerPC->info.room, 12)
                 << padRight(R->pointerSW->info.name, 18)
                 << padRight(R->info.version, 11)
                 << padRight(R->info.licenseStatus, 13) << endl;
        }
        R = R->next;
    }
    printLine('=', 76);
}

void printPCByHardware(ListPC LPC, string filterType, string value){
    adrPC P = LPC.first;
    bool found = false;

    while (P != nullptr){
        bool match = false;
        if (filterType == "room" && P->info.room == value){
            match = true;
        } else if (filterType == "brand" && P->info.brand == value){
            match = true;
        } else if (filterType == "cpu" && P->info.cpu == value){
            match = true;
        }

        if (match){
            if (!found){
                printLine('=', 58);
                cout << "  PCs MATCHING HARDWARE (" << filterType << ": " << value << ")" << endl;
                printLine('=', 58);
                cout << "  " << padRight("ID PC", 10)
                     << padRight("Room", 14)
                     << padRight("Brand", 14)
                     << padRight("CPU", 18) << endl;
                cout << "  ";
                printLine('-', 54);
                found = true;
            }
            cout << "  " << padRight(P->info.idPC, 10)
                 << padRight(P->info.room, 14)
                 << padRight(P->info.brand, 14)
                 << padRight(P->info.cpu, 18) << endl;
        }
        P = P->next;
    }

    if (found){
        printLine('=', 58);
    } else{
        cout << "No matching PC found." << endl;
    }
}

void printPCBySoftware(ListRel LR, string filterType, string value){
    adrRel R = LR.first;
    bool found = false;

    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerSW != nullptr){
            bool match = false;
            if (filterType == "name" && R->pointerSW->info.name == value){
                match = true;
            } else if (filterType == "version" && R->info.version == value){
                match = true;
            } else if (filterType == "license" && R->info.licenseStatus == value){
                match = true;
            }

            if (match){
                if (!found){
                    printLine('=', 86);
                    cout << "  PCs MATCHING SOFTWARE (" << filterType << ": " << value << ")" << endl;
                    printLine('=', 86);
                    cout << "  " << padRight("ID PC", 10)
                         << padRight("Room", 11)
                         << padRight("Brand", 11)
                         << padRight("CPU", 16)
                         << padRight("Software", 16)
                         << padRight("Version", 10)
                         << padRight("License", 10) << endl;
                    cout << "  ";
                    printLine('-', 82);
                    found = true;
                }
                cout << "  " << padRight(R->pointerPC->info.idPC, 10)
                     << padRight(R->pointerPC->info.room, 11)
                     << padRight(R->pointerPC->info.brand, 11)
                     << padRight(R->pointerPC->info.cpu, 16)
                     << padRight(R->pointerSW->info.name, 16)
                     << padRight(R->info.version, 10)
                     << padRight(R->info.licenseStatus, 10) << endl;
            }
        }
        R = R->next;
    }

    if (found){
        printLine('=', 86);
    } else{
        cout << "No matching PC found." << endl;
    }
}

void printSWByCategory(ListSW LSW, string category){
    adrSW S = LSW.first;
    bool found = false;

    while (S != nullptr){
        if (S->info.category == category){
            if (!found){
                printLine('=', 52);
                cout << "  SOFTWARE IN CATEGORY: " << category << endl;
                printLine('=', 52);
                cout << "  " << padRight("ID SW", 10)
                     << padRight("Software Name", 24)
                     << padRight("Category", 16) << endl;
                cout << "  ";
                printLine('-', 48);
                found = true;
            }
            cout << "  " << padRight(S->info.idSW, 10)
                 << padRight(S->info.name, 24)
                 << padRight(S->info.category, 16) << endl;
        }
        S = S->next;
    }

    if (found){
        printLine('=', 52);
    } else{
        cout << "No software found in category: " << category << endl;
    }
}

void printRelByPC(ListRel LR, string idPC){
    adrRel R = LR.first;
    bool found = false;

    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerSW != nullptr && R->pointerPC->info.idPC == idPC){
            if (!found){
                printLine('=', 66);
                cout << "  INSTALLED SOFTWARE ON PC: " << idPC << endl;
                printLine('=', 66);
                cout << "  " << padRight("Rel ID", 10)
                     << padRight("Software", 18)
                     << padRight("Category", 14)
                     << padRight("Version", 11)
                     << padRight("License", 11) << endl;
                cout << "  ";
                printLine('-', 62);
                found = true;
            }
            cout << "  " << padRight(R->info.idRel, 10)
                 << padRight(R->pointerSW->info.name, 18)
                 << padRight(R->pointerSW->info.category, 14)
                 << padRight(R->info.version, 11)
                 << padRight(R->info.licenseStatus, 11) << endl;
        }
        R = R->next;
    }

    if (found){
        printLine('=', 66);
    } else{
        cout << "No software installed on PC: " << idPC << endl;
    }
}

void printRelBySW(ListRel LR, string idOrNameSW){
    adrRel R = LR.first;
    bool found = false;

    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerSW != nullptr &&
            (R->pointerSW->info.idSW == idOrNameSW || R->pointerSW->info.name == idOrNameSW)){
            if (!found){
                printLine('=', 72);
                cout << "  PCs WITH SOFTWARE: " << idOrNameSW << endl;
                printLine('=', 72);
                cout << "  " << padRight("ID PC", 10)
                     << padRight("Room", 12)
                     << padRight("Brand", 12)
                     << padRight("CPU", 16)
                     << padRight("Version", 10)
                     << padRight("License", 10) << endl;
                cout << "  ";
                printLine('-', 68);
                found = true;
            }
            cout << "  " << padRight(R->pointerPC->info.idPC, 10)
                 << padRight(R->pointerPC->info.room, 12)
                 << padRight(R->pointerPC->info.brand, 12)
                 << padRight(R->pointerPC->info.cpu, 16)
                 << padRight(R->info.version, 10)
                 << padRight(R->info.licenseStatus, 10) << endl;
        }
        R = R->next;
    }

    if (found){
        printLine('=', 72);
    } else{
        cout << "No PC found with software: " << idOrNameSW << endl;
    }
}

// Counting & Summary

int countSWOnPC(ListRel LR, string idPC){
    int count = 0;
    adrRel R = LR.first;

    while (R != nullptr){
        if (R->pointerPC != nullptr && R->pointerPC->info.idPC == idPC){
            count++;
        }
        R = R->next;
    }
    return count;
}

int countPCWithSW(ListRel LR, string idOrNameSW){
    int count = 0;
    adrRel R = LR.first;

    while (R != nullptr){
        if (R->pointerSW != nullptr &&
            (R->pointerSW->info.idSW == idOrNameSW || R->pointerSW->info.name == idOrNameSW)){
            count++;
        }
        R = R->next;
    }
    return count;
}

void printLabStats(ListPC LPC, ListSW LSW, ListRel LR){
    int totalPC = 0;
    int totalSW = 0;
    int totalRel = 0;

    adrPC P = LPC.first;
    adrPC maxPC = nullptr;
    int maxSWCount = -1;

    while (P != nullptr){
        totalPC++;
        int swCount = countSWOnPC(LR, P->info.idPC);
        if (swCount > maxSWCount){
            maxSWCount = swCount;
            maxPC = P;
        }
        P = P->next;
    }

    adrSW S = LSW.first;
    adrSW maxSW = nullptr;
    int maxPCCount = -1;

    while (S != nullptr){
        totalSW++;
        int pcCount = countPCWithSW(LR, S->info.idSW);
        if (pcCount > maxPCCount){
            maxPCCount = pcCount;
            maxSW = S;
        }
        S = S->next;
    }

    adrRel R = LR.first;
    while (R != nullptr){
        totalRel++;
        R = R->next;
    }

    printLine('=', 52);
    cout << "  LAB INVENTORY SUMMARY" << endl;
    printLine('=', 52);
    cout << "  " << padRight("Total PCs:", 25) << ": " << totalPC << endl;
    cout << "  " << padRight("Total Software:", 25) << ": " << totalSW << endl;
    cout << "  " << padRight("Total Installations", 25) << ": " << totalRel << endl;

    if (maxPC != nullptr){
        cout << "  " << padRight("PC With Most Software", 25)
             << ": " << maxPC->info.idPC << " (" << maxSWCount << ")" << endl;
    }
    if (maxSW != nullptr){
        cout << "  " << padRight("Most Installed Software", 25)
             << ": " << maxSW->info.name << " (" << maxPCCount << ")" << endl;
    }
    printLine('=', 52);
}
