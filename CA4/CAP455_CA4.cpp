#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <stdexcept>
#include <cstdio>
using namespace std;

const char* INV_FILE = "inventory.dat";
const char* PROJECT_FILE = "projects.dat";
const char* BACKUP_FILE = "inventory_backup.dat";
const char* PROJECT_BACKUP_FILE = "projects_backup.dat";

enum Category { ELECTRONICS = 0, HARDWARE = 1, POWER = 2 };

struct PartRecord {
    int id;
    int qty;
    char name[40];
    char loc[20];
    Category cat;
};

struct ProjectRecord {
    int id;
    char name[40];
    char lead[30];
};

class ProjectException : public runtime_error {
public:
    explicit ProjectException(const string& message) : runtime_error(message) {}
};

template <typename T>
class NumberValidator {
public:
    static bool isPositive(T value) { return value > 0; }
    static bool isNonNegative(T value) { return value >= 0; }
};

template <typename T>
void printHeading(const T& heading) {
    cout << "\n========== " << heading << " ==========\n";
}

void copyText(char* destination, const char* source, int size) {
    strncpy(destination, source, size - 1);
    destination[size - 1] = '\0';
}

void clearInputLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const char* message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            clearInputLine();
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        clearInputLine();
    }
}

int readCategory() {
    int value = readInt("Category (0=Electronics, 1=Hardware, 2=Power): ");
    if (value < 0 || value > 2)
        throw ProjectException("Category must be 0, 1, or 2.");
    return value;
}

class Part {
protected:
    int id;
    int qty;
    char name[40];
    char loc[20];
    Category cat;

public:
    static int totalPartsCount;

    Part() : id(0), qty(0), cat(HARDWARE) {
        strcpy(name, "ROBOT");
        strcpy(loc, "MP");
    }

    Part(int i, const char* n, Category c, int q, const char* location)
        : id(i), qty(q), cat(c) {
        copyText(name, n, 40);
        copyText(loc, location, 20);
    }

    Part(const Part& p) : id(p.id), qty(p.qty), cat(p.cat) {
        strcpy(name, p.name);
        strcpy(loc, p.loc);
    }

    virtual ~Part() {}

    virtual const char* getType() const { return "General Part"; }

    virtual void display() const {
        cout << "ID: " << id << " | Name: " << name
             << " | Type: " << getType() << " | Quantity: " << qty
             << " | Location: " << loc;
        if (qty <= 2) cout << " [LOW STOCK ALERT]";
        cout << '\n';
    }

    void update(int newQty, const char* newLocation) {
        qty = newQty;
        copyText(loc, newLocation, 20);
    }

    int getId() const { return id; }
    int getQuantity() const { return qty; }
    Category getCategory() const { return cat; }
    const char* getName() const { return name; }
    const char* getLocation() const { return loc; }

    operator int() const { return qty; }

    bool operator==(const Part& other) const { return id == other.id; }
    bool operator<(const Part& other) const { return qty < other.qty; }
    int operator+(const Part& other) const { return qty + other.qty; }

    friend ostream& operator<<(ostream& out, const Part& p);
    friend istream& operator>>(istream& in, Part& p);
};

int Part::totalPartsCount = 0;

ostream& operator<<(ostream& out, const Part& p) {
    out << "ID: " << p.id << " | Name: " << p.name
        << " | Type: " << p.getType() << " | Quantity: " << p.qty
        << " | Location: " << p.loc;
    if (p.qty <= 2) out << " [LOW STOCK ALERT]";
    return out;
}

istream& operator>>(istream& in, Part& p) {
    int categoryValue;
    cout << "Part ID: ";
    in >> p.id;
    if (!in) return in;
    clearInputLine();

    cout << "Part Name: ";
    in.getline(p.name, 40);
    if (!in) return in;

    cout << "Category (0=Electronics, 1=Hardware, 2=Power): ";
    in >> categoryValue;
    if (!in) return in;

    cout << "Quantity: ";
    in >> p.qty;
    if (!in) return in;
    clearInputLine();

    cout << "Location: ";
    in.getline(p.loc, 20);
    if (!in) return in;

    if (p.id <= 0 || p.qty < 0 || categoryValue < 0 || categoryValue > 2 ||
        strlen(p.name) == 0 || strlen(p.loc) == 0) {
        in.setstate(ios::failbit);
        return in;
    }
    p.cat = static_cast<Category>(categoryValue);
    return in;
}

