#include <iostream>
#include <string>
#include <typeinfo>
#include <exception>
using namespace std;

// ====================== Шаблон узла ======================
template<typename T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(T data) : data(data), next(nullptr) {}
    ~Node() { delete data; }
};

// ====================== Интерфейсы ======================
class IDiscount {
public:
    virtual bool hasDiscount() const = 0;
    virtual int getDiscountPercent() const = 0;
    virtual ~IDiscount() {}
};

class ILoggable {
public:
    virtual void log() const = 0;
    virtual ~ILoggable() {}
};

// ====================== Исключение ======================
class ClientNotFoundException : public exception {
    const char* what() const throw() override {
        return "Клиент не найден!";
    }
};

// ====================== Тур ======================
template<typename T>
class Tour {
private:
    string name;
    T price;
    int days;
public:
    Tour() : name(""), price(0), days(0) {}
    Tour(string name, T price, int days) : name(name), price(price), days(days) {}

    void display() const {
        cout << "Название тура: " << name << ", Стоимость: " << price << ", Дней: " << days << endl;
    }

    T getPrice() const { return price; }
    string getName() const { return name; }
    int getDays() const { return days; }
};

// ====================== Персона ======================
class Person {
protected:
    string name;
    string passport;
public:
    Person() : name(""), passport("") {}
    Person(string n, string p) : name(n), passport(p) {}

    virtual void printInfo() const {
        cout << "Имя: " << name << ", Паспорт: " << passport << endl;
    }

    virtual ~Person() {}
};

// ====================== Клиент ======================
class Client : public Person, public IDiscount, public ILoggable {
protected:
    bool discount;
    int discountPercent;
public:
    Client() : Person(), discount(false), discountPercent(0) {}
    Client(string n, string p, bool d, int dp) : Person(n, p), discount(d), discountPercent(dp) {}

    bool hasDiscount() const override { return discount; }
    int getDiscountPercent() const override { return discount ? discountPercent : 0; }

    void printInfo() const override {
        Person::printInfo();
        cout << "Тип: Обычный клиент\n";
        cout << "Скидка: " << (discount ? "Да, " + to_string(discountPercent) + "%" : "Нет") << endl;
    }

    void log() const override {
        cout << "Лог: обычный клиент " << name << endl;
    }

    friend ostream& operator<<(ostream& os, const Client& c) {
        os << c.name << " (Паспорт: " << c.passport << ", Скидка: " << (c.discount ? to_string(c.discountPercent) + "%" : "Нет") << ")";
        return os;
    }

    friend class Agency;
};

// ====================== VIP-клиент ======================
class VIPClient : public Client {
public:
    VIPClient(string n, string p, bool d, int dp) : Client(n, p, d, dp) {}

    void printInfo() const override {
        Person::printInfo();
        cout << "Тип: VIP клиент\n";
        cout << "Скидка: " << (discount ? "Да, " + to_string(discountPercent) + "%" : "Нет") << endl;
    }

    void log() const override {
        cout << "Лог: VIP клиент " << name << endl;
    }
};

// ====================== Финансы ======================
class Finance {
public:
    static double applyDiscount(double price, int percent) {
        return price - (price * percent / 100.0);
    }
};

// ====================== Агентство ======================
class Agency {
private:
    Node<Client*>* head;
    int clientCount;
    Tour<double> tours[3];

public:
    Agency() : head(nullptr), clientCount(0) {
        tours[0] = Tour<double>("Париж", 50000, 5);
        tours[1] = Tour<double>("Рим", 45000, 4);
        tours[2] = Tour<double>("Берлин", 40000, 3);
    }

    // Конструктор копирования
    Agency(const Agency& other) : head(nullptr), clientCount(other.clientCount) {
        // Копируем туры
        for (int i = 0; i < 3; ++i) {
            tours[i] = other.tours[i];
        }
        // Копируем список клиентов
        if (other.head) {
            head = new Node<Client*>(new Client(*other.head->data));
            Node<Client*>* current = head;
            Node<Client*>* otherCurrent = other.head->next;

            while (otherCurrent) {
                current->next = new Node<Client*>(new Client(*otherCurrent->data));
                current = current->next;
                otherCurrent = otherCurrent->next;
            }
        }
    }

    void addClient() {
        if (clientCount >= 100) return;

        string name, passport;
        char d;
        int discount = 0;
        int type;
        cout << "Введите имя клиента: ";
        cin.ignore(); getline(cin, name);
        cout << "Введите паспортные данные: "; getline(cin, passport);
        cout << "Есть ли скидка (y/n)? "; cin >> d;
        bool hasDiscount = (d == 'y' || d == 'Y');
        if (hasDiscount) {
            cout << "Введите процент скидки: "; cin >> discount;
        }
        cout << "Тип клиента (1 - обычный, 2 - VIP): "; cin >> type;

        Client* newClient = (type == 2)
            ? static_cast<Client*>(new VIPClient(name, passport, hasDiscount, discount))
            : static_cast<Client*>(new Client(name, passport, hasDiscount, discount));

        Node<Client*>* newNode = new Node<Client*>(newClient);
        if (!head) {
            head = newNode;
        } else {
            Node<Client*>* current = head;
            while (current->next) current = current->next;
            current->next = newNode;
        }

        clientCount++;
        cout << "Клиент добавлен.\n";
    }

