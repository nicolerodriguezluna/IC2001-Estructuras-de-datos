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
            throw runtime_error("List empty.");
        }
        if (pos == size){
            throw runtime_error("No current element.");
        }
    }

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
    ArrayList(int max = DEFAULT_MAX_SIZE){
        elements = new E[max];
        this->max = max;
        size = pos = 0;
    }

    ~ArrayList(){
        delete [] elements;
    }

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

    void append(E element){
        if (size == max){
            expand();
        }
        elements[size] = element;
        size++;
    }

    E remove(){
        checkCurrentElement();
        E result = elements[pos];
        for(int i = pos + 1; i < size; i++){
            elements[i - 1] = elements[i];
        }
        size--;
        return result;
    }

    void clear(){
        size = pos = 0;
        delete [] elements;
        elements = new E[max];
    }


    E getElement(){
        checkCurrentElement();
        return elements[pos];
    }

    void goToStart(){
        pos = 0;
    }

    void goToEnd(){
        pos = size;
    }

    void goToPos(int newPos){
        if (newPos < 0 || newPos > size){
            throw runtime_error("Position out of range.");
        }
        pos = newPos;
    }

    void next(){
        if (pos < size){
            pos++;
        }
    }

    void previous(){
        if (pos > 0){
            pos--;
        }
    }

    bool atStart(){
        return pos == 0;
    }

    bool atEnd(){
        return pos == size;
    }

    int getPos(){
        return pos;
    }

    int getSize(){
        return size;
    }

    int IndexOf(E element){
    int pos = getPos();
        for (int i = 0; i < size;i++){
            if (elements[i] == element){
                return i;
            }
        }
        goToPos(pos);
        return -1;
    }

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

