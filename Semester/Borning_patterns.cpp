#include <iostream>
#include <iterator>
#include <algorithm>

template <class T, std::size_t N>
class Array {
public:
    T elements[N];
    Array(): elements() {};
    virtual ~Array(){};
    class Iterator {
    private:
        T* p;
        Iterator(T* ptr): p(ptr){};
        friend class Array;
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        Iterator():p(nullptr){};
        T& operator*() const {
            return *p;
        }
        T& operator[](std::ptrdiff_t n) const {
            return p[n];
        }
        Iterator& operator++() {
            p++;
            return *this;
        }
        Iterator operator++(int) {
            Iterator t = *this;
            p++;
            return t;
        }
        Iterator& operator--() {
            p--;
            return *this;
        }
        Iterator operator--(int) {
            Iterator t = *this;
            p--;
            return t;
        }
        Iterator& operator+=(std::ptrdiff_t n) {
            p += n;
            return *this;
        }
        Iterator& operator-=(std::ptrdiff_t n) {
            p -= n;
            return *this;
        }
        Iterator operator+(std::ptrdiff_t n) const {
            return Iterator(p + n);
        }
        friend Iterator operator+(std::ptrdiff_t n, Iterator iterator) {
            return iterator + n;
        }
        Iterator operator-(std::ptrdiff_t n) const {
            return Iterator(p - n);
        }
        std::ptrdiff_t operator-(const Iterator& iteranor) const {
            return p - iteranor.p;
        }
        bool operator==(const Iterator& o) const {
            return p == o.p;
        }
        bool operator!=(const Iterator& o) const {
            return p != o.p;
        }
        bool operator<(const Iterator& o) const {
            return p < o.p;
        }
        bool operator>(const Iterator& o) const {
            return p > o.p;
        }
        bool operator<=(const Iterator& o) const {
            return p <= o.p;
        }
        bool operator>=(const Iterator& o) const {
            return p >= o.p;
        }
    };
    virtual Iterator begin() {
        return Iterator(elements);
    }
    virtual Iterator end() {
        return Iterator(elements + N);
    }
    T& operator[](std::size_t i) {
        return elements[i];
    }
};

void print(int x) {
    std::cout << x << " ";
}

class Working_days:public Array<int, 7> {
public:
    Working_days(const Array& week):Array(week){};
    Iterator end() override {
        return begin() + 6;
    }
};

class Weekend:public Array<int, 7> {
public:
    Weekend(const Array& week):Array(week){};
    Iterator begin() override {
        return Array::begin() + 6;
    }
};

bool goal(int x) {
    return x >= 10000;
}

int main(void) {
    int arr[7] = {6700, 12345, 120, 2300, 6666, 22800, 30000};
    Array<int, 7> week;
    for (int i = 0; i < 7; i++) {
        week[i] = arr[i];
    }
    Working_days study(week);
    Weekend weekend(week);
    for (int i = 0; i < 3; i++) {
        Array<int, 7> * a = &week;
        if (i == 1) {
            a = &study;
        }
        else if (i == 2) {
            a = &weekend;
        }
        std::cout << "steps: ";
        std::for_each(a->begin(), a->end(), print);
        std::cout << "\n";
        std::cout << "best day: " << *std::max_element(a->begin(), a->end()) << "\n";
        std::cout << "goal: " << std::count_if(a->begin(), a->end(), goal) << "\n";

    }
    return 0;
}