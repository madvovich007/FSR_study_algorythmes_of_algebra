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
        Iterator& operator++(int) {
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
    Iterator begin() {
        return Iterator(elements);
    }
    Iterator end() {
        return Iterator(elements + N);
    }
    T& operator[](std::size_t i) {
        return elements[i];
    }
    std::size_t size() const {
        return N;
    }
    bool empty() const {
        return N == 0;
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

void print(int x) {
    std::cout << x;
}

bool kr3(int x) {
    return x%3 == 0;
}

int main(void) {
    Array<int, 10> arr= {2, 1, 3, 4, 5, 6, 7, 8, 9, 10};
    std::for_each(arr.begin(), arr.end(), print);
    std::cout << '\n';

    std::sort(arr.begin(), arr.end());
    std::cout << "sorted: ";
    std::for_each(arr.begin(), arr.end(), print);
    std::cout << '\n';

    std::cout << "find(7): " << std::find(arr.begin(), arr.end(), 7) - arr.begin();
    std::cout << '\n';
    std::cout << "countif: " << std::count_if(arr.begin(), arr.end(), kr3);
    std::cout << '\n';

    arr.insert(arr.begin() + 2, 100);
    std::cout << "Insert: ";
    std::for_each(arr.begin(), arr.end(), print);
    std::cout << '\n';

    arr.erase(arr.begin());
    std::cout << "erase: ";
    std::for_each(arr.begin(), arr.end(), print);
    std::cout << '\n';

    std::cout << "arr[0] = " << arr[0] << ", size = " << arr.size();
    return 0;
}