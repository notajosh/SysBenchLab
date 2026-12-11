#include <iostream>
#include "SBL.h"

using namespace std;

// Link PC and software with auto-numbered relation ID
void addSampleRel(ListPC &LPC, ListSW &LSW, ListRel &LR, int &relNum, string idPC, string idSW, string ver, string lic){
    adrPC P = findPC(LPC, idPC);
    adrSW S = findSW(LSW, idSW);
    if (P != nullptr && S != nullptr && findRel(LR, idPC, idSW) == nullptr){
        string idRel = "REL-";
        if (relNum < 10){
            idRel = idRel + "00" + to_string(relNum);
        } else if (relNum < 100){
            idRel = idRel + "0" + to_string(relNum);
        } else{
            idRel = idRel + to_string(relNum);
        }
        insertFirstRel(LR, allocRel({idRel, ver, lic}, P, S));
        relNum++;
    }
}

// Seed 5 labs (50 PCs), 20 softwares, and sample installations
void loadSampleData(ListPC &LPC, ListSW &LSW, ListRel &LR){
    // 5 labs, 10 PCs each
    infoPC pcData[50] = {
        // Lab_A
        {"PC-01", "Lab_A", "Lenovo", "Intel_i7"},
        {"PC-02", "Lab_A", "Lenovo", "Intel_i7"},
        {"PC-03", "Lab_A", "Lenovo", "Intel_i7"},
        {"PC-04", "Lab_A", "Lenovo", "Intel_i5"},
        {"PC-05", "Lab_A", "Lenovo", "Intel_i5"},
        {"PC-06", "Lab_A", "Dell", "Intel_i7"},
        {"PC-07", "Lab_A", "Dell", "Intel_i7"},
        {"PC-08", "Lab_A", "Dell", "Intel_i5"},
        {"PC-09", "Lab_A", "Dell", "Intel_i5"},
        {"PC-10", "Lab_A", "Dell", "Intel_i5"},

        // Lab_B
        {"PC-11", "Lab_B", "Dell", "AMD_Ryzen_7"},
        {"PC-12", "Lab_B", "Dell", "AMD_Ryzen_7"},
        {"PC-13", "Lab_B", "Dell", "AMD_Ryzen_7"},
        {"PC-14", "Lab_B", "Dell", "Intel_i7"},
        {"PC-15", "Lab_B", "Dell", "Intel_i7"},
        {"PC-16", "Lab_B", "HP", "AMD_Ryzen_7"},
        {"PC-17", "Lab_B", "HP", "AMD_Ryzen_7"},
        {"PC-18", "Lab_B", "HP", "Intel_i7"},
        {"PC-19", "Lab_B", "HP", "Intel_i7"},
        {"PC-20", "Lab_B", "HP", "Intel_i7"},

        // Lab_C
        {"PC-21", "Lab_C", "Asus", "Intel_i9"},
        {"PC-22", "Lab_C", "Asus", "Intel_i9"},
        {"PC-23", "Lab_C", "Asus", "Intel_i9"},
        {"PC-24", "Lab_C", "Asus", "AMD_Ryzen_7"},
        {"PC-25", "Lab_C", "Asus", "AMD_Ryzen_7"},
        {"PC-26", "Lab_C", "Lenovo", "Intel_i9"},
        {"PC-27", "Lab_C", "Lenovo", "Intel_i9"},
        {"PC-28", "Lab_C", "Lenovo", "AMD_Ryzen_7"},
        {"PC-29", "Lab_C", "Lenovo", "AMD_Ryzen_7"},
        {"PC-30", "Lab_C", "Lenovo", "AMD_Ryzen_7"},

        // Lab_D
        {"PC-31", "Lab_D", "HP", "Intel_i5"},
        {"PC-32", "Lab_D", "HP", "Intel_i5"},
        {"PC-33", "Lab_D", "HP", "Intel_i5"},
        {"PC-34", "Lab_D", "HP", "AMD_Ryzen_5"},
        {"PC-35", "Lab_D", "HP", "AMD_Ryzen_5"},
        {"PC-36", "Lab_D", "Acer", "Intel_i5"},
        {"PC-37", "Lab_D", "Acer", "Intel_i5"},
        {"PC-38", "Lab_D", "Acer", "AMD_Ryzen_5"},
        {"PC-39", "Lab_D", "Acer", "AMD_Ryzen_5"},
        {"PC-40", "Lab_D", "Acer", "AMD_Ryzen_5"},

        // Lab_E
        {"PC-41", "Lab_E", "Acer", "Intel_i7"},
        {"PC-42", "Lab_E", "Acer", "Intel_i7"},
        {"PC-43", "Lab_E", "Acer", "Intel_i7"},
        {"PC-44", "Lab_E", "Acer", "AMD_Ryzen_5"},
        {"PC-45", "Lab_E", "Acer", "AMD_Ryzen_5"},
        {"PC-46", "Lab_E", "Dell", "Intel_i7"},
        {"PC-47", "Lab_E", "Dell", "Intel_i7"},
        {"PC-48", "Lab_E", "Dell", "AMD_Ryzen_5"},
        {"PC-49", "Lab_E", "Dell", "AMD_Ryzen_5"},
        {"PC-50", "Lab_E", "Dell", "AMD_Ryzen_5"}
    };

    // Reverse insert so PC-01 is first
    for (int i = 49; i >= 0; i--){
        insertFirstPC(LPC, allocPC(pcData[i]));
    }

    // 20 unique softwares
    infoSW swData[20] = {
        {"SW-01", "CodeBlocks", "IDE"},
        {"SW-02", "VS_Code", "IDE"},
        {"SW-03", "IntelliJ_IDEA", "IDE"},
        {"SW-04", "Go_Compiler", "Compiler"},
        {"SW-05", "Python_3", "Runtime"},
        {"SW-06", "MariaDB", "Database"},
        {"SW-07", "PostgreSQL", "Database"},
        {"SW-08", "DBeaver", "Database"},
        {"SW-09", "Wireshark", "Network"},
        {"SW-10", "Cisco_Packet_Tracer", "Network"},
        {"SW-11", "Nmap", "Security"},
        {"SW-12", "VirtualBox", "Virtualization"},
        {"SW-13", "Docker_Desktop", "Virtualization"},
        {"SW-14", "Git", "DevOps"},
        {"SW-15", "Blender", "3D_Design"},
        {"SW-16", "GIMP", "Graphics"},
        {"SW-17", "Figma_Desktop", "UI_Design"},
        {"SW-18", "LibreOffice", "Office"},
        {"SW-19", "MATLAB", "Computation"},
        {"SW-20", "Xinu_VM", "OS_Lab"}
    };

    for (int i = 0; i < 20; i++){
        insertLastSW(LSW, allocSW(swData[i]));
    }

    int relNum = 1;

    // Base tools on all 50 PCs
    for (int i = 0; i < 50; i++){
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-02", "1.95.0", "Freeware");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-14", "2.47.0", "Open_Source");
    }

    // Lab_A software
    for (int i = 0; i < 10; i++){
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-01", "20.03", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-04", "1.23.2", "Open_Source");
    }

    // Lab_B software
    for (int i = 10; i < 20; i++){
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-06", "11.4", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-08", "24.2", "Open_Source");
        if (i < 15){
            addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-07", "17.0", "Open_Source");
        }
    }

    // Lab_C software
    for (int i = 20; i < 30; i++){
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-15", "4.2.1", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-16", "2.10.38", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-17", "124.5", "Freeware");
    }

    // Lab_D software
    for (int i = 30; i < 40; i++){
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-09", "4.4.1", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-10", "8.2.2", "Licensed");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-11", "7.95", "Open_Source");
    }

    // Lab_E software
    for (int i = 40; i < 50; i++){
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-05", "3.12.7", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-12", "7.1.4", "Open_Source");
        addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-20", "3.1", "Open_Source");
        if (i < 45){
            addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-13", "4.35.0", "Freeware");
        } else{
            addSampleRel(LPC, LSW, LR, relNum, pcData[i].idPC, "SW-19", "R2024b", "Licensed");
        }
    }

    // Extra packages on PC-01 and PC-02
    addSampleRel(LPC, LSW, LR, relNum, "PC-01", "SW-03", "2024.2", "Licensed");
    addSampleRel(LPC, LSW, LR, relNum, "PC-01", "SW-18", "24.8", "Open_Source");
    addSampleRel(LPC, LSW, LR, relNum, "PC-02", "SW-18", "24.8", "Open_Source");
}

