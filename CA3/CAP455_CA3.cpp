#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
#include <string>
using namespace std;

const int MAX = 50;
const char* INV_FILE = "inventory.dat";
const char* PROJECT_FILE = "projects.dat";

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
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        clearInputLine();
    }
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

    Part(const Part& p)
        : id(p.id), qty(p.qty), cat(p.cat) {
        strcpy(name, p.name);
        strcpy(loc, p.loc);
    }

    virtual ~Part() {}

    virtual const char* getType() const {
        return "General Part";
    }

    virtual void display() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Type: " << getType()
             << " | Quantity: " << qty
             << " | Location: " << loc;

        if (qty <= 2)
            cout << " [LOW STOCK ALERT]";

        cout << '\n';
    }

    void setData(int i, const char* n, Category c, int q,
                 const char* location) {
        id = i;
        qty = q;
        cat = c;
        copyText(name, n, 40);
        copyText(loc, location, 20);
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

    operator int() const {
        return qty;
    }

    bool operator==(const Part& other) const {
        return id == other.id;
    }

    bool operator<(const Part& other) const {
        return qty < other.qty;
    }

    int operator+(const Part& other) const {
        return qty + other.qty;
    }

    friend ostream& operator<<(ostream& out, const Part& p);
    friend istream& operator>>(istream& in, Part& p);
};

int Part::totalPartsCount = 0;

ostream& operator<<(ostream& out, const Part& p) {
    out << "ID: " << p.id
        << " | Name: " << p.name
        << " | Type: " << p.getType()
        << " | Quantity: " << p.qty
        << " | Location: " << p.loc;
    if (p.qty <= 2)
        out << " [LOW STOCK ALERT]";
    return out;
}

istream& operator>>(istream& in, Part& p) {
    int categoryValue;

    cout << "Part ID: ";
    in >> p.id;

    clearInputLine();
    cout << "Part Name: ";
    in.getline(p.name, 40);

    cout << "Category (0=Electronics, 1=Hardware, 2=Power): ";
    in >> categoryValue;

    cout << "Quantity: ";
    in >> p.qty;

    clearInputLine();
    cout << "Location: ";
    in.getline(p.loc, 20);

    if (categoryValue < 0 || categoryValue > 2 ||
        p.id <= 0 || p.qty < 0) {
        in.setstate(ios::failbit);
        return in;
    }

    p.cat = static_cast<Category>(categoryValue);
    return in;
}

class ElectronicsPart : public Part {
public:
    ElectronicsPart() : Part() {
        cat = ELECTRONICS;
    }

    ElectronicsPart(int i, const char* n, int q, const char* location)
        : Part(i, n, ELECTRONICS, q, location) {}

    const char* getType() const override {
        return "Electronics";
    }

    void display() const override {
        cout << "[ELECTRONIC PART] " << *this << '\n';
    }
};

class HardwarePart : public Part {
public:
    HardwarePart() : Part() {
        cat = HARDWARE;
    }

    HardwarePart(int i, const char* n, int q, const char* location)
        : Part(i, n, HARDWARE, q, location) {}

    const char* getType() const override {
        return "Hardware";
    }

    void display() const override {
        cout << "[HARDWARE PART] " << *this << '\n';
    }
};

class PowerPart : public Part {
public:
    PowerPart() : Part() {
        cat = POWER;
    }

    PowerPart(int i, const char* n, int q, const char* location)
        : Part(i, n, POWER, q, location) {}

    const char* getType() const override {
        return "Power";
    }

    void display() const override {
        cout << "[POWER PART] " << *this << '\n';
    }
};

Part* createPart(const PartRecord& record) {
    switch (record.cat) {
        case ELECTRONICS:
            return new ElectronicsPart(record.id, record.name,
                                       record.qty, record.loc);
        case HARDWARE:
            return new HardwarePart(record.id, record.name,
                                    record.qty, record.loc);
        case POWER:
            return new PowerPart(record.id, record.name,
                                 record.qty, record.loc);
        default:
            return nullptr;
    }
}

