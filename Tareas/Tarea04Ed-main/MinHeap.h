#ifndef MINHEAP_H
#define MINHEAP_H
#include<stdexcept>
#include<List.h>
#include<ArrayList.h>
#define DEFAULT_MAX_SIZE 1024

using std::cout;
using std::endl;
using std::runtime_error;

template<typename E>
class MinHeap{

private:
    E *elements;
    int max;
    int size;

    int leftChild(int pos){
        return 2 * pos + 1;
    }

    int rightChild(int pos){
        return 2 * pos + 2;
    }

    int parent(int pos){
        return (pos - 1) / 2;
    }

    bool isLeaf(int pos){
        return leftChild(pos) >= size;
    }

    //intercambiar elementos
    void swap(int pos1, int pos2){
        E temp = elements[pos1];
        elements[pos1] = elements[pos2];
        elements[pos2] = temp;
    }

    //si el nodo es menor que su papá se intercambian
    void siftUp(int pos){
        while(pos != 0 && elements[pos] < elements[parent(pos)]){
            swap(pos, parent(pos));
            pos = parent(pos);
        }
    }

    //si el elemento es mayor que sus hijos, se cambia con el hijo menor
    void siftDown(int pos){
        while(!isLeaf(pos) && elements[greaterChild(pos)] < elements[pos]){
            int child = greaterChild(pos);
            swap(pos, child);
            pos = child;
        }
    }

    //saber cuál es el hijo prioritario
    int greaterChild(int pos){
        if(rightChild(pos) >= size || elements[leftChild(pos)] < elements[rightChild(pos)])
           return leftChild(pos);
        return rightChild(pos);
    }

public:
    MinHeap(int max = DEFAULT_MAX_SIZE){
        if(max < 1)
            throw runtime_error("Max size must be positive");
        elements = new E[max];
        this->max = max;
        size = 0;
    }

    ~MinHeap(){
        delete[] elements;
    }

    void insert(E element){
        if(size == max)
            throw runtime_error("Heap is full.");
        elements[size] = element;
        siftUp(size);
        size++;
    }

    //borrar un elemento en una posicion determinada
    E remove(int pos){
        if(size == 0)
            throw runtime_error("Heap is empty.");
        if (pos < 0 || pos >= size)
            throw runtime_error("Index out of range.");
        size--;
        swap(pos, size);
        if(size > 0)
            siftDown(pos);
        return elements[size];
    }

    E first(){
        if (size  == 0 )
            throw runtime_error("Heap is empty.");
        return elements[0];
    }

    E removeFirst(){
        return remove(0);
    }
    int getSize(){
        return size;
    }
    bool isEmpty(){
        if(size == 0){
            return true;
        }
        return false;
    }

    void printArray(){
        cout << "[ ";
        for (int i = 0; i < size; i++){
            cout << elements[i] << " ";
        }
        cout << "]" << endl;
    }

    void heapify(E *arr, int n){
        size = n;
        for(int i = 0; i < n; i++)
            elements[i] = arr[i];

        for(int i = -1; i >= 0; i--)
            siftDown(i);
    }

    void merge(MinHeap<E> *other){
        for(int i = 0; i < other->size; i++)
            insert(other->elements[i]);
    }

    List<E>* removeTop(int n){
        ArrayList<E> *L = new ArrayList<int>();
        for(int i = 0; i < n; i++)
            L->append(removeFirst());
        return L;
    }
};

#endif // MINHEAP_H
