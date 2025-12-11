#ifndef LINKEDLIST_H
#define LINKEDLIST_H
/**Includes necesarios para el funcionamiento de la clase.**/
#include "List.h"
#include "Node.h"
#include <stdexcept>
/**
Clase que implementa una lista enlazada.
Autor: Mauricio Avilés.
Modificada por: Jeffrey Leiva.
**/
using namespace std;

template <typename E>
class LinkedList : public List<E>{
private:
    Node<E>* head;
    Node<E>* current;
    Node<E>* tail;
    int size;
public:
    LinkedList(){
        tail = current = head = new Node<E>(); //nodo especial
        size = 0;
    }
    ~LinkedList(){
        clear();
        delete head; //borrar cualquiera de los tres sirve
    }
    //Método que dice la posición de un elemento en una lista.
    int indexOf(E element){
        int pos = 0;
        for(Node<E>* temp = head; temp != tail; temp=temp->next){
            if(temp->next->element == element){
                return pos;
            }
            pos++;
        }
        return -1;
    }
    //Método que indica si un elemento se encuentra en una lista.
    bool contains(E element){
        for (goToStart(); !atEnd(); next()) {
            if (getElement() == element) {
                return true;
            }
        }
        return false;
    }
    //Método que agrega al final de la lista actual los elementos de otra lista enviada por parámetro.
    void extend(List<E>* L){
        int tempPos = L->getPos();
        for(L->atStart(); !L->atEnd(); L->next()){
            append(L->getElement());
        }
        L->goToPos(tempPos);
    }
    //Método que dice si la lista actual contiene los mismos elementos
    //y en el mismo orden que la lista enviada por parámetro.
    bool equals(List<E>* L){
        int tempPos = getPos();
        int tempPos2 = L->getPos();
        goToStart();
        L->goToStart();
        goToStart();
        for(L->atStart(); !L->atEnd(); L->next()){
            if(L->getElement() != getElement()){
                goToPos(tempPos);
                L->goToPos(tempPos);
                return false;
            }
            next();
        }
        L->goToEnd(), L->previous();
        goToEnd(), previous();;
        if(L->getElement() != getElement()){
            goToPos(tempPos);
            L->goToPos(tempPos2);
            return false;
        }
        goToPos(tempPos);
        L->goToPos(tempPos2);
        return true;
    }
    //Método de insertar un elemento al incio de una lista.
    void insert(E element){
        current->next = new Node<E>(element, current->next);
        if (current == tail){
            tail = current->next;
        }
        size++;
    }
    //Método de agregar un elemento al final de la lista.
    void append(E element){
       tail = tail->next = new Node<E>(element); //cuidado con el orden de asignacion
       size++;
    }
    //Método de eliminar un elemento de la lista.
    E remove(){
        if(size == 0){
            throw runtime_error("List is empty");
        }
        if (current->next == nullptr){
            throw runtime_error("No current element");
        }
        E result = current->next->element;
        Node<E>* temp = current->next;
        current->next = temp->next;
        if (temp == tail){
            tail = current;
        }
        delete temp;
        size--;
        return result;
    }
    //Método que deja la lista limpia por completo.
    void clear(){
        while(head->next != nullptr){
            current = head->next;
            head->next = current->next;
            delete current;
        }
        current = tail = head;
        size = 0;
    }
    //Método que permite obtener un elemento de la lista.
    E getElement(){
        if(size == 0){
            throw runtime_error("List is empty");
        }
        return current->next->element;
    }
    //Método que permite ir al inicio de la lista.
    void goToStart(){
        current = head;
    }
    //Método que permite ir al final de la lista.
    void goToEnd(){
        current = tail;
    }
    //Método que permite ir a una posición de la lista.
    void goToPos(int pos){
        if (pos<0 || pos>size){
            cout << pos;
        }
        current = head;
        for(int i=0; i<pos; i++){
            current = current->next;
        }
    }
    //Método que permite ir al siguiente elemento.
    void next(){
        if(current != tail){
            current = current->next;
        }
    }
    //Método que permite ir al elemento anterior.
    void previous(){
        if(current != head){
            Node<E>* temp = head;
            while(temp->next != current){
                temp = temp->next;
            }
            current = temp;
        }
    }
    //Método que indica si está al inicio de la lista.
    bool atStart(){
        return current == head;
    }
    //Método que indica si está al final de la lista.
    bool atEnd(){
        return current == tail;
    }
    //Método que indica la posición actual.
    int getPos(){
        int pos = 0;
        Node<E>* temp = head;
        while(temp != current){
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
        Node<E>* oldCurrent = current;
        cout << "[ ";
        for(goToStart(); !atEnd(); next()){
            cout << getElement() << " ";
        }
        cout << "]" << endl;
        current = oldCurrent;
    }
    //Método que indica si la lista está vacía.
    bool isEmpty(){
        return size == 0;
    }
};

#endif // LINKEDLIST_H
