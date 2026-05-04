#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

template <class T>
class Stack
{
    T* data;        //динамічний масив
    int capacity;   
    int topIndex;   

public:
    Stack(int size)
    {
        if (size <= 0)
            throw invalid_argument("Invalid size");

        capacity = size;
        data = new T[capacity];
        topIndex = -1;
    }

    Stack(const Stack& other)
    {
        capacity = other.capacity;
        topIndex = other.topIndex;

        data = new T[capacity];

        for (int i = 0; i <= topIndex; i++)
            data[i] = other.data[i];
    }

    ~Stack()
    {
        delete[] data;
    }

    Stack& operator=(const Stack& other)
    {
        if (this != &other)
        {
            delete[] data;

            capacity = other.capacity;
            topIndex = other.topIndex;

            data = new T[capacity];

            for (int i = 0; i <= topIndex; i++)
                data[i] = other.data[i];
        }
        return *this;
    }

    void push(const T& value)
    {
        if (topIndex >= capacity - 1)
            throw runtime_error("Stack overflow");

        data[++topIndex] = value;
    }

    T pop()
    {
        if (topIndex < 0)
            throw runtime_error("Stack underflow");

        return data[topIndex--];
    }

    T top() const
    {
        if (topIndex < 0)
            throw runtime_error("Stack is empty");

        return data[topIndex];
    }

    bool empty() const
    {
        return topIndex == -1;
    }

    int size() const
    {
        return topIndex + 1;
    }

    friend ostream& operator<<(ostream& os, const Stack<T>& s)
    {
        for (int i = s.topIndex; i >= 0; i--)
            os << s.data[i] << " ";
        os << endl;
        return os;
    }
};



int main()
{
    cout << "===== INT STACK =====\n";
    try
    {
        Stack<int> s(3);

        s.push(1);
        s.push(2);
        s.push(3);

        cout << "Stack: " << s;

        cout << "Pop: " << s.pop() << endl;
        cout << "After pop: " << s;

        // виклик винятку
        s.push(4);
        s.push(5);
    }
    catch (exception& e)
    {
        cout << "Exception: " << e.what() << endl;
    }

    cout << "\n===== DOUBLE STACK =====\n";
    try
    {
        Stack<double> s(2);

        s.push(1.1);
        s.push(2.2);

        cout << "Stack: " << s;

        cout << "Top: " << s.top() << endl;

        cout << "Pop: " << s.pop() << endl;
        cout << "Pop: " << s.pop() << endl;

        cout << "Pop: " << s.pop() << endl; // underflow
    }
    catch (exception& e)
    {
        cout << "Exception: " << e.what() << endl;
    }

    cout << "\n===== STRING STACK =====\n";
    try
    {
        Stack<string> s(2);

        s.push("hello");
        s.push("world");

        cout << "Stack: " << s;

        Stack<string> copy = s; 
        cout << "Copy: " << copy;
    }
    catch (exception& e)
    {
        cout << "Exception: " << e.what() << endl;
    }

    return 0;
}