#include <iostream>
#include <iterator>
#include <algorithm>

template <class T, std::size_t N>
class Array {
public:
    T elements[N];
    class Iterator {
    private:
        T* p;
        Iterator(T* ptr): p(ptr){};
    public:
        Iterator():p(nullptr){};
        T& operator*() const {
            return *p;
        }
        T* operator->() const {
            return p;
        }
        T& operator[](std::ptrdiff_t n) const {
            return p[n];
        }
        Iterator& operator++() {
            p++;
            return *this;
        }
        Iterator operator++() {
            Iterator t = *this;
            p++;
            return t;
        }
        Iterator& operator--() {
            p--;
            return *this;
        }
        Iterator operator--() {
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
        friend Iterator operator+(std::ptrdiff_t n, Iterator it) {
            return it + n;
        }
        Iterator operator-(std::ptrdiff_t n) const {
            return Iterator(p - n);
        }
        std::ptrdiff_t operator-(const Iterator& o) const {
            return p - o.p;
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
    Iterator begin() {
        return Iterator(elements);
    }
    Iterator end() {
        return Iterator(elements + N);
    }
    T& operator[](std::size_t i) {
        return elements[i];
    }
    T& front() {
        return elements[0];
    }
    T& back() {
        return elements[N - 1];
    }
    std::size_t size() const {
        return N;
    }
    bool empty() const {
        return N == 0;
    }
    void fill(const T& v) {
        for (std::size_t i = 0; i < N; ++i) {
            elements[i] = v;
        }
    }
    Iterator erase(Iterator pos) {
        for (T* q = pos.p; q < elements + N - 1; ++q)
            *q = *(q + 1);
        elements[N - 1] = T();
        return pos;
    }
    Iterator insert(Iterator pos, const T& value) {
        for (T* q = elements + N - 1; q > pos.p; --q)
            *q = *(q - 1);
        *pos.p = value;
        return pos;
    }
};


int main(void) {
    
}