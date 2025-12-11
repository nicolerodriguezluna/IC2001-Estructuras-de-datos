#ifndef LIST_H
#define LIST_H
#include <string>

/**
Clase implementada por Mauricio Avilés.
Esta es una clase abstracta que va funcionar como base para distintas
implementaciones (ArrayList y DLinkedList).
Define los métodos que se especifican en cada implementación.
Almacena tipos de datos genéricos.
**/

/**Definición de dato genérico**/
template <typename E>
class List{

/**Definición de métodos privados**/
private:
    /**Constructor de asignación**/
    void operator =(const List &obj){}
    /**Constructor de copia**/
    List(const List &obj){}
public:
    /**Constructor default**/
    List(){}
    /**Destructor**/
    virtual ~List(){}

    /**Definición de métodos sin implementación para realizarla en sus hijos**/
    virtual void insert(E element) = 0;
    virtual void append(E element) = 0;
    virtual E remove() = 0;
    virtual void clear() = 0;
    virtual E getElement() = 0;
    virtual void goToStart() = 0;
    virtual void goToEnd() = 0;
    virtual void goToPos(int pos) = 0;
    virtual void previous() = 0;
    virtual void next() = 0;
    virtual bool atStart() = 0;
    virtual bool atEnd() = 0;
    virtual int getPos() = 0;
    virtual int getSize() = 0;
    virtual void print() = 0;
    virtual bool contains(E element) = 0;
};

#endif // LIST_H
