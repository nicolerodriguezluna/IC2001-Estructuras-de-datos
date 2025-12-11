#ifndef TRIE_H
#define TRIE_H
#include <stdexcept>
#include <iostream>
#include <string>
#include "TrieNode.h"
#include "KVPair.h"
/**
Esta es una clase que implementa un árbol Trie.
Autor: Mauricio Avilés.
Modificada por: Lucas Oviedo, Jeffrey Leiva y Tamara Rodríguez.
**/

using namespace std;

class Trie{
private:
    void operator =(const Trie &other){}
    Trie(const Trie &other){}

    TrieNode* root;

    void clearAux(TrieNode* current){
        List<TrieNode*>* pointers = current->getChildrenPointers();
        pointers->goToStart();
        while(!pointers->atEnd()){
            clearAux(pointers->getElement());
            pointers->next();
        }
        delete current;
    }

    void getMatchesAux(TrieNode* current, string prefix, List<string>* words){
        if(current->isFinal)
            words->append(prefix);
        List<char>* children = current->getChildren();
        for(children->goToStart(); !children->atEnd(); children->next()){
            string newPrefix = prefix;
            char c = children->getElement();
            newPrefix = newPrefix + c; // newPrefix = newPrefix + children->getElement()
            getMatchesAux(current->getChild(c), newPrefix, words);
        }
        delete children;
    }
    void getMatchesTwoAux(TrieNode* current, string prefix, List<KVPair<string,TrieNode*>>* words){
        if(current->isFinal){
            KVPair<string,TrieNode*>p(prefix,current);
            words->append(p);
        }
        List<char>* children = current->getChildren();
        for(children->goToStart(); !children->atEnd(); children->next()){
            string newPrefix = prefix;
            char c = children->getElement();
            newPrefix = newPrefix + c; // newPrefix = newPrefix + children->getElement()
            getMatchesTwoAux(current->getChild(c), newPrefix, words);
        }
        delete children;
    }

    void wordsPerNumAux(TrieNode* current, string word, List<KVPair<string,int>>* words, int numLetters){
        if(current->isFinal && numLetters == 0){
            int ap = current->getLinesNumbers()->getSize();
            KVPair<string,int>p(word,ap);
            words->append(p);
        }
        else if(numLetters == 0)
            return;
        else{
            List<char>* children = current->getChildren();
            for(children->goToStart(); !children->atEnd(); children->next()){
                string newWord = word;
                char c = children->getElement();
                newWord = newWord + c;
                wordsPerNumAux(current->getChild(c), newWord, words, numLetters-1);
            }
            delete children;
        }
    }

public:
    Trie(){
        root = new TrieNode(); // para string vacio
    }
    ~Trie(){
        clear();
        delete root;
    }
    //va recibir numero de linea
    //siempre isFinal si agrega palabras
    //Método que permite insertar una palabra en el árbol.
    void insert(string word,int lineNumber){
        if(containsWord(word)){
            TrieNode*current = root;
            for(unsigned int i =0;i < word.size();i++){
                 if(current->contains(word[i]))
                    current = current->getChild(word[i]);
            }
            current->addLineNumber(lineNumber);
        }else{
            TrieNode*current = root;
            for(unsigned int i =0; i<word.size();i++){
                current ->prefixCount++;
                if(!current->contains(word[i]))
                    current->add(word[i]);
                current = current->getChild(word[i]);
            }
            current->prefixCount++;
            current->isFinal = true;
            current->addLineNumber(lineNumber);
        }
    }

    void insert(string word){
        TrieNode*current = root;
        for(unsigned int i =0; i<word.size();i++){
            current ->prefixCount++;
            if(!current->contains(word[i]))
                current->add(word[i]);
            current = current->getChild(word[i]);
        }
        current->prefixCount++;
        current->isFinal = true;
    }
    //Método que determina si una palabra está disponible en el árbol.
    bool containsWord(string word){
        TrieNode* current = root;
        for (unsigned int i = 0; i<word.size(); i++){
                if(!current->contains(word[i]))
                    return false;
                current = current->getChild(word[i]);
        }
        return current->isFinal;
    }
    DLinkedList<int>* getWordLine(string word){
        TrieNode* current = root;
        for (unsigned int i = 0; i<word.size(); i++){
            if(!current->isFinal)
                current = current->getChild(word[i]);
        }
        return current->getLinesNumbers();
    }
    //Método que determina si se encuentra un prefijo en el árbol.
    bool containsPrefix(string prefix){ //hacer metodo privado?
        TrieNode* current = root;
        for (unsigned int i = 0; i<prefix.size(); i++){
            if(!current->contains(prefix[i]))
                return false;
            current = current->getChild(prefix[i]);
        }
        return true;
    }
    //Método que permite obtener la cantidad de palabras con un prefijo en común.
    int prefixCount(string prefix){
        TrieNode* current = root;
        for (unsigned int i = 0; i<prefix.size(); i++){
            if(!current->contains(prefix[i]))
                return 0;
            current = current->getChild(prefix[i]);
        }
        return current->prefixCount++;
    }
    //Método que elimina una palabra.
    void remove(string word){
        if(!containsWord(word))
            throw runtime_error("Word not found");
        TrieNode* current = root;
        for(unsigned int i = 0; i<word.size(); i++){
            current->prefixCount--;
            TrieNode* child = current->getChild(word[i]);
            if (current->prefixCount == 0)
                delete current;
            else if(child->prefixCount == 1)
                current->remove(word[i]);
            current = child;
        }
        current->prefixCount--;
        if(current->prefixCount == 0)
            delete current;
        else
            current->isFinal = false;
    }
    //Método que limpia el árbol.
    void clear(){
        clearAux(root);
        root = new TrieNode();
    }
    //Método que obtener la lista de palabras que contienen un prefijo en común.
    List<KVPair<string,TrieNode*>>* getMatchesTwo(string prefix){
        List<KVPair<string,TrieNode*>>* words = new DLinkedList<KVPair<string,TrieNode*>>();
        TrieNode* current = root;
        for(unsigned int i = 0; i<prefix.size(); i++){
            if(!current->contains(prefix[i]))
                return words;
            current = current->getChild(prefix[i]);
        }
        getMatchesTwoAux(current, prefix, words);
        return words;
    }

     List<string>* getMatches(string prefix){
        List<string>* words = new DLinkedList<string>();
        TrieNode* current = root;
        for(unsigned int i = 0; i<prefix.size(); i++){
            if(!current->contains(prefix[i]))
                return words;
            current = current->getChild(prefix[i]);
        }
        getMatchesAux(current, prefix, words);
        return words;
    }

    List<int>* getAllLinesNums(string word){ //borrar
        if(containsWord(word)){
            TrieNode* current = root;
            for (unsigned int i = 0; i<word.size(); i++){
                if(current->contains(word[i]))
                    current = current->getChild(word[i]);
            }
            return current->getLinesNumbers();
        }
        return nullptr;
    }

     List<KVPair<string,int>>* wordsPerNum(int numLetters){
        List<KVPair<string,int>>* words = new DLinkedList<KVPair<string,int>>();
        TrieNode* current = root;
        string word;
        wordsPerNumAux(current, word, words, numLetters);
        return words;
    }

};

#endif // TRIE_H
