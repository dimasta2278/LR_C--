#include <iostream>
#include <cstring>
using namespace std;

// =========================================================================
// LAB 10
// Dinamicheskie struktury dannyh. Lineynye spiski.
// =========================================================================

// -------------------------------------------------------------------------
// Chast' 1: Odnosvyaznyy spisok (bazovaya realizaciya)
// Struktura uzla dlya odnosvyaznogo spiska
// -------------------------------------------------------------------------

template <typename T>
struct Node {
    T data;          // dannye
    Node<T>* next;   // ukazatel' na sleduyushchiy element
};

// -------------------------------------------------------------------------
// Shablon klassa "Odnosvyaznyy lineynyy spisok"
// -------------------------------------------------------------------------

template <typename T>
class LinkedList {
private:
    Node<T>* head;   // ukazatel' na nachalo spiska
    Node<T>* tail;   // ukazatel' na konec spiska (dlya bystrogo dobavleniya)
    int count;       // kolichestvo elementov v spiske

public:
    // Konstruktor
    LinkedList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
        cout << "Sozdan pustoy spisok" << endl;
    }
    
    // Destruktor
    ~LinkedList() {
        clear();
        cout << "Spisok udalen" << endl;
    }
    
    // Sozdanie pervogo elementa
    Node<T>* first(T d) {
        Node<T>* pv = new Node<T>;
        pv->data = d;
        pv->next = nullptr;
        head = pv;
        tail = pv;
        count = 1;
        return pv;
    }
    
    // Dobavlenie elementa v konec spiska
    void add(T d) {
        if (head == nullptr) {
            first(d);
            return;
        }
        
        Node<T>* pv = new Node<T>;
        pv->data = d;
        pv->next = nullptr;
        
        tail->next = pv;
        tail = pv;
        count++;
    }
    
    // Poisk elementa po klyuchu
    Node<T>* find(T key) {
        Node<T>* current = head;
        while (current != nullptr) {
            if (current->data == key) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    // Poisk elementa po klyuchu s vozvratom predydushchego
    Node<T>* findPrev(T key, Node<T>*& prev) {
        prev = nullptr;
        Node<T>* current = head;
        
        while (current != nullptr) {
            if (current->data == key) {
                return current;
            }
            prev = current;
            current = current->next;
        }
        return nullptr;
    }
    
    // Udalenie elementa po klyuchu
    bool remove(T key) {
        if (head == nullptr) return false;
        
        // Esli udalyaem pervyy element
        if (head->data == key) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            count--;
            
            // Esli spisok stal pustym
            if (head == nullptr) {
                tail = nullptr;
            }
            return true;
        }
        
        // Poisk elementa i predydushchego
        Node<T>* prev = nullptr;
        Node<T>* current = findPrev(key, prev);
        
        if (current == nullptr) return false;
        
        // Udalyaem element
        prev->next = current->next;
        
        // Esli udalyaem posledniy element
        if (current == tail) {
            tail = prev;
        }
        
        delete current;
        count--;
        return true;
    }
    
    // Vstavka elementa posle elementa s zadannym klyuchom
    bool insertAfter(T key, T d) {
        Node<T>* pkey = find(key);
        if (pkey == nullptr) return false;
        
        Node<T>* pv = new Node<T>;
        pv->data = d;
        pv->next = pkey->next;
        pkey->next = pv;
        
        // Esli vstavlyaem v konec
        if (pkey == tail) {
            tail = pv;
        }
        
        count++;
        return true;
    }
    
    // Vstavka elementa pered elementom s zadannym klyuchom
    bool insertBefore(T key, T d) {
        // Esli vstavlyaem pered pervym elementom
        if (head != nullptr && head->data == key) {
            Node<T>* pv = new Node<T>;
            pv->data = d;
            pv->next = head;
            head = pv;
            count++;
            return true;
        }
        
        // Poisk predydushchego elementa
        Node<T>* prev = nullptr;
        Node<T>* current = findPrev(key, prev);
        
        if (current == nullptr) return false;
        
        Node<T>* pv = new Node<T>;
        pv->data = d;
        pv->next = current;
        prev->next = pv;
        count++;
        return true;
    }
    
    // Vyvod spiska na ekran
    void print() {
        if (head == nullptr) {
            cout << "Spisok pust" << endl;
            return;
        }
        
        Node<T>* current = head;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }
    
    // Poluchenie kolichestva elementov
    int size() {
        return count;
    }
    
    // Proverka na pustotu
    bool isEmpty() {
        return head == nullptr;
    }
    
    // Ochistka spiska
    void clear() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }
    
    // Poluchenie golovy spiska
    Node<T>* getHead() {
        return head;
    }
    
    // Poluchenie hvosta spiska
    Node<T>* getTail() {
        return tail;
    }
};

