#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "List.h"
#include "Node.h"
#include <stdexcept>
#include <iostream>

using std::runtime_error;
using std::cout;
using std::endl;

template <typename E>
class LinkedList : public List<E> {
private:
    Node<E> *head;
    Node<E> *current;
    Node<E> *tail;
    int size;

public:
    LinkedList(){
        tail = current = head = new Node<E>();
        size = 0;
    }

    ~LinkedList(){
        clear();
        delete head;
    }

    void insert(E element){
        current->next = new Node<E>(element, current->next);
        if (current == tail){
            tail = current->next;
        }
        size++;
    }

    void append(E element){
        tail = tail->next = new Node<E>(element);
        size++;
    }

    E remove(){
        if (size == 0)
            throw runtime_error("List empty.");
        if (current->next == nullptr)
            throw runtime_error("No current element.");
        E result = current->next->element;
        Node<E> *temp = current->next;
        current->next = temp->next;
        if (temp == tail)
            tail = current;
        delete temp;
        size--;
        return result;
    }

    void clear(){
        while(head->next != nullptr){
            current = head->next;
            head->next = current->next;
            delete current;
        }
        current = tail = head;
        size = 0;
    }

    E getElement(){
        if(size == 0)
            throw runtime_error("List empty.");
        if (current->next == nullptr)
            throw runtime_error("No current element.");
        return current->next->element;
    }


    void goToStart(){
        current = head;
    }

    void goToEnd(){
        current = tail;
    }

    void goToPos(int pos){
        if (pos < 0 || pos > size)
            throw runtime_error("Position out of range.");
        current = head;
        for(int i = 0; i < pos; i++)
            current = current->next;
    }

    void next(){
        if (current != tail)
            current = current->next;
    }

    void previous(){
        if (current != head){
            Node<E> *temp = head;
            while (temp->next != current)
                temp = temp->next;
            current = temp;
        }
    }

    bool atStart(){
        return current == head;
    }

    bool atEnd(){
        return current == tail;
    }

    int getPos(){
        int pos = 0;
        Node<E> *temp = head;
        while (temp != current){
            temp = temp->next;
            pos++;
        }
        return pos;
    }

    int getSize(){
        return size;
    }

    int IndexOf(E element){
        Node<E> *temp = current;
        for (goToStart(); !atEnd(); next()){
            if (getElement() == element){
                return getPos();
                }
            else{
                return -1;
            }
        }
        current = temp;
        return -1;
    }

    bool contains(E element){
    Node<E> *temp = current;
         for (goToStart(); !atEnd(); next()){
            if (getElement() == element){
                current = temp;
                return true;
            }
        }
        current = temp;
        return false;
    }

    void extend(List<E> *L){
        Node<E> *temp1 = current;
        int temp2 = L->getPos();
        L->goToStart();
        while(!atEnd()){
                append(L->getElement());
                L->next();
        }
        current = temp1;
        L->goToPos(temp2);
    }

    bool equals(List<E> *L){
        Node<E> *temp1 = current;
        int temp2 =  L->getPos();
        if (size == L->getSize()){
            goToStart();
            L->goToStart();

            for (int i = 0; i < size; i++){
                if(getElement() == L ->getElement()){
                    next();
                    L->next();
                }
                current = temp1;
                L->goToPos(temp2);
                return false;
            }
            current = temp1;
            L->goToPos(temp2);
            return true;
        }
        return false;
    }

    void print(){
        Node<E> *oldCurrent = current;
        cout << "[ ";
        for (goToStart(); !atEnd(); next())
            cout << getElement() << " ";
        cout << "] ";
        current = oldCurrent;
    }

};

#endif // LINKEDLIST_H
