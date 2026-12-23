#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

struct Developer {
    int id;
    string name;
};

enum Status {
    Backlog,
    Assigned,
    InProgress,
    Blocked,
    Done
};

struct Task {
    int id;
    string name;
    Status status = Backlog;
    int developerId = -1;
};

vector<Developer> developers;
vector<Task> tasks;

bool emptyName(string name) {
    for (char c : name) {
        if (c != ' ' && c != '\t') return false;
    }
    return true;
}

void addDeveloper() {
    Developer dev;
    cout << "Впишите разработчика: ";
    getline(cin, dev.name);

    if (emptyName(dev.name)) {
        cout << "Имя разработчика не может быть пустым\n";
        return;
    }

    dev.id = developers.size() + 1;

    developers.push_back(dev);

    cout << "Разработчик добавлен\n";
    cout << "ID: " << dev.id << " | Разработчик: " << dev.name << "\n\n";
}

void addTask() {
    Task task;
    cout << "Впишите задачу: ";
    getline(cin, task.name);

    if (emptyName(task.name)) {
        cout << "Название задачи не может быть пустым\n";
        return;
    }

    task.id = tasks.size() + 1;

    tasks.push_back(task);

    cout << "Задача добавлена\n";
    cout << "ID: " << task.id << " | Задача: " << task.name << " | Статус: " << task.status << "\n\n";

}

void assignTask() {
    int taskId, devId;

    cout << "Впишите ID задачи: ";
    cin >> taskId;
    if (!cin || taskId < 1 || taskId > tasks.size()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неверный ID задачи\n";
        return;
    }

    cout << "Впишите ID разработчика: ";
    cin >> devId;
    if (!cin || devId < 1 || devId > developers.size()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неверный ID разработчика\n";
        return;
    }

    tasks[taskId - 1].developerId = devId;
    if (tasks[taskId - 1].status != Done) {
        tasks[taskId - 1].status = Assigned;
    }
    cout << "Задача назначена\n";
    cout << "Задача: " << tasks[taskId - 1].name << " | Разработчик: " << developers[devId - 1].name << "\n\n";
}

void changeStatus() {
    int taskId;
    int status;

    cout << "Впишите ID задачи: ";
    cin >> taskId;
    if (!cin || taskId < 1 || taskId > tasks.size()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неверный ID задачи\n";
        return;
    }

    if (tasks[taskId - 1].developerId == -1) {
        cout << "Сначала назначьте разработчика\n";
        return;
    }

    cout << "Впишите статус (1 - InProgress, 2 - Blocked, 3 - Done): ";
    cin >> status;
    if (!cin) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неверный статус\n";
        return;
    }

    switch (status)
    {
    case 1:
        tasks[taskId - 1].status = InProgress;
        break;
    
    case 2:
        tasks[taskId - 1].status = Blocked;
        break;

    case 3:
        tasks[taskId - 1].status = Done;
        break;

    default:
        cout << "Неверный статус\n\n";
        return;
    }
    cout << "Статус назначен\n\n";
}

void deleteDeveloper() {
    int devId;
    cout << "Впишите ID разработчика: ";
    cin >> devId;
    if (!cin || devId < 1 || devId > developers.size()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неверный ID разработчика\n";
        return;
    }

    developers.erase(developers.begin() + (devId - 1));

    for (int i = 0; i < developers.size(); i++) {
        developers[i].id = i + 1;
    }

    for (Task& task : tasks) {
        if (task.developerId == devId) {
            task.developerId = -1;
            if (task.status != Done) task.status = Backlog;
        } 
        else if (task.developerId > devId) {
            task.developerId--;
        }
    }

    cout << "Разработчик удалён\n\n";
}

void deleteTask() {
    int taskId;
    cout << "Впишите ID задачи: ";
    cin >> taskId;
    if (!cin || taskId < 1 || taskId > tasks.size()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неверный ID задачи\n";
        return;
    }

    tasks.erase(tasks.begin() + (taskId - 1));

    for (int i = 0; i < tasks.size(); i++) {
        tasks[i].id = i + 1;
    }

    cout << "Задача удалена\n\n";
}

void showBoard() {
    string statuses[] = {"Backlog", "Assigned", "InProgress", "Blocked", "Done"};

    cout << "Разработчики:\n";
    for (Developer dev : developers) {
        cout << dev.id << ". " << dev.name << "\n";
    }

    cout << "\nЗадачи:\n";
    if (tasks.empty()) cout << "Нет задач\n";

    for (Task task : tasks) {
        cout << task.id << ". " << task.name << " | Статус: " << statuses[task.status];
        cout << " | Разработчик: ";
        if (task.developerId == -1) cout << "Не назначен\n";
        else cout << developers[task.developerId - 1].name << "\n";
    }
    cout << "\n";
}

void saveFile() {
    string fileName;
    cout << "Введите имя файла: ";
    getline(cin, fileName);

    ofstream file(fileName);

    file << developers.size() << "\n";
    for (Developer dev : developers) {
        file << dev.id << " " << dev.name << "\n";
    }

    file << tasks.size() << "\n";
    for (Task task : tasks) {
        file << task.id << " " << task.status << " " << task.developerId << " " << task.name << "\n";
    }

    file.close();
    if (file) cout << "Доска сохранена\n";
    else cout << "Ошибка сохранения\n";
}

void loadFile() {
    string fileName;
    cout << "Введите имя файла ";
    getline(cin, fileName);

    ifstream file(fileName);
    if (!file) {
        cout << "Файл не найден\n";
        return;
    }

    vector<Developer> devs;
    vector<Task> list;
    int count, status;

    file >> count;
    if (!file || count < 0) return;

    for (int i = 0; i < count; i++) {
        Developer dev;
        file >> dev.id;
        file.ignore();
        getline(file, dev.name);
        if (!file || dev.id != i + 1) return;
        devs.push_back(dev);
    }

    file >> count;
    if (!file || count < 0) return;

    for (int i = 0; i < count; i++) {
        Task task;
        file >> task.id >> status >> task.developerId;
        file.ignore();
        getline(file, task.name);

        if (!file || task.id != i + 1) return;
        if (status < Backlog || status > Done) return;
        if (task.developerId != -1 && (task.developerId < 1 || task.developerId > devs.size())) return;

        task.status = Status(status);
        list.push_back(task);
    }

    developers = devs;
    tasks = list;
    cout << "Доска загружена\n\n";
}

#ifndef BOARD_TESTS
int main() {
    int var;

    while (true) {
        cout << "1. Добавить разработчика\n";
        cout << "2. Добавить задачу\n";
        cout << "3. Назначить задачу разработчику\n";
        cout << "4. Изменить статус\n";
        cout << "5. Показать доску\n";
        cout << "6. Сохранить доску\n";
        cout << "7. Загрузить доску\n";
        cout << "8. Создать пустую доску\n";
        cout << "9. Удалить разработчика\n";
        cout << "10. Удалить задачу\n";
        cout << "0. Выход\n\n";

        cin >> var;
        if (!cin) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Неверный пункт меню\n";
            continue;
        }
        cin.ignore(10000, '\n');

        switch (var) {
            case 1: addDeveloper(); break;
            case 2: addTask(); break;
            case 3: assignTask(); break;
            case 4: changeStatus(); break;
            case 5: showBoard(); break;
            case 6: saveFile(); break;
            case 7: loadFile(); break;
            case 8:
                developers.clear();
                tasks.clear();
                break;
            case 9: deleteDeveloper(); break;
            case 10: deleteTask(); break;
            case 0: return 0;
            default: cout << "Неверный пункт меню\n";
        }
    }
}
#endif

