#include <iostream>
#include <fstream>
#include "List.h"
#include "DLinkedList.h"
#include "fileDriver.h"
#include <regex>
#include <Windows.h>
#include <locale.h>
#include <stdio.h>
/**
Instituto Tecnológico de Costa Rica.
Proyecto 0.
Indización de texto con Tries.
Integrantes: Jeffrey Leiva, Lucas Oviedo y Tamara Rodríguez.
**/
using namespace std;
 int main(){
    setlocale(LC_ALL, "spanish");
    SetConsoleCP(1252);
    SetConsoleOutputCP(1252);
    cout << "¡Bienvenido!" << endl;
    cout << "Este programa tiene como objetivo la indización de texto con árboles Trie." << endl;
    string name;
    cout << "Ingrese el nombre del archivo que desea procesar: " << endl;
    cin >> name;
    fileDriver doc (name);
    doc.readAllDoc();
    doc.procesarIgnorar();
    int option = -1;
    while(option!=0){
        cout << "El siguiente menú presenta las funcionalidades que puede hacer en el archivo." << endl;
        cout << "Si desea finalizar el programa digíte un 0." << endl;
        cout << "Si desea consultar por prefijo, digíte 1." << endl;
        cout << "Si desea consultar por palabra, digíte 2." << endl;
        cout << "si desea consultar por cantidad de letras, digíte 3." << endl;
        cout << "Si desea consultar el top de palabras, digíte 4." << endl;
        cout << "Si desea agregar una palabra a ignorar, digíte 5." << endl;
        cout << "Si desea borrar una palabra a ignorar, digíte 6." << endl;
        cin >> option;
        if(option==1){
            string prefix;
            cout << "Ingrese el prefijo que desea buscar: " << endl;
            cin >> prefix;
            doc.getPrefixMatches(prefix);
        }
        if(option==2){
            string word;
            cout << "Ingrese la palabra que desea consultar: " << endl;
            cin >> word;
            doc.allLines(word);
        }
        if(option==3){
            int N;
            cout << "Ingrese un número entero para consultar las palabras con el mismo número de letras:  "<< endl;
            cin >> N;
            doc.getLetterNumMatches(N);
        }
        if(option==4){
            int N;
            cout << "Digíte un número entero N para ver el top N de palabras en el texto: " << endl;
            cin >> N;
            doc.verTop(N);
        }
        if(option==5){
            string word;
            cout << "Digíte la palabra que desea ignorar: " << endl;
            cin >> word;
            doc.agregarPalabraIgnorar(word);
        }
        if(option==6){
            string word;
            cout << "Digíte la palabra que NO desea Ignorar: " << endl;
            cin >> word;
            doc.borrarPalabraIgnorar(word);
        }

    }

}
