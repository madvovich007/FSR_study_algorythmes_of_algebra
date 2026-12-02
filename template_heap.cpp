#include <iostream>

template <class key, class value>
class Pair {
private:
    key k;
    value v;
public:
    Pair(){}
    Pair(key key1, value value1): k(key1), v(value1){};
    key get_key(){
        return k;
    }
    value get_value(){
        return v;
    }
    void set_key(key new_key){
        k = new_key;
    }
};

template <class t>
class Compare {
public:
    static bool o( t a, t b) {
        return a < b;
    }
};

template < >
class Compare<const char *> {
public:
    static bool o(const char * a, const char * b) {
        int i = 0;
        while (a[i] != '\0' && a[i] == b[i]){
            i++;
        }
        return a[i] < b[i];
    }
};

template <class key, class value>
class Heap {
private:
    Pair<key, value> * heap;
    int size;
    int capacity;
    bool o1(key a, key b) {
        return Compare<key>::o(a, b);
    }
    void swap(int i, int j){
        Pair<key, value> c = heap[i];
        heap[i] = heap[j];
        heap[j] = c;
    }
    void resize(int new_capacity){
        Pair<key, value> * new_heap = new Pair<key, value>[new_capacity];
        for (int i = 0; i < size; i++){
            new_heap[i] = heap[i];
        }
        delete[] heap;
        heap = new_heap;
        capacity = new_capacity;
    }
public:
    Heap(){
        capacity = 1;
        heap = new Pair<key, value>[1000000];
        size = 0;
    }
    ~Heap(){
        delete[] heap;
    }
    void up_screening(int tmp_index){
        if (tmp_index == 0){
            return;
        }
        int parent = (tmp_index - 1) / 2;
        if (o1(heap[parent].get_key(), heap[tmp_index].get_key())){
            swap(parent, tmp_index);
            up_screening(parent);
        }
    }
    void down_screening(int tmp_index){
        int maxi = tmp_index;
        if (2 * tmp_index + 1 < size && o1(heap[maxi].get_key(), heap[2 * tmp_index + 1].get_key())){
            maxi = 2 * tmp_index + 1;
        }
        if (2 * tmp_index + 2 < size && o1(heap[maxi].get_key(), heap[2 * tmp_index + 2].get_key())){
            maxi = 2 * tmp_index + 2;
        }
        if (maxi != tmp_index){
            swap(tmp_index, maxi);
            down_screening(maxi);
        }
    }
    void ins(key k, value val){
        if (size + 1 >= capacity) {
            resize(capacity * 2);
        }
        heap[size] = Pair<key, value>(k, val);
        up_screening(size);
        size++;
    }
    bool empty(){
        return size == 0;
    }
    Pair<key, value> check_max(){
        return heap[0];
    }
    Pair<key, value> drawing_max(){
        Pair<key, value> maxi = heap[0];
        heap[0] = heap[size - 1];
        size--;
        down_screening(0);
        return maxi;
    }
    int switching(key prev, key new_key){
        int i = 0;
        while (i < size && (o1(heap[i].get_key(), prev) || o1(prev, heap[i].get_key()))){
            i++;
        }
        if (i == size){
            return 0;
        }
        heap[i].set_key(new_key);
        up_screening(i);
        down_screening(i);
        return 1;
    }
};

int main(void) {
    Heap<int, int> heap;
    int tmp_command = -1;
    int key;
    int value;
    int prev;
    int new_key;
    Pair<int, int> pair;
    while (tmp_command != 0 && std::cin >> tmp_command) {
        switch (tmp_command) {
            case 1:
                std::cin >> key >> value;
                heap.ins(key, value);
                break;
            case 2:
                if (heap.empty()){
                    std::cout << "Heap is empty\n";
                }
                else{
                    pair = heap.check_max();
                    std::cout << pair.get_key() << " " << pair.get_value() << "\n";
                }
                break;
            case 3:
                if (heap.empty()){
                    std::cout << "Heap is empty\n";
                }
                else{
                    pair = heap.drawing_max();
                    std::cout << pair.get_key() << " " << pair.get_value() << "\n";
                }
                break;
            case 4:
                std::cin >> prev >> new_key;
                if (heap.empty()) {
                    std::cout << "Heap is enpty\n";
                }
                else {
                    heap.switching(prev, new_key);
                }
                break;
            default:
                break;
        }
    }
    Heap<const char *, int> h;
    h.ins("pear", 1);
    h.ins("apple", 2);
    h.ins("zoo", 3);
    h.ins("app", 4);
    h.ins("happ", 5);
    h.ins("map", 6);
    h.ins("pea", 7);
    h.ins("tap", 8);
    h.ins("cap", 9);
    h.ins("rap", 10);
    h.switching("zoo", "aaa");
    while (!h.empty()){
        Pair<const char *, int> p = h.drawing_max();
        std::cout << p.get_key() << " " << p.get_value() << "\n";
    }
    return 0;
}

