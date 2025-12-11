#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <iostream>
#include "List.h"
#include <stdexcept>

#define DEFAULT_MAX_SIZE 1024

/**
Clase implementada por Mauricio Avilés.
Estructura que hereda de la clase genérica List.
Utiliza un tipo de dato genérico.
Es una lista implementada con arreglos, donde se puede especificar
su tamaño al crearlo.
**/
using std::runtime_error;
using namespace std;

/**Definición de dato genérico**/
template <typename E>
class ArrayList : public List<E>{

/**Definición de atributos y métodos privados**/
private:
    E* elements;
    int max;
    int pos;
    int size;

    /**Revisa el elemento actual para saber si es el final de la lista o no hay
    elemento**/
    void checkCurrentElement(){
        if(size == 0){
            throw runtime_error("List is empty");
        }
        if(pos == size){
            throw runtime_error("No current element");
        }
    }
    /**Expande la lista al doble de tamaño, esto se va aplicar si la lista ya está a su
    máximo de tamaño**/
    void expand(){
        E* temp = new E[size*2];
        for(int i=0; i<size; i++){
            temp[i] = elements[i];
        }
        delete [] elements;
        elements = temp;
        max = max*2;
        pos = pos;
        size = size;
    }
public:
    /**Constructor default**/
    ArrayList(int max = DEFAULT_MAX_SIZE){
        elements = new E[max];
        this->max = max;
        size = pos = 0;
    }
    /**Destructor**/
    ~ArrayList(){
        delete [] elements;
    }
    /**Recorre la lista utilizando una posición temporal
    para retornar el índice del elemento que recibe por parámetro**/
    int indexOf(E element){
        int tempPos = pos;
        int index;
        for(goToStart(); !atEnd(); next()){
            if(getElement() == element){
                index = getPos();
                pos = tempPos;
                return index;
            }
        }
        pos = tempPos;
        return -1;
    }
    /**Recorre la lista para comprobar si el elemento enviado por parámetro se encuentra en la
    estructura**/
    bool contains(E element){
        for(atStart(); !atEnd(); next()){
            if(getElement() == element){
                return true;
            }
        }
        return false;
    }
    /**Recibe otra lista por parámetro y agrega todos sus datos a la lista actual**/
    void extend(List<E>* L){
        int tempPos = L->getPos();
        goToStart();
        L->goToStart();
        for(L->atStart(); !L->atEnd(); L->next()){
            append(L->getElement());
        }
        L->goToPos(tempPos);
    }
    /**Recibe otra lista por parámetro y retorna si ambas estructuras son
    exactamente iguales (mismos datos, mismo orden)**/
    bool equals(List<E>* L){
        int tempPos = getPos();
        int tempPos2 = L->getPos();
        goToStart();
        for(L->atStart(); !L->atEnd(); L->next()){
            if(getElement() != L->getElement()){
                    goToPos(tempPos);
                    L->goToPos(tempPos2);
                    return false;
            }
            next();
        }
        goToPos(tempPos);
        L->goToPos(tempPos2);
        return true;
    }
    /**Recibe un elemento y se ingresa a lista en la primera posición**/
    void insert(E element){
        if(size == max){
            expand();
        }
        for(int i=size; i>pos; i--){
            elements[i] = elements[i-1];
        }
        elements[pos] = element;
        size++;
    }
    /**Recibe un elemento y lo ingresa al final de la lista**/
    void append(E element){
        if(size == max){
            expand();
        }
        elements[size] = element;
        size++;
    }
    /**Elimina el elemento actual de la lista y lo retorna al final**/
    E remove(){
        checkCurrentElement();
        E result = elements[pos];
        for(int i=pos+1; i<size; i++){
            elements[i-1] = elements[i];
        }
        size--;
        return result;
    }
    /**Realiza un borrado lógico de la lista. Reinicia sus datos**/
    void clear(){
        size = pos = 0;
    }
    E getElement(){
        checkCurrentElement();
        return elements[pos];
    }
    /**Mueve la posición actual de la lista al inicio**/
    void goToStart(){
        pos = 0;
    }
    /**Mueve la posición actual de la lista al final**/
    void goToEnd(){
        pos = size;
    }
    /**Mueve la posición actual de la lista a la posición solicitada**/
    void goToPos(int newPos){
        if(newPos<0 || newPos>size){
            throw runtime_error("Position out of range");
        }
        pos = newPos;
    }
    /**Mueve la posición actual de la lista a la siguiente**/
    void next(){
        if(pos<size){
            pos++;
        }
    }
    /**Mueve la posición actual de la lista a la anterior**/
    void previous(){
        if(pos>0){
            pos--;
        }
    }
    /**Retorna si la posición actual de la lista está al inicio de la estructura**/
    bool atStart(){
        return pos==0;
    }
    /**Retorna si la posición actual de la lista está al final de la estructura**/
    bool atEnd(){
        return pos==size;
    }
    /**Devuelve la posición actual de la lista**/
    int getPos(){
        return pos;
    }
    /**Devuelve el tamaño de la lista**/
    int getSize(){
        return size;
    }
    /**Recorre la lista e imprime sus elementos**/
    void print(){
        int oldPos = pos;
        cout << "[ ";
        for(goToStart(); !atEnd(); next()){
            cout << getElement() << " ";
        }
        cout << "]" << endl;
        pos = oldPos;
    }
};

#endif // ARRAYLIST_H