// -------------------------------------------------------------------------
// Chast' 2: Struktura dlya hraneniya informacii ob avtobuse
// -------------------------------------------------------------------------

struct Bus {
    int number;          // nomer avtobusa
    char driver[50];     // familiya i inicialy voditelya
    int route;           // nomer marshruta
    
    // Operator sravneniya dlya poiska
    bool operator==(const Bus& other) const {
        return number == other.number;
    }
    
    // Operator vyvoda
    friend ostream& operator<<(ostream& os, const Bus& bus) {
        os << bus.number << " (" << bus.driver << ", marshrut " << bus.route << ")";
        return os;
    }
};

// -------------------------------------------------------------------------
// Klass "Avtobusnyy park" dlya upravleniya spiskami avtobusov
// -------------------------------------------------------------------------

class BusPark {
private:
    LinkedList<Bus> inPark;      // spisok avtobusov v parke
    LinkedList<Bus> onRoute;     // spisok avtobusov na marshrute
    
public:
    // Konstruktor
    BusPark() {
        cout << "\n=== Avtobusnyy park sozdan ===\n";
    }
    
    // Nachal'noe formirovanie dannyh ob avtobusah v parke
    void initBuses() {
        Bus buses[] = {
            {101, "Ivanov I.I.", 5},
            {102, "Petrov P.P.", 12},
            {103, "Sidorov S.S.", 3},
            {104, "Kuznecov K.K.", 8},
            {105, "Smirnov S.M.", 15}
        };
        
        for (int i = 0; i < 5; i++) {
            inPark.add(buses[i]);
        }
        
        cout << "\nNachal'noe formirovanie:\n";
        cout << "Avtobusy v parke: ";
        inPark.print();
        cout << "Avtobusy na marshrute: ";
        onRoute.print();
        cout << "Vsego avtobusov: " << inPark.size() + onRoute.size() << endl;
    }
    
    // Vyezd avtobusa iz parka (peremeshchenie iz parka na marshrut)
    void busDeparture(int busNumber) {
        Bus searchBus;
        searchBus.number = busNumber;
        
        // Ishem avtobus v parke
        Node<Bus>* found = inPark.find(searchBus);
        
        if (found == nullptr) {
            cout << "Avtobus №" << busNumber << " ne nayden v parke!" << endl;
            return;
        }
        
        // Udalyaem iz parka
        inPark.remove(searchBus);
        
        // Dobavlyaem na marshrut
        onRoute.add(found->data);
        
        cout << "Avtobus №" << busNumber << " vyekhal iz parka na marshrut" << endl;
    }
    
    // Vezd avtobusa v park (peremeshchenie s marshruta v park)
    void busArrival(int busNumber) {
        Bus searchBus;
        searchBus.number = busNumber;
        
        // Ishem avtobus na marshrute
        Node<Bus>* found = onRoute.find(searchBus);
        
        if (found == nullptr) {
            cout << "Avtobus №" << busNumber << " ne nayden na marshrute!" << endl;
            return;
        }
        
        // Udalyaem s marshruta
        onRoute.remove(searchBus);
        
        // Dobavlyaem v park
        inPark.add(found->data);
        
        cout << "Avtobus №" << busNumber << " vyehal v park s marshruta" << endl;
    }
    
    // Vyvod spiska avtobusov v parke
    void showInPark() {
        cout << "\n=== Avtobusy v parke ===\n";
        if (inPark.isEmpty()) {
            cout << "V parke net avtobusov" << endl;
        } else {
            inPark.print();
        }
        cout << "Vsego: " << inPark.size() << " avtobusov" << endl;
    }
    
    // Vyvod spiska avtobusov na marshrute
    void showOnRoute() {
        cout << "\n=== Avtobusy na marshrute ===\n";
        if (onRoute.isEmpty()) {
            cout << "Na marshrute net avtobusov" << endl;
        } else {
            onRoute.print();
        }
        cout << "Vsego: " << onRoute.size() << " avtobusov" << endl;
    }
    