class ElectronicsPart : public Part {
public:
    ElectronicsPart() : Part() { cat = ELECTRONICS; }
    ElectronicsPart(int i, const char* n, int q, const char* location)
        : Part(i, n, ELECTRONICS, q, location) {}
    const char* getType() const override { return "Electronics"; }
    void display() const override { cout << "[ELECTRONIC PART] " << *this << '\n'; }
};

class HardwarePart : public Part {
public:
    HardwarePart() : Part() { cat = HARDWARE; }
    HardwarePart(int i, const char* n, int q, const char* location)
        : Part(i, n, HARDWARE, q, location) {}
    const char* getType() const override { return "Hardware"; }
    void display() const override { cout << "[HARDWARE PART] " << *this << '\n'; }
};

class PowerPart : public Part {
public:
    PowerPart() : Part() { cat = POWER; }
    PowerPart(int i, const char* n, int q, const char* location)
        : Part(i, n, POWER, q, location) {}
    const char* getType() const override { return "Power"; }
    void display() const override { cout << "[POWER PART] " << *this << '\n'; }
};

class Project {
    int id;
    char name[40];
    char lead[30];
public:
    Project() : id(0) {
        strcpy(name, "AI human");
        strcpy(lead, "unassigned");
    }
    Project(int i, const char* n, const char* l) : id(i) {
        copyText(name, n, 40);
        copyText(lead, l, 30);
    }
    Project(const Project& p) : id(p.id) {
        strcpy(name, p.name);
        strcpy(lead, p.lead);
    }
    Project& operator=(const Project& p) {
        if (this != &p) {
            id = p.id;
            strcpy(name, p.name);
            strcpy(lead, p.lead);
        }
        return *this;
    }
    ~Project() {}
    int getId() const { return id; }
    const char* getName() const { return name; }
    const char* getLead() const { return lead; }
    void update(const char* n, const char* l) {
        copyText(name, n, 40);
        copyText(lead, l, 30);
    }
    void display() const {
        cout << "Project ID: " << id << " | Title: " << name
             << " | Lead: " << lead << '\n';
    }
    ProjectRecord makeRecord() const {
        ProjectRecord r;
        r.id = id;
        copyText(r.name, name, 40);
        copyText(r.lead, lead, 30);
        return r;
    }
};

vector<Part*> parts;
list<Project> projects;

bool partIdExists(int id) {
    return find_if(parts.begin(), parts.end(), [id](Part* p) {
        return p->getId() == id;
    }) != parts.end();
}

bool projectIdExists(int id) {
    return find_if(projects.begin(), projects.end(), [id](const Project& p) {
        return p.getId() == id;
    }) != projects.end();
}

Part* createPart(const PartRecord& r) {
    switch (r.cat) {
        case ELECTRONICS: return new ElectronicsPart(r.id, r.name, r.qty, r.loc);
        case HARDWARE: return new HardwarePart(r.id, r.name, r.qty, r.loc);
        case POWER: return new PowerPart(r.id, r.name, r.qty, r.loc);
        default: return nullptr;
    }
}

PartRecord makeRecord(const Part& p) {
    PartRecord r;
    r.id = p.getId();
    r.qty = p.getQuantity();
    copyText(r.name, p.getName(), 40);
    copyText(r.loc, p.getLocation(), 20);
    r.cat = p.getCategory();
    return r;
}

void loadParts() {
    ifstream file(INV_FILE, ios::binary);
    PartRecord r;
    while (file.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        if (r.id <= 0 || r.qty < 0 || r.cat < ELECTRONICS || r.cat > POWER || partIdExists(r.id))
            continue;
        Part* p = createPart(r);
        if (p) parts.push_back(p);
    }
    Part::totalPartsCount = static_cast<int>(parts.size());
}

void loadProjects() {
    ifstream file(PROJECT_FILE, ios::binary);
    ProjectRecord r;
    while (file.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        if (r.id > 0 && !projectIdExists(r.id))
            projects.push_back(Project(r.id, r.name, r.lead));
    }
}

bool saveAllParts() {
    ofstream file(INV_FILE, ios::binary | ios::trunc);
    if (!file) return false;
    for (Part* p : parts) {
        PartRecord r = makeRecord(*p);
        file.write(reinterpret_cast<const char*>(&r), sizeof(r));
    }
    return static_cast<bool>(file);
}