// Numbered license selector
string selectLicenseStatus(){
    int opt = 0;
    while (opt < 1 || opt > 3){
        cout << "Select License Status:" << endl;
        cout << "  [1] Open_Source" << endl;
        cout << "  [2] Freeware" << endl;
        cout << "  [3] Licensed" << endl;
        cout << "  Choice: ";
        cin >> opt;

        switch (opt){
            case 1:
                return "Open_Source";
            case 2:
                return "Freeware";
            case 3:
                return "Licensed";
            default:
                cout << "Invalid option." << endl;
                break;
        }
    }
    return "Open_Source";
}

// Numbered hardware filter selector
string selectHardwareFilter(){
    int opt = 0;
    while (opt < 1 || opt > 3){
        cout << "Filter Hardware By:" << endl;
        cout << "  [1] Room" << endl;
        cout << "  [2] Brand" << endl;
        cout << "  [3] CPU" << endl;
        cout << "  Choice: ";
        cin >> opt;

        switch (opt){
            case 1:
                return "room";
            case 2:
                return "brand";
            case 3:
                return "cpu";
            default:
                cout << "Invalid option." << endl;
                break;
        }
    }
    return "room";
}

// Numbered software filter selector
string selectSoftwareFilter(){
    int opt = 0;
    while (opt < 1 || opt > 3){
        cout << "Filter Software By:" << endl;
        cout << "  [1] Software Name" << endl;
        cout << "  [2] Version" << endl;
        cout << "  [3] License Status" << endl;
        cout << "  Choice: ";
        cin >> opt;

        switch (opt){
            case 1:
                return "name";
            case 2:
                return "version";
            case 3:
                return "license";
            default:
                cout << "Invalid option." << endl;
                break;
        }
    }
    return "name";
}

