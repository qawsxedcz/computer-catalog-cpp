#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>
#include <vector>
using namespace std;

struct computers
    {
        string model;
        string cpu;
        int ram;
        int price;
    };

const int PowerRam = 16; //сильная конфигурация


void AddNewPC(vector<computers> &pc) {
    computers temp;

    cout << "Введите модель: ";
    cin >> temp.model;

    cout << "Введите процессор: ";
    cin >> temp.cpu;

    cout << "Введите количество ОЗУ: ";
    cin >> temp.ram;

    cout << "Введите цену: ";
    cin >> temp.price;

    pc.push_back(temp);
    cout << "Компьютер добавлен.";
}

void RemovePC(vector<computers> &pc) {
    if (pc.empty()) {
        cout << "Список компьютеров пуст!";
        return;
    }

    cout << "Список компьютеров:\n";

    for (int i = 0; i < pc.size(); i++) {
        cout << i + 1 << ". " << pc[i].model << endl;
    }
    
    int index;

    cout << "Введите номер компьютера для удаления: ";
    cin >> index;

    if (index >= 1 && index <= pc.size()) {
        pc.erase(pc.begin() + index - 1);
        cout << "Компьютер удалён";
    }
    else cout << "Такого компьюетра не существует!";
}

void ShowAllPC (vector<computers> &pc) {
    if (pc.empty()) {
        cout << "Список компьютеров пуст!";
        return;
    }

    cout << "Список компьютеров:\n";

    for (int i = 0; i < pc.size(); i++) {
        cout << i + 1 << ". " << "Модель: " << pc[i].model << endl;
        cout << "Процессор: " << pc[i].cpu << endl;
        cout << "ОЗУ: " << pc[i].ram << endl;
        cout << "Цена: " << pc[i].price << endl;
    }

}

void SearchCPU (vector<computers> &pc) {
    if (pc.empty()) {
        cout << "Список компьютеров пуст!";
        return;
    }
    string search;

    cout << "Введите название процессора: ";
    cin >> search;

    bool found = false;

    for (int i = 0; i < pc.size(); i++) {
        if (pc[i].cpu == search) {
            cout << i + 1 << ". " << pc[i].model << endl;;
            cout << "Процессор: " << pc[i].cpu << endl;
            cout << "ОЗУ: " << pc[i].ram << endl;
            cout << "Цена: " << pc[i].price << endl;

            found = true;
        }
    }
    if (!found) {
        cout << "Компьютеры с таким процессором не найдены.";
    }
}

void SortPrice (vector<computers> &pc) {
     if (pc.empty()) {
        cout << "Список компьютеров пуст!";
        return;
    }

    cout << "Список компьюетров отсортированных по цене:\n";

    for (int i = 0; i < pc.size(); i++) {
        for (int j = 0; j < pc.size() - 1 - i; j++) {
            if (pc[j].price < pc[j + 1].price) {
                computers temp = pc[j];
                pc[j] = pc[j + 1];
                pc[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < pc.size(); i++) {
        cout << pc[i].model << " -- " << pc[i].price << endl;
    }
}

void PowerConf(vector<computers> &pc) {
     if (pc.empty()) {
        cout << "Список компьютеров пуст!";
        return;
    }
    bool found = false;

    cout << "Список мощный конфигураций:\n";

    for(int i = 0; i < pc.size(); i++) {
        if (pc[i].ram >= PowerRam) {
            cout << i + 1 << ". " << pc[i].model << " -- " << pc[i].ram << " ОЗУ" << endl;
            found = true;
        }
    }

    if(!found) {
        cout << "Мощных конфигураций не найдено.";
    }
}

void SaveToFile(vector<computers> &pc) {
    ofstream file("computers.txt");

    if (!file.is_open()) {
        cout << "Ошибка открытия файла!";
        return;
    }

    for (int i = 0; i < pc.size(); i ++) {
        file << "Модель: " << pc[i].model << endl;
        file << "Процессор: " << pc[i].cpu << endl;
        file << "Оперативная память: " << pc[i].ram << endl;
        file << "Цена: " << pc[i].price << endl;
    }
    file.close();

    cout << "Список с компьютерами сохранен!";
}



int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    vector<computers> pc;
    
    int chooseMenu;
    do {
    cout << endl;
    cout << "===== Компьютерная техника =====" << endl;
    cout << "1. Добавить компьютер" << endl;
    cout << "2. Удалить компьютер" << endl;
    cout << "3. Показать все" << endl;
    cout << "4. Поиск по процессору" << endl;
    cout << "5. Сортировка по цене" << endl;
    cout << "6. Показать мощные конфигурации" << endl;
    cout << "7. Сохранить в файл" << endl;
    cout << "0. Выход" << endl;
    cout << "Ваш выбор: ";
    cin >> chooseMenu;

    if (chooseMenu < 0 || chooseMenu > 7) {
        cout << "Вы выбрали не существующий пункт!";
    }
    
    switch (chooseMenu) {
        case 1: AddNewPC(pc); break;
        case 2: RemovePC(pc); break;
        case 3: ShowAllPC(pc); break;
        case 4: SearchCPU(pc); break;
        case 5: SortPrice(pc); break;
        case 6: PowerConf(pc); break;
        case 7: SaveToFile(pc); break;
    }


    } while (chooseMenu != 0);
    
}