#ifndef AVLDICTIONARY_H
#define AVLDICTIONARY_H
/**Includes necesarios para el funcionamiento de la clase**/
#include "Dictionary.h"
#include "KVPair.h"
#include "AVLTree.h"
#include "DLinkedList.h"

/**Clase AVLDictionary, implementada por los miembros del equipo**/
template <typename K, typename V>
class AVLDictionary : public Dictionary<K,V>{
private:
    /**Atributos privados de la clase**/
    AVLTree<KVPair<K, V>> pairs;

public:
    /**Constructor de la clase**/
    AVLDictionary(){}
    /**Destructor de la clase**/
    ~AVLDictionary(){}
    /**Método que inserta un elemento KVPair en el diccionario**/
    void insert(K key, V value) {
        KVPair<K, V> p(key, value);
        pairs.insert(p);
    }
     /**Método que elimina el KVPair de la llave que se pasa como parámetro**/
    V remove(K key){
        KVPair<K,V> p(key);
        p = pairs.remove(p);
        return p.value;
    }
    /**Método que retorna el valor del KVPair de la llave que se pasa como parámetro**/
    V getValue(K key){
        KVPair<K,V> p(key);
        p = pairs.find(p);
        return p.value;
    }
     /**Método que asigna el valor que se pasa como parámetro a la llave que se pasa como parámetro**/
    void setValue(K key, V value){
        KVPair<K, V> p(key, value);
        pairs.remove(p);
        pairs.insert(p);
    }
    /**Método que retorna si un elemento se encuentra en el diccionario mediante su llave asociada**/
    bool contains(K key){
        KVPair<K, V> p(key);
        return pairs.contains(p);
    }
    /**Método que retorna un puntero a una lista con las llaves de los elementos del diccionario**/
    List<K>* getKeys(){
        auto elements = pairs.getElements();
        List<K>* keys = new DLinkedList<K>();
        for (elements->goToStart(); !elements->atEnd(); elements->next()){
            auto p = elements->getElement();
            keys->append(p.key);
        }
        delete elements;
        return keys;
    }
     /**Método que retorna un puntero a una lista con los valores de los elementos del diccionario**/
    List<V>* getValues(){
        auto elements = pairs.getElements();
        List<V>* values = new DLinkedList<V>();
        for(elements->goToStart(); !elements->atEnd(); elements->next()){
            auto p = elements->getElement();
            values->append(p.value);
        }
        delete elements;
        return values;
    }
     /**Método que devuelve el tamaño del diccionario**/
    int getSize(){
        return pairs.getSize();
    }
};

#endif // AVLDICTIONARY_H