bool saveAllProjects() {
    ofstream file(PROJECT_FILE, ios::binary | ios::trunc);
    if (!file) return false;
    for (const Project& p : projects) {
        ProjectRecord r = p.makeRecord();
        file.write(reinterpret_cast<const char*>(&r), sizeof(r));
    }
    return static_cast<bool>(file);
}

Part* findPartById(int id) {
    auto it = find_if(parts.begin(), parts.end(), [id](Part* p) {
        return p->getId() == id;
    });
    return (it == parts.end()) ? nullptr : *it;
}

void addPart() {
    if (parts.size() >= 500) throw ProjectException("Inventory capacity (500) reached.");
    Part temp;
    cin >> temp;
    if (!cin) {
        cin.clear();
        clearInputLine();
        throw ProjectException("Invalid part details. Record was not added.");
    }
    if (!NumberValidator<int>::isPositive(temp.getId()))
        throw ProjectException("Part ID must be positive.");
    if (!NumberValidator<int>::isNonNegative(temp.getQuantity()))
        throw ProjectException("Quantity cannot be negative.");
    if (partIdExists(temp.getId())) throw ProjectException("Duplicate Part ID. Use a unique ID.");

    PartRecord r = makeRecord(temp);
    Part* p = createPart(r);
    if (!p) throw ProjectException("Invalid part category.");
    parts.push_back(p);
    Part::totalPartsCount = static_cast<int>(parts.size());
    if (!saveAllParts()) {
        parts.pop_back();
        delete p;
        Part::totalPartsCount = static_cast<int>(parts.size());
        throw ProjectException("Could not save inventory. Add operation rolled back.");
    }
    cout << "Part added and saved successfully.\n";
}

void viewParts() {
    printHeading("ROBOTICS CLUB INVENTORY");
    cout << "Total Parts: " << parts.size() << '\n';
    if (parts.empty()) { cout << "Inventory is empty.\n"; return; }
    for (const Part* p : parts) p->display();

    int lowStock = static_cast<int>(count_if(parts.begin(), parts.end(), [](Part* p) {
        return p->getQuantity() <= 2;
    }));
    cout << "Low-stock parts (quantity <= 2): " << lowStock << '\n';
}

void searchPart() {
    int id = readInt("Enter Part ID to search: ");
    Part* p = findPartById(id);
    if (p) { cout << "Part found:\n"; p->display(); }
    else cout << "Part not found.\n";
}

void updatePart() {
    int id = readInt("Enter Part ID to update: ");
    Part* p = findPartById(id);
    if (!p) throw ProjectException("Part ID not found. Nothing was updated.");

    cout << "Current record:\n";
    p->display();
    int newQty = readInt("Enter new quantity: ");
    if (!NumberValidator<int>::isNonNegative(newQty))
        throw ProjectException("Quantity cannot be negative.");
    char newLocation[20];
    cout << "Enter new location: ";
    cin.getline(newLocation, 20);
    if (strlen(newLocation) == 0) throw ProjectException("Location cannot be empty.");

    cout << "Confirm update? (Y/N): ";
    char confirm; cin >> confirm; clearInputLine();
    if (confirm != 'Y' && confirm != 'y') { cout << "Update cancelled.\n"; return; }

    int oldQty = p->getQuantity();
    char oldLocation[20]; copyText(oldLocation, p->getLocation(), 20);
    p->update(newQty, newLocation);
    if (saveAllParts()) cout << "Part updated successfully.\n";
    else {
        p->update(oldQty, oldLocation);
        throw ProjectException("Saving failed. Previous values restored.");
    }
}

void deletePart() {
    int id = readInt("Enter Part ID to delete: ");
    auto it = find_if(parts.begin(), parts.end(), [id](Part* p) {
        return p->getId() == id;
    });
    if (it == parts.end()) throw ProjectException("Part ID not found. Nothing was deleted.");

    Part* selected = *it;
    cout << "Selected record:\n"; selected->display();
    cout << "Confirm deletion? (Y/N): ";
    char confirm; cin >> confirm; clearInputLine();
    if (confirm != 'Y' && confirm != 'y') { cout << "Delete cancelled.\n"; return; }

    size_t oldPosition = static_cast<size_t>(it - parts.begin());
    parts.erase(it);
    Part::totalPartsCount = static_cast<int>(parts.size());
    if (saveAllParts()) {
        delete selected;
        cout << "Part deleted successfully.\n";
    } else {
        parts.insert(parts.begin() + static_cast<long>(oldPosition), selected);
        Part::totalPartsCount = static_cast<int>(parts.size());
        throw ProjectException("Saving failed. Delete operation rolled back.");
    }
}

