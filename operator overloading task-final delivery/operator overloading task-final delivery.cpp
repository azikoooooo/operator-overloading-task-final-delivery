#include <iostream>
using namespace std;

class Time {
private:
    unsigned short h;
    unsigned short m;
    unsigned short s;
public:
    Time() {
        h = m = s = 0;
    }

    bool operator!() const {
        return h == 0 && m == 0 && s == 0;
    }
};

class Vector {
private:
    int* arr;
    size_t size1;
    size_t cap;

public:
    Vector() {
        cap = 15;
        size1 = 0;
        arr = new int[cap];
    }

    Vector(size_t c) {
        cap = c;
        size1 = 0;
        arr = new int[cap];
    }

    ~Vector() {
        delete[] arr;
    }

    void print() const {
        for (size_t i = 0; i < size1; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    int& operator[](size_t index) {
        if (index >= size1) {
            cout << "error\n";
            exit(0);
        }
        return arr[index];
    }

    int& operator()(size_t index) {
        return arr[index];
    }

    Vector& push_back(int val) {
        if (size1 >= cap) {
            cap *= 2;
            int* temp = new int[cap];

            for (size_t i = 0; i < size1; i++)
                temp[i] = arr[i];

            delete[] arr;
            arr = temp;
        }

        arr[size1++] = val;
        return *this;
    }

    Vector& push_front(int val) {
        if (size1 >= cap) {
            cap *= 2;
            int* temp = new int[cap];

            for (size_t i = 0; i < size1; i++)
                temp[i + 1] = arr[i];

            delete[] arr;
            arr = temp;
        }
        else {
            for (int i = size1; i > 0; i--)
                arr[i] = arr[i - 1];
        }

        arr[0] = val;
        size1++;
        return *this;
    }

    Vector& pop_back() {
        if (size1 > 0) size1--;
        return *this;
    }

    Vector& pop_front() {
        for (size_t i = 0; i < size1 - 1; i++)
            arr[i] = arr[i + 1];

        if (size1 > 0) size1--;
        return *this;
    }

    Vector operator+(const Vector& v) {
        Vector res(size1 + v.size1);

        for (size_t i = 0; i < size1; i++)
            res.push_back(arr[i]);

        for (size_t i = 0; i < v.size1; i++)
            res.push_back(v.arr[i]);

        return res;
    }

    bool operator==(const Vector& v) {
        if (size1 != v.size1) return false;

        for (size_t i = 0; i < size1; i++) {
            if (arr[i] != v.arr[i])
                return false;
        }
        return true;
    }

    bool operator!=(const Vector& v) {
        return !(*this == v);
    }

    Vector& operator++() {
        for (size_t i = 0; i < size1; i++)
            arr[i]++;
        return *this;
    }

    Vector operator++(int) {
        Vector temp = *this;
        ++(*this);
        return temp;
    }

    Vector& operator--() {
        for (size_t i = 0; i < size1; i++)
            arr[i]--;
        return *this;
    }

    Vector operator--(int) {
        Vector temp = *this;
        --(*this);
        return temp;
    }
};

int main() {

    Vector a;
    a.push_back(1).push_back(2);

    Vector b;
    b.push_back(3).push_back(4).push_back(5);

    Vector c = a + b;

    c.print();

    ++c;
    c.print();

    c--;
    c.print();

    if (a == b)
        cout << "beraber\n";
    else
        cout << "beraber deyil\n";

    return 0;
}