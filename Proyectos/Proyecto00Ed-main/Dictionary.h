#ifndef DICTIONARY_H
#define DICTIONARY_H
/**Includes necesarios para el funcionamiento de la clase**/
#include "List.h"
/**Clase abstracta Dictionary
Implementada por Mauricio Avilés**/
template <typename K, typename V>
class Dictionary{
private:
    /**Métodos de asignación y copia**/
    void operator =(const Dictionary<K, V> &obj){}
    Dictionary(const Dictionary<K, V> &obj){}

public:
    /**Métodos virtuales de la clase**/
    Dictionary() {}
    virtual ~Dictionary() {}
    /**Método de inserción**/
    virtual void insert(K key, V value) = 0;
    /**Método para remover un elemento**/
    virtual V remove(K key) = 0;
    /**Método para retornar el valor de un elemento**/
    virtual V getValue(K key) = 0;
    /*Método para asignar el valor de un elemento**/
    virtual void setValue(K key, V value) = 0;
    /*Método para verificar si se ecnuentra un elemento**/
    virtual bool contains(K key) = 0;
    /*Método para devuelve todas las llaves del diccionario**/
    virtual List<K>* getKeys() = 0;
    /*Método para devuelve todos los valores del diccionario**/
    virtual List<V>* getValues() = 0;
    /*Método para devuelve el tamaño del diccionario**/
    virtual int getSize() = 0;

};

#endif // DICTIONARY_H