void registerProject() {
    int id = readInt("Project ID: ");
    if (!NumberValidator<int>::isPositive(id) || projectIdExists(id))
        throw ProjectException("Project ID must be positive and unique.");
    char name[40], lead[30];
    cout << "Project Title: "; cin.getline(name, 40);
    cout << "Team Lead: "; cin.getline(lead, 30);
    if (strlen(name) == 0 || strlen(lead) == 0)
        throw ProjectException("Project title and team lead cannot be empty.");
    projects.push_back(Project(id, name, lead));
    if (saveAllProjects()) cout << "Project registered successfully.\n";
    else { projects.pop_back(); throw ProjectException("Project could not be saved."); }
}

void viewProjects() {
    printHeading("ROBOTICS CLUB BUILD LOG");
    if (projects.empty()) { cout << "No projects registered.\n"; return; }
    for (const Project& p : projects) p.display();
}

void updateProject() {
    int id = readInt("Enter Project ID to update: ");
    auto it = find_if(projects.begin(), projects.end(), [id](const Project& p) { return p.getId() == id; });
    if (it == projects.end()) throw ProjectException("Project not found.");
    char name[40], lead[30];
    cout << "New Project Title: "; cin.getline(name, 40);
    cout << "New Team Lead: "; cin.getline(lead, 30);
    if (!strlen(name) || !strlen(lead)) throw ProjectException("Title and lead cannot be empty.");
    Project old = *it;
    it->update(name, lead);
    if (!saveAllProjects()) { *it = old; throw ProjectException("Save failed. Project update rolled back."); }
    cout << "Project updated successfully.\n";
}

void deleteProject() {
    int id = readInt("Enter Project ID to delete: ");
    auto it = find_if(projects.begin(), projects.end(), [id](const Project& p) { return p.getId() == id; });
    if (it == projects.end()) throw ProjectException("Project not found.");
    cout << "Confirm project deletion? (Y/N): ";
    char confirm; cin >> confirm; clearInputLine();
    if (confirm != 'Y' && confirm != 'y') { cout << "Delete cancelled.\n"; return; }
    Project old = *it;
    auto next = projects.erase(it);
    if (!saveAllProjects()) { projects.insert(next, old); throw ProjectException("Save failed. Project deletion rolled back."); }
    cout << "Project deleted successfully.\n";
}

void sortPartsByQuantity() {
    sort(parts.begin(), parts.end(), [](Part* a, Part* b) {
        if (a->getQuantity() == b->getQuantity()) return a->getId() < b->getId();
        return a->getQuantity() < b->getQuantity();
    });
    cout << "Inventory sorted by quantity (lowest to highest):\n";
    for (Part* p : parts) p->display();
}

void compareParts() {
    int firstId = readInt("Enter first Part ID: ");
    int secondId = readInt("Enter second Part ID: ");
    Part* first = findPartById(firstId);
    Part* second = findPartById(secondId);
    if (!first || !second) throw ProjectException("One or both Part IDs were not found.");
    cout << "Operator == : " << ((*first == *second) ? "Same Part ID\n" : "Different Part IDs\n");
    cout << "Operator <  : " << ((*first < *second) ? "First has smaller quantity\n" : "First does not have smaller quantity\n");
    cout << "Operator +  : Combined quantity = " << (*first + *second) << '\n';
    int converted = static_cast<int>(*first);
    cout << "Type conversion (Part to int): " << converted << '\n';
}

void showAudit() {
    int id = readInt("Enter Part ID for audit: ");
    Part* p = findPartById(id);
    if (!p) throw ProjectException("Part not found.");
    cout << "[AUDIT] ID: " << p->getId() << " | Name: " << p->getName()
         << " | Location: " << p->getLocation() << " | Quantity: " << p->getQuantity() << '\n';
}

bool copyFile(const char* sourceName, const char* destinationName) {
    ifstream source(sourceName, ios::binary);
    if (!source) return false;
    ofstream destination(destinationName, ios::binary | ios::trunc);
    if (!destination) return false;
    destination << source.rdbuf();
    return static_cast<bool>(destination);
}