// Menu displays
void printMainMenu(){
    cout << endl;
    cout << "=======================================================" << endl;
    cout << "  COMPUTER LAB INVENTORY SYSTEM" << endl;
    cout << "=======================================================" << endl;
    cout << "  [1] Add Data (PC / Software / Install)" << endl;
    cout << "  [2] View & Search Reports" << endl;
    cout << "  [3] Update Data" << endl;
    cout << "  [4] Delete / Uninstall Data" << endl;
    cout << "  [5] Show Lab Statistics" << endl;
    cout << "  [0] Exit" << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  Note: Use underscores instead of spaces (e.g. Lab_A)" << endl;
    cout << "=======================================================" << endl;
    cout << "  Select category: ";
}

void printAddMenu(){
    cout << endl;
    cout << "=======================================================" << endl;
    cout << "  [1] ADD DATA" << endl;
    cout << "=======================================================" << endl;
    cout << "  [1] Add PC" << endl;
    cout << "  [2] Add Software" << endl;
    cout << "  [3] Install Software on PC" << endl;
    cout << "  [0] Back to Main Menu" << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  Select option: ";
}

void printViewMenu(){
    cout << endl;
    cout << "=======================================================" << endl;
    cout << "  [2] VIEW & SEARCH REPORTS" << endl;
    cout << "=======================================================" << endl;
    cout << "  [1] Show All PCs" << endl;
    cout << "  [2] Show All Software" << endl;
    cout << "  [3] Show All Installations" << endl;
    cout << "  [4] Filter PCs by Hardware" << endl;
    cout << "  [5] Filter PCs by Software" << endl;
    cout << "  [6] Filter Software by Category" << endl;
    cout << "  [7] Show Software Installed on a PC (+ Count)" << endl;
    cout << "  [8] Show PCs Having a Software (+ Count)" << endl;
    cout << "  [0] Back to Main Menu" << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  Select option: ";
}

void printUpdateMenu(){
    cout << endl;
    cout << "=======================================================" << endl;
    cout << "  [3] UPDATE DATA" << endl;
    cout << "=======================================================" << endl;
    cout << "  [1] Update PC Info (Single / Bulk)" << endl;
    cout << "  [2] Update Software Info" << endl;
    cout << "  [3] Update Installation on a PC (Single / Bulk)" << endl;
    cout << "  [4] Update Software Version/License Across All PCs" << endl;
    cout << "  [0] Back to Main Menu" << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  Select option: ";
}

