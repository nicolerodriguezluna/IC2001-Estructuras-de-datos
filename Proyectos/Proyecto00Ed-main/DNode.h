#ifndef DNODE_H
#define DNODE_H

/**Clase DNode
Implementada por Mauricio Avilés**/
template <typename E>
class DNode{
public:
    /**Atributos públicos de la clase**/
    E element;
    DNode<E>* next;
    DNode<E>* previous;
    /**Constructor de la clase**/
    DNode(E element, DNode<E>* next, DNode<E>* previous){
        this->element = element;
        this->next = next;
        this->previous = previous;
    }
    /**Sobrecarga del constructor**/
    DNode(DNode<E>* next, DNode<E>* previous){
        this->next = next;
        this->previous = previous;
    }
};

#endif // DNODE_H