void createBackup() {
    if (!saveAllParts() || !saveAllProjects())
        throw ProjectException("Could not save current data before backup.");
    bool partOK = copyFile(INV_FILE, BACKUP_FILE);
    bool projectOK = copyFile(PROJECT_FILE, PROJECT_BACKUP_FILE);
    if (partOK && projectOK)
        cout << "Backup created: " << BACKUP_FILE << " and " << PROJECT_BACKUP_FILE << '\n';
    else
        throw ProjectException("Backup failed. Check that the data files are available.");
}

void exportCSV() {
    ofstream file("inventory_report.csv");
    if (!file) throw ProjectException("Could not create inventory_report.csv.");
    file << "Part ID,Part Name,Category,Quantity,Location\n";
    for (Part* p : parts) {
        const char* category = p->getCategory() == ELECTRONICS ? "Electronics" :
                               p->getCategory() == HARDWARE ? "Hardware" : "Power";
        file << p->getId() << ",\"" << p->getName() << "\","
             << category << "," << p->getQuantity() << ",\""
             << p->getLocation() << "\"\n";
    }
    if (!file) throw ProjectException("An error occurred while writing the CSV file.");
    cout << "Inventory exported successfully to inventory_report.csv\n";
}

void showStatistics() {
    int lowStock = static_cast<int>(count_if(parts.begin(), parts.end(), [](Part* p) {
        return p->getQuantity() <= 2;
    }));
    int electronics = static_cast<int>(count_if(parts.begin(), parts.end(), [](Part* p) {
        return p->getCategory() == ELECTRONICS;
    }));
    int hardware = static_cast<int>(count_if(parts.begin(), parts.end(), [](Part* p) {
        return p->getCategory() == HARDWARE;
    }));
    int power = static_cast<int>(count_if(parts.begin(), parts.end(), [](Part* p) {
        return p->getCategory() == POWER;
    }));
    printHeading("INVENTORY STATISTICS");
    cout << "Total parts: " << parts.size() << "\nLow stock: " << lowStock
         << "\nElectronics: " << electronics << "\nHardware: " << hardware
         << "\nPower: " << power << '\n';
}

void cleanup() {
    for (Part* p : parts) delete p;
    parts.clear();
    Part::totalPartsCount = 0;
}

void showMenu() {
    cout << "\n======= ROBOTICS CLUB PARTS AND BUILD LOG =======\n"
         << "1. Add Part (Create)\n"
         << "2. View Inventory (Read)\n"
         << "3. Search Part\n"
         << "4. Update Part\n"
         << "5. Delete Part\n"
         << "6. Register Build Project\n"
         << "7. View Build Projects\n"
         << "8. Update Build Project\n"
         << "9. Delete Build Project\n"
         << "10. Audit Part\n"
         << "11. Compare Parts (Operator Overloading)\n"
         << "12. Sort Parts by Quantity (STL sort)\n"
         << "13. Inventory Statistics (STL count_if)\n"
         << "14. Create Data Backup (Advanced Feature)\n"
         << "15. Export Inventory to CSV (Advanced Feature)\n"
         << "16. Exit\n";
}

int main() {
    try {
        loadParts();
        loadProjects();
        cout << "Data loaded. Parts: " << parts.size() << " | Projects: " << projects.size() << '\n';

        int choice;
        do {
            showMenu();
            choice = readInt("Enter your choice: ");
            try {
                switch (choice) {
                    case 1: addPart(); break;
                    case 2: viewParts(); break;
                    case 3: searchPart(); break;
                    case 4: updatePart(); break;
                    case 5: deletePart(); break;
                    case 6: registerProject(); break;
                    case 7: viewProjects(); break;
                    case 8: updateProject(); break;
                    case 9: deleteProject(); break;
                    case 10: showAudit(); break;
                    case 11: compareParts(); break;
                    case 12: sortPartsByQuantity(); break;
                    case 13: showStatistics(); break;
                    case 14: createBackup(); break;
                    case 15: exportCSV(); break;
                    case 16: cout << "Exiting Robotics Club System...\n"; break;
                    default: cout << "Invalid menu choice. Select 1 to 16.\n";
                }
            } catch (const ProjectException& e) {
                cout << "Project Error: " << e.what() << '\n';
            } catch (const exception& e) {
                cout << "Unexpected Error: " << e.what() << '\n';
            }
        } while (choice != 16);
    } catch (const exception& e) {
        cerr << "Application could not start: " << e.what() << '\n';
    }

    cleanup();
    cout << "All dynamically allocated memory released.\n";
    return 0;
}