void printDeleteMenu(){
    cout << endl;
    cout << "=======================================================" << endl;
    cout << "  [4] DELETE / UNINSTALL DATA" << endl;
    cout << "=======================================================" << endl;
    cout << "  [1] Uninstall Software from PC (Single / Bulk)" << endl;
    cout << "  [2] Delete PC (Single / Bulk)" << endl;
    cout << "  [3] Delete Software" << endl;
    cout << "  [0] Back to Main Menu" << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  Select option: ";
}

int main(){
    ListPC LPC;
    ListSW LSW;
    ListRel LR;
    createLists(LPC, LSW, LR);

    // Optional sample data seeding
    char seedChoice;
    cout << "Load sample lab data? (y/n): ";
    cin >> seedChoice;
    if (seedChoice == 'y' || seedChoice == 'Y'){
        loadSampleData(LPC, LSW, LR);
        cout << "Sample data loaded (5 labs, 50 PCs, 20 softwares)." << endl;
    }

    int choice = -1;
    while (choice != 0){
        printMainMenu();
        cin >> choice;

        switch (choice){
            // Category 1: Add Data
            case 1: {
                int sub = -1;
                while (sub != 0){
                    printAddMenu();
                    cin >> sub;
                    cout << endl;

                    switch (sub){
                        // Add PC
                        case 1: {
                            infoPC data;
                            cout << "PC ID: ";
                            cin >> data.idPC;
                            if (findPC(LPC, data.idPC) != nullptr){
                                cout << "PC ID already exists." << endl;
                            } else{
                                cout << "Room: ";
                                cin >> data.room;
                                cout << "Brand: ";
                                cin >> data.brand;
                                cout << "CPU: ";
                                cin >> data.cpu;
                                insertFirstPC(LPC, allocPC(data));
                                cout << "PC added." << endl;
                            }
                            break;
                        }
                        // Add software
                        case 2: {
                            infoSW data;
                            cout << "Software ID: ";
                            cin >> data.idSW;
                            cout << "Software Name: ";
                            cin >> data.name;
                            if (findSW(LSW, data.idSW) != nullptr || findSW(LSW, data.name) != nullptr){
                                cout << "Software ID or Name already exists." << endl;
                            } else{
                                cout << "Category: ";
                                cin >> data.category;
                                insertLastSW(LSW, allocSW(data));
                                cout << "Software added." << endl;
                            }
                            break;
                        }
                        // Install software on PC
                        case 3: {
                            string idPC, idOrNameSW;
                            infoRel data;
                            cout << "PC ID: ";
                            cin >> idPC;
                            cout << "Software ID or Name: ";
                            cin >> idOrNameSW;

                            adrPC P = findPC(LPC, idPC);
                            adrSW S = findSW(LSW, idOrNameSW);

                            if (P == nullptr){
                                cout << "PC not found." << endl;
                            } else if (S == nullptr){
                                cout << "Software not found." << endl;
                            } else if (findRel(LR, idPC, idOrNameSW) != nullptr){
                                cout << "Software is already installed on this PC." << endl;
                            } else{
                                cout << "Relation ID: ";
                                cin >> data.idRel;
                                cout << "Version: ";
                                cin >> data.version;
                                data.licenseStatus = selectLicenseStatus();
                                insertFirstRel(LR, allocRel(data, P, S));
                                cout << "Installation recorded." << endl;
                            }
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid option." << endl;
                            break;
                    }
                }
                break;
            }

            // Category 2: View & Search Reports
            case 2: {
                int sub = -1;
                while (sub != 0){
                    printViewMenu();
                    cin >> sub;
                    cout << endl;

                    switch (sub){
                        // Show all PCs
                        case 1: {
                            printAllPC(LPC);
                            break;
                        }
                        // Show all software
                        case 2: {
                            printAllSW(LSW);
                            break;
                        }
                        // Show all installations
                        case 3: {
                            printAllRel(LR);
                            break;
                        }
                        // Filter PCs by hardware
                        case 4: {
                            string filterType = selectHardwareFilter();
                            string value;
                            cout << "Enter " << filterType << " value: ";
                            cin >> value;
                            printPCByHardware(LPC, filterType, value);
                            break;
                        }
                        // Filter PCs by software
                        case 5: {
                            string filterType = selectSoftwareFilter();
                            string value;
                            if (filterType == "license"){
                                value = selectLicenseStatus();
                            } else{
                                cout << "Enter " << filterType << " value: ";
                                cin >> value;
                            }
                            printPCBySoftware(LR, filterType, value);
                            break;
                        }
                        // Filter software by category
                        case 6: {
                            string category;
                            cout << "Category: ";
                            cin >> category;
                            printSWByCategory(LSW, category);
                            break;
                        }
                        // Show software installed on a PC + count
                        case 7: {
                            string idPC;
                            cout << "PC ID: ";
                            cin >> idPC;
                            printRelByPC(LR, idPC);
                            cout << "Total software on " << idPC << ": " << countSWOnPC(LR, idPC) << endl;
                            break;
                        }
                        // Show PCs having a software + count
                        case 8: {
                            string idOrNameSW;
                            cout << "Software ID or Name: ";
                            cin >> idOrNameSW;
                            printRelBySW(LR, idOrNameSW);
                            cout << "Total PCs with " << idOrNameSW << ": " << countPCWithSW(LR, idOrNameSW) << endl;
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid option." << endl;
                            break;
                    }
                }
                break;
            }

            // Category 3: Update Data
            case 3: {
                int sub = -1;
                while (sub != 0){
                    printUpdateMenu();
                    cin >> sub;
                    cout << endl;

                    switch (sub){
                        // Update PC info (single / bulk)
                        case 1: {
                            char again = 'y';
                            while (again == 'y' || again == 'Y'){
                                string idPC;
                                cout << "PC ID to update: ";
                                cin >> idPC;
                                adrPC P = findPC(LPC, idPC);

                                if (P == nullptr){
                                    cout << "PC not found." << endl;
                                } else{
                                    printSinglePC(P);
                                    int fieldOpt = -1;
                                    while (fieldOpt != 0){
                                        cout << "What do you want to update?" << endl;
                                        cout << "  [1] Room" << endl;
                                        cout << "  [2] Brand" << endl;
                                        cout << "  [3] CPU" << endl;
                                        cout << "  [4] All Fields" << endl;
                                        cout << "  [0] Done with this PC" << endl;
                                        cout << "  Choice: ";
                                        cin >> fieldOpt;

                                        switch (fieldOpt){
                                            case 1: {
                                                string room;
                                                cout << "New Room: ";
                                                cin >> room;
                                                updatePC(LPC, idPC, room, "", "");
                                                cout << "Room updated." << endl;
                                                printSinglePC(P);
                                                break;
                                            }
                                            case 2: {
                                                string brand;
                                                cout << "New Brand: ";
                                                cin >> brand;
                                                updatePC(LPC, idPC, "", brand, "");
                                                cout << "Brand updated." << endl;
                                                printSinglePC(P);
                                                break;
                                            }
                                            case 3: {
                                                string cpu;
                                                cout << "New CPU: ";
                                                cin >> cpu;
                                                updatePC(LPC, idPC, "", "", cpu);
                                                cout << "CPU updated." << endl;
                                                printSinglePC(P);
                                                break;
                                            }
                                            case 4: {
                                                string room, brand, cpu;
                                                cout << "New Room: ";
                                                cin >> room;
                                                cout << "New Brand: ";
                                                cin >> brand;
                                                cout << "New CPU: ";
                                                cin >> cpu;
                                                updatePC(LPC, idPC, room, brand, cpu);
                                                cout << "All PC fields updated." << endl;
                                                printSinglePC(P);
                                                break;
                                            }
                                            case 0:
                                                break;
                                            default:
                                                cout << "Invalid option." << endl;
                                                break;
                                        }
                                    }
                                }
                                cout << "Update another PC? (y/n): ";
                                cin >> again;
                            }
                            break;
                        }
                        // Update software info
                        case 2: {
                            string idOrName;
                            cout << "Software ID or Name to update: ";
                            cin >> idOrName;
                            adrSW S = findSW(LSW, idOrName);

                            if (S == nullptr){
                                cout << "Software not found." << endl;
                            } else{
                                printSingleSW(S);
                                int fieldOpt = -1;
                                while (fieldOpt != 0){
                                    cout << "What do you want to update?" << endl;
                                    cout << "  [1] Software Name" << endl;
                                    cout << "  [2] Category" << endl;
                                    cout << "  [3] All Fields" << endl;
                                    cout << "  [0] Done with this Software" << endl;
                                    cout << "  Choice: ";
                                    cin >> fieldOpt;

                                    switch (fieldOpt){
                                        case 1: {
                                            string name;
                                            cout << "New Name: ";
                                            cin >> name;
                                            updateSW(LSW, S->info.idSW, name, "");
                                            cout << "Name updated." << endl;
                                            printSingleSW(S);
                                            break;
                                        }
                                        case 2: {
                                            string category;
                                            cout << "New Category: ";
                                            cin >> category;
                                            updateSW(LSW, S->info.idSW, "", category);
                                            cout << "Category updated." << endl;
                                            printSingleSW(S);
                                            break;
                                        }
                                        case 3: {
                                            string name, category;
                                            cout << "New Name: ";
                                            cin >> name;
                                            cout << "New Category: ";
                                            cin >> category;
                                            updateSW(LSW, S->info.idSW, name, category);
                                            cout << "All software fields updated." << endl;
                                            printSingleSW(S);
                                            break;
                                        }
                                        case 0:
                                            break;
                                        default:
                                            cout << "Invalid option." << endl;
                                            break;
                                    }
                                }
                            }
                            break;
                        }
                        // Update installation on a PC (single / bulk)
                        case 3: {
                            char again = 'y';
                            while (again == 'y' || again == 'Y'){
                                string idPC, idOrNameSW;
                                cout << "PC ID: ";
                                cin >> idPC;
                                cout << "Software ID or Name: ";
                                cin >> idOrNameSW;
                                adrRel R = findRel(LR, idPC, idOrNameSW);

                                if (R == nullptr){
                                    cout << "Installation record not found." << endl;
                                } else{
                                    printSingleRel(R);
                                    int fieldOpt = -1;
                                    while (fieldOpt != 0){
                                        cout << "What do you want to update?" << endl;
                                        cout << "  [1] Version" << endl;
                                        cout << "  [2] License Status" << endl;
                                        cout << "  [3] Both" << endl;
                                        cout << "  [0] Done with this Installation" << endl;
                                        cout << "  Choice: ";
                                        cin >> fieldOpt;

                                        switch (fieldOpt){
                                            case 1: {
                                                string ver;
                                                cout << "New Version: ";
                                                cin >> ver;
                                                updateRel(LR, idPC, idOrNameSW, ver, "");
                                                cout << "Version updated." << endl;
                                                printSingleRel(R);
                                                break;
                                            }
                                            case 2: {
                                                string lic = selectLicenseStatus();
                                                updateRel(LR, idPC, idOrNameSW, "", lic);
                                                cout << "License status updated." << endl;
                                                printSingleRel(R);
                                                break;
                                            }
                                            case 3: {
                                                string ver;
                                                cout << "New Version: ";
                                                cin >> ver;
                                                string lic = selectLicenseStatus();
                                                updateRel(LR, idPC, idOrNameSW, ver, lic);
                                                cout << "Version and license status updated." << endl;
                                                printSingleRel(R);
                                                break;
                                            }
                                            case 0:
                                                break;
                                            default:
                                                cout << "Invalid option." << endl;
                                                break;
                                        }
                                    }
                                }
                                cout << "Update another installation? (y/n): ";
                                cin >> again;
                            }
                            break;
                        }
                        // Mass-update software version/license across all PCs
                        case 4: {
                            string idOrNameSW;
                            cout << "Software ID or Name: ";
                            cin >> idOrNameSW;
                            adrSW S = findSW(LSW, idOrNameSW);

                            if (S == nullptr){
                                cout << "Software not found." << endl;
                            } else{
                                printSingleSW(S);
                                cout << "Currently installed on " << countPCWithSW(LR, S->info.idSW) << " PC(s)." << endl;

                                int fieldOpt = -1;
                                while (fieldOpt != 0){
                                    cout << "What do you want to update across all PCs?" << endl;
                                    cout << "  [1] Version Only" << endl;
                                    cout << "  [2] License Status Only" << endl;
                                    cout << "  [3] Both Version & License" << endl;
                                    cout << "  [0] Cancel / Done" << endl;
                                    cout << "  Choice: ";
                                    cin >> fieldOpt;

                                    switch (fieldOpt){
                                        case 1: {
                                            string ver;
                                            cout << "New Version for all PCs: ";
                                            cin >> ver;
                                            updateAllRelBySW(LR, S->info.idSW, ver, "");
                                            cout << "All matching versions updated." << endl;
                                            fieldOpt = 0;
                                            break;
                                        }
                                        case 2: {
                                            string lic = selectLicenseStatus();
                                            updateAllRelBySW(LR, S->info.idSW, "", lic);
                                            cout << "All matching license statuses updated." << endl;
                                            fieldOpt = 0;
                                            break;
                                        }
                                        case 3: {
                                            string ver;
                                            cout << "New Version for all PCs: ";
                                            cin >> ver;
                                            string lic = selectLicenseStatus();
                                            updateAllRelBySW(LR, S->info.idSW, ver, lic);
                                            cout << "All matching versions and licenses updated." << endl;
                                            fieldOpt = 0;
                                            break;
                                        }
                                        case 0:
                                            break;
                                        default:
                                            cout << "Invalid option." << endl;
                                            break;
                                    }
                                }
                            }
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid option." << endl;
                            break;
                    }
                }
                break;
            }

            // Category 4: Delete / Uninstall Data
            case 4: {
                int sub = -1;
                while (sub != 0){
                    printDeleteMenu();
                    cin >> sub;
                    cout << endl;

                    switch (sub){
                        // Uninstall software from PC (single / bulk)
                        case 1: {
                            char again = 'y';
                            while (again == 'y' || again == 'Y'){
                                string idPC, idOrNameSW;
                                cout << "PC ID: ";
                                cin >> idPC;
                                cout << "Software ID or Name to uninstall: ";
                                cin >> idOrNameSW;
                                adrRel R = findRel(LR, idPC, idOrNameSW);

                                if (R == nullptr){
                                    cout << "Installation record not found." << endl;
                                } else{
                                    printSingleRel(R);
                                    char confirm;
                                    cout << "Confirm uninstall this software from PC? (y/n): ";
                                    cin >> confirm;
                                    if (confirm == 'y' || confirm == 'Y'){
                                        deleteRel(LR, idPC, idOrNameSW);
                                        cout << "Software uninstalled from PC." << endl;
                                    } else{
                                        cout << "Uninstall cancelled." << endl;
                                    }
                                }
                                cout << "Uninstall another? (y/n): ";
                                cin >> again;
                            }
                            break;
                        }
                        // Delete PC and cascade its installations (single / bulk)
                        case 2: {
                            char again = 'y';
                            while (again == 'y' || again == 'Y'){
                                string idPC;
                                cout << "PC ID to delete: ";
                                cin >> idPC;
                                adrPC P = findPC(LPC, idPC);

                                if (P == nullptr){
                                    cout << "PC not found." << endl;
                                } else{
                                    printSinglePC(P);
                                    cout << "Warning: This will also delete " << countSWOnPC(LR, idPC) << " installation record(s)." << endl;
                                    char confirm;
                                    cout << "Confirm delete this PC? (y/n): ";
                                    cin >> confirm;
                                    if (confirm == 'y' || confirm == 'Y'){
                                        deletePC(LPC, LR, idPC);
                                        cout << "PC and its installations deleted." << endl;
                                    } else{
                                        cout << "Delete cancelled." << endl;
                                    }
                                }
                                cout << "Delete another PC? (y/n): ";
                                cin >> again;
                            }
                            break;
                        }
                        // Delete software and cascade its installations
                        case 3: {
                            string idOrNameSW;
                            cout << "Software ID or Name to delete: ";
                            cin >> idOrNameSW;
                            adrSW S = findSW(LSW, idOrNameSW);

                            if (S == nullptr){
                                cout << "Software not found." << endl;
                            } else{
                                printSingleSW(S);
                                cout << "Warning: This will also uninstall it from " << countPCWithSW(LR, S->info.idSW) << " PC(s)." << endl;
                                char confirm;
                                cout << "Confirm delete this software? (y/n): ";
                                cin >> confirm;
                                if (confirm == 'y' || confirm == 'Y'){
                                    deleteSW(LSW, LR, S->info.idSW);
                                    cout << "Software and its installations deleted." << endl;
                                } else{
                                    cout << "Delete cancelled." << endl;
                                }
                            }
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid option." << endl;
                            break;
                    }
                }
                break;
            }

            // Category 5: Show Lab Statistics
            case 5: {
                cout << endl;
                printLabStats(LPC, LSW, LR);
                break;
            }

            // Exit program
            case 0: {
                cout << endl << "Exiting program." << endl;
                break;
            }

            default: {
                cout << endl << "Invalid option." << endl;
                break;
            }
        }
    }

    return 0;
}
