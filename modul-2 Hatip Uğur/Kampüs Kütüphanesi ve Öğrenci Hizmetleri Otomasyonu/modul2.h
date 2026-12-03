#ifndef MODUL2_H
#define MODUL2_H


#include <string>

// Stack veri yapisi
class Stack {
private:
    struct Node {
        std::string description;
        Node* next;

        Node(const std::string& desc);
    };

    Node* topNode;

public:
    Stack();
    ~Stack();

    void Push(const std::string& description);
    void Pop();
    void Peek() const;
    bool Top(std::string& description) const;
    void Display() const;
    bool IsEmpty() const;
};

// Queue veri yapisi
class Queue {
private:
    struct Node {
        int studentNumber;
        std::string fullName;
        std::string requestedBook;
        Node* next;

        Node(int number, const std::string& name,
            const std::string& book);
    };

    Node* frontNode;
    Node* rearNode;

public:
    Queue();
    ~Queue();

    void Enqueue(int number, const std::string& name,
        const std::string& book);
    void Dequeue();
    void Display() const;
    bool IsEmpty() const;
};

// Modul 2 ana menu fonksiyonu
void Modul2Menu();

#endif