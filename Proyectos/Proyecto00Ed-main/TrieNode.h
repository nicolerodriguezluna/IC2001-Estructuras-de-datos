#ifndef TRIENODE_H
#define TRIENODE_H

#include "AVLDictionary.h"
/**
Clase qie implementa un nodo de un árbol trie.
Autor: Mauricio Avilés.
Modificado por: Lucas Oviedo, Jeffrey Leiva y Tamara Rodríguez.
**/
class TrieNode{
private:
    AVLDictionary<char, TrieNode*>* children;
public:
    DLinkedList<int>* lineNumbers;
    bool isFinal;
    int prefixCount;

    TrieNode(){
        isFinal = false;
        prefixCount = 0;
        children = new AVLDictionary<char, TrieNode*>();
        lineNumbers = new DLinkedList<int>();
    }
    ~TrieNode(){
        delete children;
        delete lineNumbers;
    }
    //Método que permite revisar si una letra se encuentra en el árbol.
    bool contains(char c){
        return children->contains(c);
    }
    //Método que permite añadir una letra.
    void add(char c){
        TrieNode* newNode = new TrieNode();
        children->insert(c, newNode);
    }
    //Método que permite obtener el hijo de un nodo.
    TrieNode* getChild(char c){
        return children->getValue(c);
    }
    //Método que permite eliminar una letra.
    void remove(char c){
        children->remove(c);
    }
    //Método que permite obtener todos los hijos de un nodo.
    List<char>* getChildren(){
        return children->getKeys();
    }
    List<TrieNode*>* getChildrenPointers(){
        return children->getValues();
    }

    void addLineNumber(int lineNumber){
        this->lineNumbers->append(lineNumber);
    }

    DLinkedList<int>* getLinesNumbers(){
        return this->lineNumbers;
    }
};

#endif // TRIENODE_H