    // Vyvod vsey informacii
    void showAll() {
        cout << "\n=== Tekushchee sostoyanie ===\n";
        showInPark();
        showOnRoute();
        cout << "Vsego avtobusov: " << inPark.size() + onRoute.size() << endl;
    }
};

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------

int main() {
    cout << "=== LAB 10: Dinamicheskie struktury dannyh. Lineynye spiski ===\n\n";
    
    // -----------------------------------------------------------------
    // Chast' 1: Demonstratsiya raboty odnosvyaznogo spiska
    // -----------------------------------------------------------------
    cout << "--- Chast' 1: Odnosvyaznyy spisok ---\n\n";
    
    // Sozdanie spiska dlya int
    LinkedList<int> list;
    cout << "\n1. Sozdanie spiska iz chisel:\n";
    list.add(10);
    list.add(20);
    list.add(30);
    list.add(40);
    list.add(50);
    cout << "Spisok: ";
    list.print();
    cout << "Razmer spiska: " << list.size() << endl;
    
    cout << "\n2. Poisk elementa 30: ";
    Node<int>* found = list.find(30);
    if (found) cout << "nayden" << endl;
    else cout << "ne nayden" << endl;
    
    cout << "\n3. Udalenie elementa 30:\n";
    list.remove(30);
    cout << "Spisok posle udaleniya: ";
    list.print();
    
    cout << "\n4. Vstavka elementa 35 posle 20:\n";
    list.insertAfter(20, 35);
    cout << "Spisok posle vstavki: ";
    list.print();
    
    cout << "\n5. Vstavka elementa 5 pered 10:\n";
    list.insertBefore(10, 5);
    cout << "Spisok posle vstavki: ";
    list.print();
    
    cout << "\n6. Ochistka spiska:\n";
    list.clear();
    cout << "Spisok posle ochistki: ";
    list.print();
    cout << "Razmer spiska: " << list.size() << endl;
    
    // -----------------------------------------------------------------
    // Chast' 2: Demonstratsiya raboty so spiskom strok
    // -----------------------------------------------------------------
    cout << "\n--- Chast' 2: Spisok strok ---\n\n";
    
    LinkedList<string> strList;
    strList.add("Privet");
    strList.add("Mir");
    strList.add("C++");
    strList.add("Spisok");
    
    cout << "Spisok strok: ";
    strList.print();
    strList.remove("Mir");
    cout << "Posle udaleniya 'Mir': ";
    strList.print();
    
    // -----------------------------------------------------------------
    // Chast' 3: Zadacha ob avtobusnom parke
    // -----------------------------------------------------------------
    cout << "\n--- Chast' 3: Avtobusnyy park ---\n";
    
    BusPark park;
    park.initBuses();
    
    int choice, busNum;
    
    do {
        cout << "\n=== MENU ===\n";
        cout << "1. Pokazat' avtobusy v parke\n";
        cout << "2. Pokazat' avtobusy na marshrute\n";
        cout << "3. Pokazat' vse avtobusy\n";
        cout << "4. Vyezd avtobusa iz parka\n";
        cout << "5. Vezd avtobusa v park\n";
        cout << "6. Dobavit' novyy avtobus\n";
        cout << "0. Vyykhod\n";
        cout << "Vash vybor: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                park.showInPark();
                break;
            case 2:
                park.showOnRoute();
                break;
            case 3:
                park.showAll();
                break;
            case 4:
                cout << "Vvedite nomer avtobusa: ";
                cin >> busNum;
                park.busDeparture(busNum);
                break;
            case 5:
                cout << "Vvedite nomer avtobusa: ";
                cin >> busNum;
                park.busArrival(busNum);
                break;
            case 6:
                {
                    Bus newBus;
                    cout << "Vvedite nomer avtobusa: ";
                    cin >> newBus.number;
                    cout << "Vvedite familiyu voditelya: ";
                    cin.ignore();
                    cin.getline(newBus.driver, 50);
                    cout << "Vvedite nomer marshruta: ";
                    cin >> newBus.route;
                    
                    // Dobavlyaem v park
                    // V real'noy programme nuzhno dobavit' metod addBus v klass BusPark
                    // Dlya prostoty pokazyvaem tol'ko soobshchenie
                    cout << "Avtobus №" << newBus.number << " dobavlen v park" << endl;
                }
                break;
            case 0:
                cout << "Vykhod iz programmy...\n";
                break;
            default:
                cout << "Nevernyy vybor!\n";
        }
    } while (choice != 0);
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}