    void deleteClient() {
        if (clientCount == 0) {
            cout << "Клиенты не найдены.\n";
            return;
        }

        string passport;
        cout << "Введите паспорт клиента для удаления: ";
        cin.ignore(); getline(cin, passport);

        Node<Client*>* prev = nullptr;
        Node<Client*>* current = head;

        while (current) {
            if (current->data->passport == passport) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    head = current->next;
                }
                delete current;
                clientCount--;
                cout << "Клиент удалён.\n";
                return;
            }
            prev = current;
            current = current->next;
        }

        throw ClientNotFoundException();
    }

    void checkDiscount() {
        if (clientCount == 0) {
            cout << "Клиенты не найдены.\n";
            return;
        }

        string passport;
        cout << "Введите паспорт клиента: ";
        cin.ignore(); getline(cin, passport);

        Node<Client*>* current = head;
        while (current) {
            if (current->data->passport == passport) {
                current->data->printInfo();
                cout << "Тип (RTTI): " << typeid(*current->data).name() << endl;
                current->data->log();
                return;
            }
            current = current->next;
        }

        throw ClientNotFoundException();
    }

    void bookTour() {
        if (clientCount == 0) {
            cout << "Клиенты не найдены.\n";
            return;
        }

        string passport;
        cout << "Введите паспорт клиента: ";
        cin.ignore(); getline(cin, passport);

        Node<Client*>* current = head;
        Client* found = nullptr;
        while (current) {
            if (current->data->passport == passport) {
                found = current->data;
                break;
            }
            current = current->next;
        }

        if (!found) throw ClientNotFoundException();

        cout << "Доступные туры:\n";
        for (int i = 0; i < 3; ++i) {
            cout << i + 1 << ". ";
            tours[i].display();
        }

        int choice;
        cout << "Выберите тур (1-3): ";
        cin >> choice;

        if (choice < 1 || choice > 3) {
            cout << "Неверный выбор.\n";
            return;
        }
        double price = tours[choice - 1].getPrice();
        if (found->hasDiscount()) {
            double finalPrice = Finance::applyDiscount(price, found->getDiscountPercent());
            cout << "Стоимость с учетом скидки: " << finalPrice << " руб.\n";
        } else {
            cout << "Стоимость тура: " << price << " руб.\n";
        }
    }

    void listClients() const {
        if (clientCount == 0) {
            cout << "Клиенты не найдены.\n";
            return;
        }

        Node<Client*>* current = head;
        while (current) {
            current->data->printInfo();
            current = current->next;
        }
    }

    ~Agency() {
        Node<Client*>* current = head;
        while (current) {
            Node<Client*>* next = current->next;
            delete current;
            current = next;
        }
    }
        Agency& operator=(const Agency& other) {
            // Защита от самоприсваивания (чтобы код не сломался при agency1 = agency1)
            if (this == &other) return *this; 

            // 1. Очищаем старую память
            Node<Client*>* current = head;
            while (current) {
                Node<Client*>* next = current->next;
                delete current;
                current = next;
            }
            head = nullptr;

            Node<Client*>* otherCurrent = other.head;
            Node<Client*>* tail = nullptr;
            while (otherCurrent) {
                Node<Client*>* newNode = new Node<Client*>(otherCurrent->data);
                if (!head) {
                    head = newNode;
                    tail = head;
                } else {
                    tail->next = newNode;
                    tail = newNode;
                }
                otherCurrent = otherCurrent->next;
            }

            // 3. Копируем массив туров 
            for (int i = 0; i < 3; ++i) {
                tours[i] = other.tours[i];
            }

            return *this;
        }
};

// ====================== main ======================
int main() {
    setlocale(LC_ALL, "Russian");
    Agency agency;
    int choice;

    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Добавить клиента\n";
        cout << "2. Удалить клиента\n";
        cout << "3. Проверить скидку клиента\n";
        cout << "4. Забронировать тур\n";
        cout << "5. Показать всех клиентов\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        try {
            switch (choice) {
                case 1: agency.addClient(); break;
                case 2: agency.deleteClient(); break;
                case 3: agency.checkDiscount(); break;
                case 4: agency.bookTour(); break;
                case 5: agency.listClients(); break;
                case 0: cout << "Выход из программы.\n"; break;
                default: cout << "Неверный выбор.\n"; break;
            }
        } catch (exception& e) {
            cout << "Ошибка: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}
