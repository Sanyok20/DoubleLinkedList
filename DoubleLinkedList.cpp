#include <iostream>
using namespace std;

template <typename T_list>
class List
{
    struct Node
    {
        Node* prev;
        T_list value;
        Node* next;
        Node(Node* prev, T_list value, Node* next) : prev(prev), value(value), next(next) {};
    };
private:
    Node* head;
    Node* tail;
public:
    List()
    {
        head = tail = nullptr;
    }
    void AddToHead(T_list value)
    {
        Node* newNode = new Node(nullptr, value, head);
        if (head == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            head->prev = newNode;
            head = newNode;
        }
    }
    void DeleteFromHead()
    {
        if (head == nullptr)
            return;
        if (head->next == nullptr)
        {
            delete head;
            head = tail = nullptr;
        }
        else
        {
            head = head->next;
            delete head->prev;
            head->prev = nullptr;
        }
    }
    void PrintList()
    {
        for (Node* i = head; i != nullptr; i = i->next)
        {
            cout << i->value << " ";
        }
        /*Node* current = head;
        while (current != nullptr)
        {
            cout << current->value << " ";
            current = current->next;
        }*/
        cout << endl;
    }
    ~List()
    {
        Node* current = nullptr;
        while (head != nullptr)
        {
            current = head;
            head = head->next;
            delete current;
        }
    }
    void AddToTail(T_list value)
    {
        Node* newNode = new Node(tail, value, nullptr);
        if (head == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }
    T_list getElement(int pos)const
    {
        Node* current = head;
        int i = 1;
        while (current != nullptr)
        {
            if (pos == i)
                return current->value;
            current = current->next;
            i++;
        }
        return T_list();
    }
    T_list operator[](int pos)const
    {
        Node* current = head;
        int i = 1;
        while (current != nullptr)
        {
            if (pos == i)
                return current->value;
            current = current->next;
            i++;
        }
        return T_list();
    }
    void DeleteFromTail()
    {
        if (head == nullptr)
            return;
        if (head->next == nullptr)
        {
            delete head;
            head = tail = nullptr;
        }
        else
        {
            tail = tail->prev;
            delete tail->next;
            tail->next = nullptr;
        }
    }
    void DeleteByPosition(int pos)
    {
        if (head == nullptr || pos <= 0)
            return;

        if (pos == 1)
        {
            DeleteFromHead();
            return;
        }

        Node* current = head;
        int i = 1;

        while (current != nullptr && i < pos)
        {
            current = current->next;
            i++;
        }

        if (current == nullptr)
            return;

        if (current == tail)
        {
            DeleteFromTail();
            return;
        }

        current->prev->next = current->next;
        current->next->prev = current->prev;
        delete current;
    }
    void AddByPosition(T_list value, int pos)
    {
        if (pos <= 1)
        {
            AddToHead(value);
            return;
        }

        Node* current = head;
        int i = 1;

        while (current != nullptr && i < pos - 1)
        {
            current = current->next;
            i++;
        }

        if (current == nullptr || current == tail)
        {
            AddToTail(value);
            return;
        }

        Node* newNode = new Node(current, value, current->next);
        current->next->prev = newNode;
        current->next = newNode;
    }
};

struct Point
{
    int x;
    int y;

    Point(int x = 0, int y = 0)
    {
        this->x = x;
        this->y = y;
    }

    friend ostream& operator << (ostream& out, const Point& p)
    {
        out << "X - " << p.x << ", " << "Y - " << p.y << endl;
        return out;
    }
};

struct Vagon
{
    int number;
    int seats;
    int passengers;

    Vagon(int number = 0, int seats = 0, int passengers = 0)
    {
        this->number = number;
        this->seats = seats;
        this->passengers = passengers;
    }

    friend ostream& operator<<(ostream& out, const Vagon& v)
    {
        out << "Vagon number : " << v.number << endl
            << "Seats : " << v.seats << endl
            << "Passengers : " << v.passengers << endl;
        return out;
    }
};

class Vector
{
    List<Point> l;
    int size;
public:
    Vector()
    {
        size = 0;
    }
    void AddPointToHead(Point p)
    {
        l.AddToHead(p);
        size++;
    }
    void AddPointToTail(Point p)
    {
        l.AddToTail(p);
        size++;
    }
    void DeleteFromHead()
    {
        l.DeleteFromHead();
        if (size > 0)
            size--;
    }
    void DeleteFromTail()
    {
        l.DeleteFromTail();
        if (size > 0)
            size--;
    }
    void Print()
    {
        l.PrintList();
    }
};

class Train
{
private:
    string model;
    int countVagons;
    List<Vagon> vagons;
public:
    Train()
    {
        model = "no model";
        countVagons = 0;
    }
    Train(string model)
    {
        this->model = model;
        countVagons = 0;
    }
    Train(const Train& other)
    {
        model = other.model;
        countVagons = other.countVagons;

        for (int i = 1; i <= countVagons; i++)
        {
            vagons.AddToTail(other.vagons[i]);
        }
    }
    void AddVagonToHead(Vagon v)
    {
        vagons.AddToHead(v);
        countVagons++;
    }

    void AddVagonToTail(Vagon v)
    {
        vagons.AddToTail(v);
        countVagons++;
    }

    void DeleteFromHead()
    {
        vagons.DeleteFromHead();
        if (countVagons > 0)
            countVagons--;
    }

    void DeleteFromTail()
    {
        vagons.DeleteFromTail();
        if (countVagons > 0)
            countVagons--;
    }

    void Show()
    {
        cout << "Train model: " << model << endl;
        cout << "Count of vagons: " << countVagons << endl;
        vagons.PrintList();
    }
};


int main()
{
    Train t("Lokomotyv");
    t.AddVagonToTail(Vagon(1, 50, 45));
    t.AddVagonToTail(Vagon(2, 60, 50));
    t.AddVagonToHead(Vagon(0, 40, 35));
    cout << "After first changes : \n";
    t.Show();
    t.DeleteFromHead();
    cout << "After last changes : \n";
    t.Show();
}

