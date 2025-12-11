#ifndef NODE_H
#define NODE_H
/**Clase Node
Implementada por Mauricio Avilés**/
template <typename E>
class Node{
public:
    /**Atributos públicos de la clase**/
    E element;
    Node<E>* next;
   /**Constructor de la clase**/
    Node(E element, Node<E>* next = nullptr){
        this->element = element;
        this->next = next;
    }
    /**Sobrecarga del constructor**/
    Node(Node<E>* next = nullptr){
        this->next = next;
    }
};

#endif // NODE_H
