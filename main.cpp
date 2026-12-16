
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

struct Computer {
    string model;
    string cpu;
    int ram;
    int price;
};

const int PowerRam = 16; // Powerful configuration


void addNewPC(vector<Computer>& computers) {
    Computer temp;

    cout << "Enter model: ";
    cin >> temp.model;

    cout << "Enter processor: ";
    cin >> temp.cpu;

    cout << "Enter RAM amount: ";
    cin >> temp.ram;

    cout << "Enter price: ";
    cin >> temp.price;

    computers.push_back(temp);
    cout << "Computer added successfully.";
}

void removePC(vector<Computer>& computers) {
    if (computers.empty()) {
        cout << "Computer catalog is empty!";
        return;
    }

    cout << "Computer list:\n";

    for (int i = 0; i < computers.size(); i++) {
        cout << i + 1 << ". " << computers[i].model << endl;
    }

    int index;

    cout << "Enter the computer number to remove: ";
    cin >> index;

    if (index >= 1 && index <= computers.size()) {
        computers.erase(computers.begin() + index - 1);
        cout << "Computer removed successfully.";
    }
    else {
        cout << "Computer not found!";
    }
}

void showAllPC(vector<Computer>& computers) {
    if (computers.empty()) {
        cout << "Computer catalog is empty!";
        return;
    }

    cout << "Computer list:\n";

    for (int i = 0; i < computers.size(); i++) {
        cout << i + 1 << ". Model: " << computers[i].model << endl;
        cout << "Processor: " << computers[i].cpu << endl;
        cout << "RAM: " << computers[i].ram << " GB" << endl;
        cout << "Price: " << computers[i].price << endl;
    }
}

void searchCPU(vector<Computer>& computers) {
    if (computers.empty()) {
        cout << "Computer catalog is empty!";
        return;
    }

    string search;

    cout << "Enter processor name: ";
    cin >> search;

    bool found = false;

    for (int i = 0; i < computers.size(); i++) {
        if (computers[i].cpu == search) {
            cout << i + 1 << ". " << computers[i].model << endl;
            cout << "Processor: " << computers[i].cpu << endl;
            cout << "RAM: " << computers[i].ram << " GB" << endl;
            cout << "Price: " << computers[i].price << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No computers with this processor were found.";
    }
}

void sortPrice(vector<Computer>& computers) {
    if (computers.empty()) {
        cout << "Computer catalog is empty!";
        return;
    }

    cout << "Computers sorted by price:\n";

    for (int i = 0; i < computers.size(); i++) {
        for (int j = 0; j < computers.size() - 1 - i; j++) {
            if (computers[j].price < computers[j + 1].price) {
                Computer temp = computers[j];
                computers[j] = computers[j + 1];
                computers[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < computers.size(); i++) {
        cout << computers[i].model << " -- "
             << computers[i].price << endl;
    }
}

void showPowerfulPC(vector<Computer>& computers) {
    if (computers.empty()) {
        cout << "Computer catalog is empty!";
        return;
    }

    bool found = false;

    cout << "Powerful computer configurations:\n";

    for (int i = 0; i < computers.size(); i++) {
        if (computers[i].ram >= PowerRam) {
            cout << i + 1 << ". "
                 << computers[i].model << " -- "
                 << computers[i].ram << " GB RAM" << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No powerful configurations found.";
    }
}

void saveToFile(vector<Computer>& computers) {
    ofstream file("computers.txt");

    if (!file.is_open()) {
        cout << "Error opening file!";
        return;
    }

    for (int i = 0; i < computers.size(); i++) {
        file << "Model: " << computers[i].model << endl;
        file << "Processor: " << computers[i].cpu << endl;
        file << "RAM: " << computers[i].ram << " GB" << endl;
        file << "Price: " << computers[i].price << endl;
    }

    file.close();

    cout << "Computer catalog saved successfully!";
}

int main() {

    vector<Computer> computers;

    int chooseMenu;

    do {
        cout << endl;
        cout << "===== Computer Catalog =====" << endl;
        cout << "1. Add computer" << endl;
        cout << "2. Remove computer" << endl;
        cout << "3. Show all computers" << endl;
        cout << "4. Search by processor" << endl;
        cout << "5. Sort by price" << endl;
        cout << "6. Show powerful configurations" << endl;
        cout << "7. Save to file" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: ";

        cin >> chooseMenu;

        if (chooseMenu < 0 || chooseMenu > 7) {
            cout << "Invalid menu option!";
        }

        switch (chooseMenu) {
            case 1: addNewPC(computers); break;
            case 2: removePC(computers); break;
            case 3: showAllPC(computers); break;
            case 4: searchCPU(computers); break;
            case 5: sortPrice(computers); break;
            case 6: showPowerfulPC(computers); break;
            case 7: saveToFile(computers); break;
        }

    } while (chooseMenu != 0);

}
