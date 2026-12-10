#ifndef SBL_H_INCLUDED
#define SBL_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct elmPC *adrPC;
typedef struct elmRel *adrRel;
typedef struct elmSW *adrSW;

struct ListPC{
    adrPC first;
};

struct ListRel{
    adrRel first;
};

struct ListSW{
    adrSW first;
    adrSW last;
};

struct infoPC{
    string idPC;
    string room;
    string brand;
    string cpu;
};

struct infoRel{
    string idRel;
    string version;
    string licenseStatus;
};

struct infoSW{
    string idSW;
    string name;
    string category;
};

struct elmPC{
    infoPC info;
    adrPC next;
};

struct elmRel{
    infoRel info;
    adrPC pointerPC;
    adrSW pointerSW;
    adrRel next;
};

struct elmSW{
    infoSW info;
    adrSW next;
};

// Initialization & Allocation
void createLists(ListPC &LPC, ListSW &LSW, ListRel &LR);
adrPC allocPC(infoPC data);
adrSW allocSW(infoSW data);
adrRel allocRel(infoRel data, adrPC P, adrSW S);

// Insertion
void insertFirstPC(ListPC &LPC, adrPC P);
void insertFirstRel(ListRel &LR, adrRel R);
void insertLastSW(ListSW &LSW, adrSW S);

// Unique Lookups
adrPC findPC(ListPC LPC, string id);
adrSW findSW(ListSW LSW, string idOrName);
adrRel findRel(ListRel LR, string idPC, string idOrNameSW);

// Single Record Previews
void printSinglePC(adrPC P);
void printSingleSW(adrSW S);
void printSingleRel(adrRel R);

// Updates
void updatePC(ListPC &LPC, string idPC, string newRoom, string newBrand, string newCPU);
void updateSW(ListSW &LSW, string idOrName, string newName, string newCategory);
void updateRel(ListRel &LR, string idPC, string idOrNameSW, string newVersion, string newLicense);
void updateAllRelBySW(ListRel &LR, string idOrNameSW, string newVersion, string newLicense);

// Deletion
void deleteRel(ListRel &LR, string idPC, string idOrNameSW);
void deleteAllRelByPC(ListRel &LR, string idPC);
void deleteAllRelBySW(ListRel &LR, string idOrNameSW);
void deletePC(ListPC &LPC, ListRel &LR, string idPC);
void deleteSW(ListSW &LSW, ListRel &LR, string idOrNameSW);

// Display & Filtered Reports
void printAllPC(ListPC LPC);
void printAllSW(ListSW LSW);
void printAllRel(ListRel LR);
void printPCByHardware(ListPC LPC, string filterType, string value);
void printPCBySoftware(ListRel LR, string filterType, string value);
void printSWByCategory(ListSW LSW, string category);
void printRelByPC(ListRel LR, string idPC);
void printRelBySW(ListRel LR, string idOrNameSW);

// Counting & Summary
int countSWOnPC(ListRel LR, string idPC);
int countPCWithSW(ListRel LR, string idOrNameSW);
void printLabStats(ListPC LPC, ListSW LSW, ListRel LR);

#endif // SBL_H_INCLUDED