PartRecord makeRecord(const Part& p) {
    PartRecord record;
    record.id = p.getId();
    record.qty = p.getQuantity();
    copyText(record.name, p.getName(), 40);
    copyText(record.loc, p.getLocation(), 20);
    record.cat = p.getCategory();
    return record;
}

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

    void display() const {
        cout << "Project ID: " << id
             << " | Title: " << name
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

//here i used File Handling
Part* parts[MAX];
Project projects[MAX];
int partCount = 0;
int projectCount = 0;

bool partIdExists(int id) {
    for (int i = 0; i < partCount; i++)
        if (parts[i]->getId() == id)
            return true;
    return false;
}

bool projectIdExists(int id) {
    for (int i = 0; i < projectCount; i++)
        if (projects[i].getId() == id)
            return true;
    return false;
}

void loadParts() {
    ifstream file(INV_FILE, ios::binary);
    PartRecord record;

    while (file.read(reinterpret_cast<char*>(&record), sizeof(record))) {
        if (partCount >= MAX)
            break;

        if (record.id <= 0 || record.qty < 0 ||
            record.cat < ELECTRONICS || record.cat > POWER)
            continue;

        if (partIdExists(record.id))
            continue;

        Part* p = createPart(record);
        if (p != nullptr) {
            parts[partCount++] = p;
        }
    }

    Part::totalPartsCount = partCount;
}

void loadProjects() {
    ifstream file(PROJECT_FILE, ios::binary);
    ProjectRecord record;

    while (file.read(reinterpret_cast<char*>(&record), sizeof(record))) {
        if (projectCount >= MAX)
            break;

        if (record.id > 0 && !projectIdExists(record.id)) {
            projects[projectCount++] =
                Project(record.id, record.name, record.lead);
        }
    }
}

bool saveAllParts() {
    ofstream file(INV_FILE, ios::binary | ios::trunc);
    if (!file) {
        cout << "Error: Cannot open inventory file for saving.\n";
        return false;
    }

    for (int i = 0; i < partCount; i++) {
        PartRecord record = makeRecord(*parts[i]);
        file.write(reinterpret_cast<char*>(&record), sizeof(record));
    }

    return static_cast<bool>(file);
}

bool saveAllProjects() {
    ofstream file(PROJECT_FILE, ios::binary | ios::trunc);
    if (!file) {
        cout << "Error: Cannot open project file for saving.\n";
        return false;
    }

    for (int i = 0; i < projectCount; i++) {
        ProjectRecord record = projects[i].makeRecord();
        file.write(reinterpret_cast<char*>(&record), sizeof(record));
    }

    return static_cast<bool>(file);
}

void addPart() {
    if (partCount >= MAX) {
        cout << "Inventory is full!\n";
        return;
    }

    Part temporary;
    cin >> temporary;

    if (cin.fail()) {
        cout << "Invalid part details. Record was not added.\n";
        cin.clear();
        clearInputLine();
        return;
    }

    if (partIdExists(temporary.getId())) {
        cout << "Duplicate Part ID! Record was not added.\n";
        return;
    }

    PartRecord record = makeRecord(temporary);
    Part* newPart = createPart(record);

    if (newPart == nullptr) {
        cout << "Invalid category. Record was not added.\n";
        return;
    }

    parts[partCount++] = newPart;
    Part::totalPartsCount = partCount;

    if (saveAllParts())
        cout << "Part added and saved successfully!\n";
    else
        cout << "Part added in memory, but file saving failed.\n";
}

void viewParts() {
    cout << "\n========== ROBOTICS CLUB INVENTORY ==========\n";
    cout << "Total Parts: " << Part::totalPartsCount << '\n';

    if (partCount == 0) {
        cout << "Inventory is empty.\n";
        return;
    }

    for (int i = 0; i < partCount; i++) {
        parts[i]->display();
    }
}

void searchPart() {
    int id = readInt("Enter Part ID to search: ");

    for (int i = 0; i < partCount; i++) {
        if (parts[i]->getId() == id) {
            cout << "Part found:\n";
            cout << *parts[i] << '\n';
            return;
        }
    }

    cout << "Part not found!\n";
}

void updatePart() {
    int id = readInt("Enter Part ID to update: ");

    for (int i = 0; i < partCount; i++) {
        if (parts[i]->getId() == id) {
            cout << "\nCurrent record:\n";
            parts[i]->display();

            int newQty = readInt("Enter new quantity: ");
            if (newQty < 0) {
                cout << "Quantity cannot be negative. Update cancelled.\n";
                return;
            }

            char newLocation[20];
            cout << "Enter new location: ";
            cin.getline(newLocation, 20);

            if (strlen(newLocation) == 0) {
                cout << "Location cannot be empty. Update cancelled.\n";
                return;
            }

            cout << "Confirm update? (Y/N): ";
            char confirm;
            cin >> confirm;
            clearInputLine();

            if (confirm != 'Y' && confirm != 'y') {
                cout << "Update cancelled by user.\n";
                return;
            }

            int oldQty = parts[i]->getQuantity();
            char oldLocation[20];
            copyText(oldLocation, parts[i]->getLocation(), 20);

            parts[i]->update(newQty, newLocation);

            if (saveAllParts()) {
                cout << "Part updated successfully!\n";
            } else {
                parts[i]->update(oldQty, oldLocation);
                cout << "Save failed. Previous values restored in memory.\n";
            }
            return;
        }
    }

    cout << "Part not found. Nothing was updated.\n";
}

void deletePart() {
    int id = readInt("Enter Part ID to delete: ");

    for (int i = 0; i < partCount; i++) {
        if (parts[i]->getId() == id) {
            cout << "\nSelected record:\n";
            parts[i]->display();

            cout << "Are you sure you want to delete this part? (Y/N): ";
            char confirm;
            cin >> confirm;
            clearInputLine();

            if (confirm != 'Y' && confirm != 'y') {
                cout << "Delete cancelled. Record is unchanged.\n";
                return;
            }

            Part* removed = parts[i];

            for (int j = i; j < partCount - 1; j++)
                parts[j] = parts[j + 1];

            partCount--;
            Part::totalPartsCount = partCount;

            if (saveAllParts()) {
                delete removed;
                cout << "Part deleted successfully!\n";
            } else {
                for (int j = partCount; j > i; j--)
                    parts[j] = parts[j - 1];

                parts[i] = removed;
                partCount++;
                Part::totalPartsCount = partCount;
                cout << "Save failed. Delete was rolled back.\n";
            }
            return;
        }
    }

    cout << "Part not found. Nothing was deleted.\n";
}

void registerProject() {
    if (projectCount >= MAX) {
        cout << "Project list is full!\n";
        return;
    }

    int id = readInt("Project ID: ");
    if (id <= 0 || projectIdExists(id)) {
        cout << "Invalid or duplicate Project ID!\n";
        return;
    }

    char name[40], lead[30];

    cout << "Project Title: ";
    cin.getline(name, 40);

    cout << "Team Lead: ";
    cin.getline(lead, 30);

    if (strlen(name) == 0 || strlen(lead) == 0) {
        cout << "Project title and team lead cannot be empty.\n";
        return;
    }

    projects[projectCount++] = Project(id, name, lead);

    if (saveAllProjects())
        cout << "Project registered successfully!\n";
    else {
        projectCount--;
        cout << "Could not save project. Registration cancelled.\n";
    }
}

void viewProjects() {
    cout << "\n========== ROBOTICS CLUB BUILD LOG ==========\n";

    if (projectCount == 0) {
        cout << "No projects registered.\n";
        return;
    }

    for (int i = 0; i < projectCount; i++)
        projects[i].display();
}

void compareParts() {
    if (partCount < 2) {
        cout << "At least two parts are required for comparison.\n";
        return;
    }

    int firstId = readInt("Enter first Part ID: ");
    int secondId = readInt("Enter second Part ID: ");

    Part* first = nullptr;
    Part* second = nullptr;

    for (int i = 0; i < partCount; i++) {
        if (parts[i]->getId() == firstId)
            first = parts[i];
        if (parts[i]->getId() == secondId)
            second = parts[i];
    }

    if (first == nullptr || second == nullptr) {
        cout << "One or both Part IDs were not found.\n";
        return;
    }

    cout << "\nOperator == : ";
    if (*first == *second)
        cout << "Both objects have the same Part ID.\n";
    else
        cout << "The Part IDs are different.\n";

    cout << "Operator < : ";
    if (*first < *second)
        cout << "First part has a smaller quantity.\n";
    else
        cout << "First part does not have a smaller quantity.\n";

    cout << "Operator + : Combined quantity = "
         << (*first + *second) << '\n';

    // Type conversion: object converted to int (its quantity).
    int convertedQuantity = static_cast<int>(*first);
    cout << "Type conversion: First part quantity as int = "
         << convertedQuantity << '\n';
}

void showAudit() {
    int id = readInt("Enter Part ID for audit: ");

    for (int i = 0; i < partCount; i++) {
        if (parts[i]->getId() == id) {
            cout << "[AUDIT] ID: " << parts[i]->getId()
                 << " | Name: " << parts[i]->getName()
                 << " | Location: " << parts[i]->getLocation()
                 << " | Quantity: " << parts[i]->getQuantity() << '\n';
            return;
        }
    }

    cout << "Part not found!\n";
}

void cleanup() {
    for (int i = 0; i < partCount; i++) {
        delete parts[i];
        parts[i] = nullptr;
    }
    partCount = 0;
}

int main() {
    loadParts();
    loadProjects();

    int choice;

    do {
        cout << "======= ROBOTICS CLUB PARTS AND BUILD LOG\n ========";
        cout << "1. Add Part\n";
        cout << "2. View Inventory\n";
        cout << "3. Register Build Project\n";
        cout << "4. View Build Projects\n";
        cout << "5. Audit Part\n";
        cout << "6. Search Part\n";
        cout << "7. Update Part (with confirmation)\n";
        cout << "8. Delete Part (with confirmation)\n";
        cout << "9. Compare Parts (operator overloading)\n";
        cout << "10. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addPart();
                break;
            case 2:
                viewParts();
                break;
            case 3:
                registerProject();
                break;
            case 4:
                viewProjects();
                break;
            case 5:
                showAudit();
                break;
            case 6:
                searchPart();
                break;
            case 7:
                updatePart();
                break;
            case 8:
                deletePart();
                break;
            case 9:
                compareParts();
                break;
            case 10:
                cout << "Exiting Robotics Club System...\n";
                break;
            default:
                cout << "Invalid menu choice. Please try again.\n";
        }

    } while (choice != 10);

    cleanup();
    cout << "==All dynamically allocated memory released.\n==";
    return 0;
}
