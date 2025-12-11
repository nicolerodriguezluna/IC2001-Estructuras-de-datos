#include <iostream>
#include "ArrayList.h"
#include "LinkedList.h"
#include <cstdlib>
#include <time.h>

using namespace std;

    int position;
    int Element;
    int value;


int main(){
    List<int> *AList = new ArrayList<int>();
    List<int> *LinkedL = new LinkedList<int>();

    srand(time(0));

    for(int i = 0; i < 10; i++){
        AList->append(rand() % 100);
        LinkedL->append(rand() % 100);
    }

    cout << "First list, is an ArrayList:" << endl;
    AList->print();
    cout << "Second list, is a LinkedList:" << endl;
    LinkedL->print();
    cout << "\n"<< endl;



    cout << "Inserting a new element in the lists:" << endl;
    cout << "First list:" << endl;
    AList->insert(4);
    AList->print();
    cout << "Second list:" << endl;
    LinkedL->insert(6);
    LinkedL->print();
    cout << "\n"<< endl;


    cout << "Adding a new element to the end of lists:" << endl;
    cout << "First list:" << endl;
    AList->append(9);
    AList->print();
    cout << "Second list:" << endl;
    LinkedL->append(45);
    LinkedL->print();
    cout << "\n"<< endl;


    cout << "The element at the beginning of each list:" << endl;
    AList->goToStart();
    AList->getPos();
    cout << "First list:" << AList->getElement() << endl;
    LinkedL->goToStart();
    LinkedL->getPos();
    cout << "Second list:" << LinkedL->getElement() << endl;
    cout << "\n"<< endl;



    cout << "The element at the end of each list:" << endl;
    AList->goToEnd();
    AList->previous();
    AList->getPos();
    cout << "First list:" << AList->getElement() << endl;
    LinkedL->goToEnd();
    LinkedL->previous();
    LinkedL->getPos();
    cout << "Second list:" << LinkedL->getElement() << endl;
    cout << "\n"<< endl;


    cout << "Size of each list:" << endl;
    cout << "First list:" << AList->getSize() << endl;
    cout << "Second list:" << LinkedL->getSize() << endl;
    cout << "\n"<< endl;


    cout << "Enter the position of the lists so that your element is removed: " << endl;
    cin >> position;
    AList->goToPos(position);
    AList->remove();
    AList->print();
    LinkedL->goToPos(position);
    LinkedL->remove();
    LinkedL->print();
    cout << "\n"<< endl;



    cout << "Enter the element you want to check is found in the lists:" << endl;
    cin >> Element;
    cout << AList->contains(Element)<< endl;
    cout << LinkedL->contains(Element)<< endl;
    cout << "\n"<< endl;


    cout << "Enter the element whose position you want to know in the first list:" << endl;
    cin >> value;
    cout << AList->IndexOf(Element)<< endl;
    cout << "Enter the element whose position you want to know in the second list:" << endl;
    cin >> value;
    cout << LinkedL->IndexOf(Element)<< endl;
    cout << "\n"<< endl;



    cout << "Adding elements from the second list to the first list:" << endl;
    AList->extend(LinkedL);
    AList->print();
    cout << "Adding elements from the first list to the second list:" << endl;
    LinkedL->extend(AList);
    LinkedL->print();
    cout << "\n"<< endl;



    cout << "Checking if the first list has the same elements as the second list:" << endl;
    AList->equals(LinkedL);
    AList->print();


    cout << "List elements were deleted:" << "\n"<< endl;
    AList->clear();
    AList->print();
    LinkedL->clear();
    LinkedL->print();
    cout << "\n"<< endl;

    delete AList;
    delete LinkedL;
    return 0;
};
