#ifndef ARRAYLIST_H
#define ARRAYLIST_H
#include "List.h"
#include <stdexcept>
#define DEFAULT_MAX_SIZE 1024

using std::runtime_error;
using std::cout;
using std::endl;

template <typename E>
class ArrayList : public List<E> {
private:
    E *elements;
    int max;
    int pos;
    int size;

    void checkCurrentElement(){
        if (size == 0){
            throw runtime_error("Lista vacia.");
        }
        if (pos == size){
            throw runtime_error("No hay elemento actual.");
        }
    }

    //duplica la capacidad de la lista
    void expand(){
        int newMax;
        newMax = max * 2;

        E *newArray = new E[newMax];
        for (int i = 0; i < size; i++){
            newArray[i] = elements[i];
        }
        delete [] elements;

        elements = newArray;
        max = newMax;
    }

public:
    //constructor
    ArrayList(int max = DEFAULT_MAX_SIZE){
        elements = new E[max];
        this->max = max;
        size = pos = 0;
    }

    //destructor
    ~ArrayList(){
        delete [] elements;
    }

    //inserta un elemento en la lista
    void insert(E element){
        if (size == max){
            expand();
        }
        for (int i = size; i >pos; i--){
            elements[i] = elements[i - 1];
        }
        elements[pos] = element;
        size++;
    }

    //agrega un elemento al final de la lista
    void append(E element){
        if (size == max){
            expand();
        }
        elements[size] = element;
        size++;
    }

    //borra elemento que se encuentra en la posicion actual
    E remove(){
        checkCurrentElement();
        E result = elements[pos];
        for(int i = pos + 1; i < size; i++){
            elements[i - 1] = elements[i];
        }
        size--;
        return result;
    }

    //borra todos los elementos que hay en una lista
    void clear(){
        size = pos = 0;
        delete [] elements;
        elements = new E[max];
    }

    //devuelve el elemento actual
    E getElement(){
        checkCurrentElement();
        return elements[pos];
    }

    //se dirige al inicio de la lista
    void goToStart(){
        pos = 0;
    }

    //se dirige al final de la lista
    void goToEnd(){
        pos = size;
    }

    //ir a una posicion dentro de la lista
    void goToPos(int newPos){
        if (newPos < 0 || newPos > size){
            throw runtime_error("Posicion fuera de rango.");
        }
        pos = newPos;
    }

    //avanza a la siguiente posicion de la lista
    void next(){
        if (pos < size){
            pos++;
        }
    }

    //retrocede a la posicion anterior de la lista
    void previous(){
        if (pos > 0){
            pos--;
        }
    }

    //dice si esta al inicio
    bool atStart(){
        return pos == 0;
    }

    //dice si esta al final
    bool atEnd(){
        return pos == size;
    }

    //devuelve la posicion actual
    int getPos(){
        return pos;
    }

    //devuelve cuantos elementos hay en la lista
    int getSize(){
        return size;
    }

    //Posicion de un elemento en la lista
    int indexOff(E element){
    int pos = getPos();
        for (int i = 0; i < size; i++){
            if (elements[i] == element){
                return i;
            }
        }
        goToPos(pos);
        return -1;
    }

    //verifica si la lista tiene un elemento dado
    bool contains(E element){
    int pos = getPos();
        for (int i = 0; i < size; i++){
            if (i == element){
                goToPos(pos);
                return true;
            }
        }
        goToPos(pos);
        return false;
    }

    //agrega al final de la lista actual los elementos de otra lista enviada por parametro
    void extend(List<E> *L){
        if (size == max){
            expand();
        }
        int posL1 = getPos();
        int posL2 = L->getPos();
        L->goToStart();
        while(!atEnd()){
                append(L->getElement());
                L->next();
        }
        goToPos(posL1);
        L->goToPos(posL2);
    }

    //dice si la lista actual contiene los mismos elementos y el orden que la lista enviada por parametro
    bool equals(List<E> *L){
        int posL1 = getPos();
        int posL2 = L->getPos();
        if (size == L->getSize()){
            goToStart();
            L->goToStart();

            for (int i = 0; i < size; i++){
                if(getElement() == L ->getElement()){
                    next();
                    L->next();
                }
                goToPos(posL1);
                L->goToPos(posL2);
                return false;
            }
            goToPos(posL1);
            L->goToPos(posL2);
            return true;
        }
        return false;
    }

    //imprime en pantalla
    void print(){
        int oldPos = pos;
        cout << "[ ";
        for (goToStart(); !atEnd(); next()){
            cout << getElement() << " ";
        }
        cout << "]" << endl;
        pos = oldPos;
    }
};

#endif // ARRAYLIST_H
