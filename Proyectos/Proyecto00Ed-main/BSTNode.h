#ifndef BSTNODE_H
#define BSTNODE_H

/**
Clase implementada por Mauricio Avilés.
Estructura que representa a cada nodo de un árbol de búsqueda binaria.
Utiliza un dato genérico para el elemento.
Esta clase se implementa en el AVLTree.
**/

/**Definición de dato genérico**/
template <typename E>
class BSTNode{
/**Definición de datos y métodos públicos**/
public:
    E element;
    BSTNode<E>* left;
    BSTNode<E>* right;

    /**Constructor default**/
    BSTNode(E element){
        this->element = element;
        left = nullptr;
        right = nullptr;
    }
    /**Destructor**/
    ~BSTNode(){}

    /**Devuelve la cantidad de hijos que el nodo, sumando los encontrados en su hijo
    derecho e izquierdo**/
    int childrenCount(){
        return (left ==nullptr? 0 : 1) + (right == nullptr? 0 : 1);
    }
    /**Devuelve el hijo que se encuentre**/
    BSTNode<E>* getUniqueChild(){
        return left == nullptr? right : left;
    }

};

#endif // BSTNODE_H
