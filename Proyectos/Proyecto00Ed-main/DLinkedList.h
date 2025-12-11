#ifndef DLINKEDLIST_H
#define DLINKEDLIST_H
#include "List.h"
#include "DNode.h"
#include <stdexcept>
#include <iostream>
/**
Clase que implementa una lista doblemente enlazada.
Autor: Mauricio Avilés.
Modificada por: Jeffrey Leiva.
**/
using namespace std;

template <typename E>
class DLinkedList : public List<E>{
private:
    DNode<E>* head;
    DNode<E>* current;
    DNode<E>* tail;
    int size;

public:
    DLinkedList(){
        current = head = new DNode<E>(nullptr, nullptr);
        head->next = tail = new DNode<E>(nullptr, head);
        size = 0;
    }
    ~DLinkedList(){
        clear();
        delete head;
        delete tail;
    }
    //Método de insertar un elemento al incio de una lista.
    void insert(E element){
       current->next = current->next->previous =
            new DNode<E>(element, current->next, current);
        size++;
    }
    //Método de agregar un elemento al final de la lista.
    void append(E element){
        tail->previous = tail->previous->next =
            new DNode<E>(element, tail, tail->previous);
        size++;
    }
    //Método de eliminar un elemento de la lista.
    E remove(){
        if(size == 0){
            throw runtime_error("List is empty");
        }
        if(current->next == tail){
            throw runtime_error("No current element");
        }
        E result = current->next->element;
        current->next = current->next->next;
        delete current->next->previous;
        current->next->previous = current;
        size --;
        return result;
    }
    //Método que deja la lista limpia por completo.
    void clear(){
        current = head->next;
        while(current != tail){
            head->next = current->next;
            delete current;
            current = head->next;
        }
        current = tail->previous = head;
        size = 0;
    }
    //Método que permite obtener un elemento de la lista.
    E getElement(){
        if(size == 0){
            throw runtime_error("List is empty");
        }
        if(current->next == tail){
            throw runtime_error("No current element");
        }
        return current->next->element;
    }
    //Método que permite ir al inicio de la lista.
    void goToStart(){
        current = head;
    }
    //Método que permite ir al final de la lista.
    void goToEnd(){
     current = tail->previous;
    }
    //Método que permite ir a una posición de la lista.
    void goToPos(int pos){
        if(pos<0 || pos>size){
            throw runtime_error("Index out of range.");
        }
        current = head;
        for(int i = 0; i < pos; i++){
            current = current->next;
        }
    }
    //Método que permite ir al siguiente elemento.
    void next(){
        if(current->next != tail){
            current = current->next;
        }
    }
    //Método que permite ir al elemento anterior.
    void previous(){
        if(current != head){
            current = current->previous;
        }
    }
    //Método que indica si está al inicio de la lista.
    bool atStart(){
        return current == head;
    }
    //Método que indica si está al final de la lista.
    bool atEnd(){
        return current->next == tail;
    }
    //Método que indica la posición actual.
    int getPos(){
        DNode<E>* temp = head;
        int pos = 0;
        while (temp != current){
            temp = temp->next;
            pos++;
        }
        return pos;
    }
    //Método que indica la cantidad de elementos que hay en la lista.
    int getSize(){
        return size;
    }
    //Método que imprime la lista.
    void print(){
        DNode<E> *oldCurrent = current;
        cout << "[ ";
        for(goToStart(); !atEnd();next()){
            cout << getElement() << ";";
        }
        cout << "]" << endl;
        current = oldCurrent;
    }
    //Método que indica si un elemento se encuentra en una lista.
    bool contains(E element){
        for(goToStart();!atEnd();next()){
            if(getElement()==element)
                return true;
        }
        return false;
    }

};

#endif // DLINKEDLIST_H
