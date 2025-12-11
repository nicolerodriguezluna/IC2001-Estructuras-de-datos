#include <iostream>
#include "include\HashTable.h"
#include "Windows.h"

#include <string>

using namespace std;

int main() {
    setlocale(LC_ALL, "spanish");
    SetConsoleCP(1252);
    SetConsoleOutputCP(1252);

    HashTable<int, string> *enteroStr = new HashTable<int, string>;
    HashTable<string, int> *strEntero = new HashTable<string, int>;

    cout << "Bienvenidx. Este programa muestra el funcionamiento de los métodos de las tablas Hash." << endl;

    //Prueba del Insert
    cout << "Insertando pares del tipo entero-string en la tabla Hash 1:" << endl;
    enteroStr->insert(0, "Harry");
    enteroStr->insert(1, "Hermione");
    enteroStr->insert(2, "Ron");
    enteroStr->insert(3, "George");
    enteroStr->insert(4, "James");
    cout << "Los pares han sido insertados." << endl;
    cout << endl;

    cout << "Insertando pares del tipo string-entero en la tabla Hash 2: " << endl;
    strEntero->insert("Newt", 5);
    strEntero->insert("Dumbledore", 6);
    strEntero->insert("Minerva", 7);
    strEntero->insert("Severus", 8);
    strEntero->insert("Remus", 9);
    cout << "Los pares han sido insertados." << endl;
    cout << endl;

    cout << "Resultados de las inserciones:" << endl;
    cout << "Tabla Hash 1: " << endl;
    enteroStr->print();
    cout << "Tabla Hash 2: " << endl;
    strEntero->print();
    cout << endl;

    //Prueba del setValue
    cout << "Actualizando el valor Ron de la llave 2 por Ginny, de la tabla hash 1." << endl;
    enteroStr->setValue(2 , "Ginny");
    enteroStr->print();
    cout << endl;

    cout << "Actualizando el valor 7 de la llave Minerva por 11, de la tabla hash 2." << endl;
    strEntero->setValue("Minerva" , 11);
    strEntero->print();
    cout << endl;

    //Prueba del getValue
    cout << "Valor que se encuentra en la llave 4 de la tabla hash 1: " << enteroStr->getValue(4) << endl;
    cout << endl;

    cout << "Valor que se encuentra en la llave Severus de la tabla hash 2: " << strEntero->getValue("Severus") << endl;
    cout << endl;

    //Prueba del Remove
    cout << "Se removerá de la tabla hash 1, el par 1:Hermione, además se devuelve el valor de que se encontraba en esa llave." << endl;
    cout << "Valor que se encontraba en la tabla hash 1 en la llave 1: " << enteroStr->remove(1) << endl;
    cout << "El par 1:Hermione, ya no está en la tabla: " << endl;
    enteroStr->print();
    cout << endl;

    cout << "Se removerá de la tabla hash 2, el par Remus:9, además se devuelve el valor de que se encontraba en esa llave." << endl;
    cout << "Valor que se encontraba en la tabla hash 2 en la llave Remus: " << strEntero->remove("Remus") << endl;
    cout << "El par Remus:9, ya no está en la tabla: " << endl;
    strEntero->print();
    cout << endl;

    //Prueba del Contains
    cout << "Comprobando si la llave: 3, se encuentra en la tabla Hash 1." << endl;
    cout << "Aparecerá 1 en caso de que sí esté, o un 0 en caso de que no se encuentre. " << endl;
    cout << enteroStr->contains(3) << endl;
    cout << endl;

    cout << "Comprobando si la llave: Hagrid, se encuentra en la tabla Hash 2." << endl;
    cout << "Aparecerá 1 en caso de que sí esté, ó 0 en caso de que no se encuentre. " << endl;
    cout << strEntero->contains("Hadrig") << endl;
    cout << endl;

    //Prueba del getSize
    cout << "Cantidad de pares almacenados en la tabla hash 1: " << enteroStr->getSize() << endl;
    cout << endl;

    cout << "Cantidad de pares almacenados en la tabla hash 2: " << strEntero->getSize() << endl;
    cout << endl;

    //Prueba del getKeys
    cout << "Lista con todas las llaves de cada par de la tabla hash 1: " << endl;
    List<int> *llavesHash1 = enteroStr->getKeys();
    llavesHash1->print();
    cout << endl;

    cout << "Lista con todas las llaves de cada par de la tabla hash 2: " << endl;
    List<string> *llavesHash2 = strEntero->getKeys();
    llavesHash2->print();
    cout << endl;

    //Prueba del getValues
    cout << "Lista con todos los valores de cada par de la tabla hash 1: " << endl;
    List<string> *valoresHash1 = enteroStr->getValues();
    valoresHash1->print();
    cout << endl;

    cout << "Lista con todos las valores de cada par de la tabla hash 2: " << endl;
    List<int> *valoresHash2 = strEntero->getValues();
    valoresHash2->print();
    cout << endl;

    //Prueba del Zip
    cout << "Se agregan pares a las tablas hash 1 formados al juntar valores de listas (una lista de llaves y otra de valores)" << endl;
    List<int> *llaves1 = new LinkedList<int>;
    List<string> *valores1 = new LinkedList<string>;

    llaves1->append(22);
    llaves1->append(33);

    valores1->append("Alator");
    valores1->append("Filius");

    enteroStr->zip(llaves1,valores1);
    enteroStr->print();
    cout << endl;

    cout << "Se agregan pares a las tablas hash 2 formados al juntar valores de listas (una lista de llaves y otra de valores)" << endl;
    List<string> *llaves2 = new LinkedList<string>;
    List<int> *valores2 = new LinkedList<int>;

    llaves2->append("Aurora");
    llaves2->append("Pomona");

    valores2->append(77);
    valores2->append(88);

    strEntero->zip(llaves2,valores2);
    strEntero->print();
    cout << endl;

    //Prueba del Update
    cout << "Se agregan todos los pares presentes en un diccionario dentro de la tabla hash 1." << endl;
    HashTable<int, string> *dict = new HashTable<int, string>;
    dict->insert(18, "Luna");
    dict->insert(21, "Draco");
    dict->insert(63, "Narcisa");
    dict->insert(15, "Belatrix");
    cout << "Elementos del diccionario: " << endl;
    dict->print();
    cout << "Tabla hash 1 luego de la inserción de esos elementos: " << endl;
    enteroStr->update(dict);
    enteroStr->print();
    cout << endl;

    //Prueba del Clear
    cout << "Eliminando todos los pares almacenados en ambas tablas" << endl;
    enteroStr->clear();
    strEntero->clear();
    cout << "Tabla Hash 1 : " << endl;
    enteroStr->print();
    cout << "Tabla Hash 2 : " << endl;
    strEntero->print();

    return 0;
}
