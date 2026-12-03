#include "Modul2.h"
#include <iostream>
#include <limits>

using namespace std;

// STACK

Stack::Node::Node(const string& desc) {
    description = desc;
    next = nullptr;
}

Stack::Stack() {
    topNode = nullptr;
}

Stack::~Stack() {
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}

bool Stack::IsEmpty() const {
    return topNode == nullptr;
}

void Stack::Push(const string& description) {
    Node* newNode = new Node(description);

    newNode->next = topNode;
    topNode = newNode;

    cout << "Islem kaydi eklendi.\n";
}

void Stack::Pop() {
    if (IsEmpty()) {
        cout << "Islem gecmisi bos.\n";
        return;
    }

    Node* temp = topNode;
    topNode = topNode->next;

    delete temp;

    cout << "Son islem silindi.\n";
}

void Stack::Peek() const {
    if (IsEmpty()) {
        cout << "Islem gecmisi bos.\n";
    }
    else {
        cout << "Son islem: " << topNode->description << endl;
    }
}

bool Stack::Top(string& description) const {
    if (IsEmpty()) {
        return false;
    }

    description = topNode->description;
    return true;
}

void Stack::Display() const {
    if (IsEmpty()) {
        cout << "Islem gecmisi bos.\n";
        return;
    }

    Node* current = topNode;

    cout << "\n--- ISLEM GECMISI ---\n";

    while (current != nullptr) {
        cout << current->description << endl;
        current = current->next;
    }
}


// QUEUE

Queue::Node::Node(int number, const string& name, const string& book) {
    studentNumber = number;
    fullName = name;
    requestedBook = book;
    next = nullptr;
}

Queue::Queue() {
    frontNode = nullptr;
    rearNode = nullptr;
}

Queue::~Queue() {
    while (frontNode != nullptr) {
        Node* temp = frontNode;
        frontNode = frontNode->next;
        delete temp;
    }

    rearNode = nullptr;
}

bool Queue::IsEmpty() const {
    return frontNode == nullptr;
}

void Queue::Enqueue(int number, const string& name, const string& book) {
    if (number <= 0 || name.empty() || book.empty()) {
        cout << "Hatali ogrenci bilgileri.\n";
        return;
    }

    Node* newNode = new Node(number, name, book);

    if (IsEmpty()) {
        frontNode = newNode;
        rearNode = newNode;
    }
    else {
        rearNode->next = newNode;
        rearNode = newNode;
    }

    cout << "Ogrenci bekleme listesine eklendi.\n";
}

void Queue::Dequeue() {
    if (IsEmpty()) {
        cout << "Bekleme listesi bos.\n";
        return;
    }

    Node* temp = frontNode;

    cout << "Listeden cikarilan ogrenci: " << temp->fullName << endl;

    frontNode = frontNode->next;

    delete temp;

    if (frontNode == nullptr) {
        rearNode = nullptr;
    }
}

void Queue::Display() const {
    if (IsEmpty()) {
        cout << "Bekleme listesi bos.\n";
        return;
    }

    Node* current = frontNode;

    cout << "\n--- BEKLEYEN OGRENCILER ---\n";

    while (current != nullptr) {
        cout << "\nOgrenci No: " << current->studentNumber << endl;
        cout << "Ad Soyad: " << current->fullName << endl;
        cout << "Istenen Kitap: " << current->requestedBook << endl;

        current = current->next;
    }
}


// GIRIS KONTROLU

int ReadInteger() {
    int number;

    while (!(cin >> number)) {
        cout << "Hatali giris! Tekrar giriniz: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return number;
}


// MODUL 2 MENU

void Modul2Menu() {
    Stack stack;
    Queue queue;

    int choice;

    do {
        cout << "\n================================\n";
        cout << "   KAMPUS KUTUPHANESI OTOMASYONU\n";
        cout << "================================\n";

        cout << "\n1. Yeni islem kaydi olustur\n";
        cout << "2. Son islem kaydini sil\n";
        cout << "3. Son islemi goruntule\n";
        cout << "4. Islem gecmisini listele\n";

        cout << "\n5. Bekleme listesine ogrenci ekle\n";
        cout << "6. Siradaki ogrenciyi cikar\n";
        cout << "7. Bekleyen ogrencileri listele\n";

        cout << "\n0. Ana menuye don\n";

        cout << "\nSeciminiz: ";
        choice = ReadInteger();

        switch (choice) {

        case 1: {
            string description;

            cout << "Islem aciklamasi: ";
            getline(cin, description);

            if (description.empty()) {
                cout << "Aciklama bos olamaz.\n";
            }
            else {
                stack.Push(description);
            }

            break;
        }

        case 2:
            stack.Pop();
            break;

        case 3:
            stack.Peek();
            break;

        case 4:
            stack.Display();
            break;

        case 5: {
            int number;
            string name;
            string book;

            cout << "Ogrenci numarasi: ";
            number = ReadInteger();

            cout << "Ad soyad: ";
            getline(cin, name);

            cout << "Istenen kitap: ";
            getline(cin, book);

            queue.Enqueue(number, name, book);
            break;
        }

        case 6:
            queue.Dequeue();
            break;

        case 7:
            queue.Display();
            break;

        case 0:
            cout << "Ana menuye donuluyor...\n";
            break;

        default:
            cout << "Gecersiz secim!\n";
        }

    } while (choice != 0);
}