#include <iostream>
#include <string>
#include <time.h>
#include <cstdlib>
#include "MinHeap.h"
#include <List.h>
#include <ArrayList.h>

using namespace std;

int main(){
    MinHeap <int> *heap1 = new MinHeap<int>;
    MinHeap <int> *heap2 = new MinHeap<int>;
    int elementos;
    int top;
    int n;

    srand(time(0));
    cout << "Welcome to the program that implements the Heap data structure." << endl;
    cout << "Enter the number of items you want the heaps to have: " << endl;
    cin >> elementos;

    if (elementos <= 0){
        cout << "The number of items must be a positive integer." << endl;
        return main();
    }

    for(int i = 0; i < elementos; i++){
        int r = rand();
        int a = rand();
        heap1->insert(r);
        heap2->insert(a);
    }

    cout << "Heap 1: " << endl;
    heap1->printArray();
    cout << endl;

    cout << "Heap 2: " << endl;
    heap2->printArray();
    cout << endl;

    cout << "Inserting elements from heap 2 into heap 1: " << endl;
    heap1->merge(heap2);
    heap1->printArray();
    cout << endl;

    cout << "Enter a number to calculate the top of heap 1: " << endl;
    cin >> top;
    cout << endl;
    cout << "Top" << " " << top << " " << "of heap 1: " << endl;
    heap1->removeTop(top)->print();
    cout << endl;

    cout <<"Printing and deleting the rest of the content of the heap 1." << endl;
    while(heap1->getSize() > 0)
        cout << heap1->removeFirst() << " " << endl;
    cout << endl;

    cout << "Executing method to check that the heap is empty, if so, a 1 will be returned." << endl;
    cout << heap1->isEmpty() << endl;
    cout << endl;

    cout << "Enter the number of elements you want the array to have to test the heapify: " << endl;
    cin >> n;
    cout << endl;

    int *arr = new int[n];
    for (int i = 0; i < n; i++){
        int t = rand();
        arr[i] = t;
    }

    cout << "Heap 2 elements after heapify: " << endl;
    heap2->heapify(arr, n);
    heap2->printArray();
    cout << endl;

    cout << "List returned by remove Top with the number of elements from heap 2: " << endl;
    heap2->removeTop(heap2->getSize())->print();

    return 0;
}
