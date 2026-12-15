#include <iostream>

struct list{
    char value;
     list * next;
};

int ins(list*& head, char value){
    list* new_list = new list;
    new_list->value = value;
    new_list -> next = head;
    head = new_list;
    return 0;
}


int pop(list*& head){
    if (head == nullptr) {
        return -1;
    }
    list * tmp = head;
    head = head -> next;
    delete tmp;
    return 0;
}


int main(){
    int tmp_command = -1;
    list* head = nullptr;
    std::cin >> tmp_command;
    while (tmp_command != 0){
        std::cin >> tmp_command;
        if (tmp_command == 1){
            char value;
            std::cin >> value;
            ins(head, value);
        }
        if (tmp_command == 2){
            if (head != nullptr){
                pop(head);
            }
            else{
                std::cout << "Stack is empty\n";
            }
        }
        if (tmp_command == 3){
            if (head != nullptr){
                std::cout << head->value << '\n';
            }
            else{
                std::cout << "Stack is empty\n";
            }
        }
        if (tmp_command == 4){
            if (head != nullptr){
                std::cout << "0\n";
            }
            else{
                std::cout << "1\n";
            }
        }
        if (tmp_command == 5){
            while (head != nullptr){
                list * tmp = head;
                head = head->next;
                delete tmp;
            }
        }
    }
    list* tmp = head;
    list* next;
    while (tmp){
        next = (*tmp).next;
        delete tmp;
        tmp = next;
    }
    return 0;
}