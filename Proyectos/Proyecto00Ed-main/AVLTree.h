#ifndef AVLTREE_H
#define AVLTREE_H

/**Includes necesarios para el funcionamiento de la clase**/
#include <stdexcept>
#include "BSTNode.h"
#include "DLinkedList.h"
#include <iostream>


using namespace std;
/**Clase AVLtree
Creada por Mauricio Avilés**/
template <typename E>
class AVLTree{
private:
    /**Atributo privado de la clase**/
    BSTNode<E> *root;
    /**Método auxiliar para insertar un elemento**/
    BSTNode<E>* insertAux(BSTNode<E>*current,E element){
        if(current==nullptr)
            return new BSTNode<E>(element);
        // si el arbol no permite valores repetidos.
        if(current->element==element)
            throw runtime_error("Duplicated key.");
        if(element < current->element){
            current->left = insertAux(current->left,element);
            return rebalanceLeft(current);
        }else {
            current->right = insertAux(current->right,element);
            return rebalanceRight(current);
        }
    }
    /**Método auxiliar para encontrar un elemento**/
    E findAux(BSTNode<E>*current,E element){
        if(current==nullptr)
            throw runtime_error("Element not found.");
        if(current->element == element)
            return current->element;
        if(element <  current->element)
            return findAux(current->left,element);
        else
            return findAux(current->right,element);
    }
    /**Método auxiliar para borrar un elemento**/
    BSTNode<E>* removeAux(BSTNode<E>*current,E element,E*result){
        if(current==nullptr)
            throw runtime_error("Element not found.");
        if(element < current->element){
            current->left = removeAux(current->left,element,result);
            return rebalanceRight(current);
        }
        if(element > current->element){
            current->right = removeAux(current->right,element,result);
            return rebalanceLeft(current);
        }else{
            *result = current->element;
            if(current->childrenCount()==0){
                delete current;
                return nullptr;
            }
            if(current->childrenCount() == 1){
                auto child = current->getUniqueChild();
                delete current;
                return child;
            }else{//tiene dos hijos
                BSTNode<E>*successor = getSuccessor(current);
                swap(current,successor);
                current->right = removeAux(current->right,element,result);
                return rotateLeft(current);
                //buscar el sucesor
                //intercambiar con el sucesor
                //eiminar el sucesor
            }

        }
    }
    /**Método que obtiene el sucesor de un nodo**/
    BSTNode<E>* getSuccessor(BSTNode<E>* current){
        BSTNode<E>*successor = current->right;
        while(successor->left!=nullptr)
          successor = successor->left;
        return successor;
    }
    /**Método que intercambia dos elementos**/
    void swap(BSTNode<E>*node1, BSTNode<E>*node2){
        E temp = node1->element;
        node1->element = node2->element;
        node2->element = temp;
    }
    /**Método auxiliar para ver si el árbol contiene un elemento**/
    bool containsAux(BSTNode<E>*current, E element){
        if(current==nullptr)
            return false;
        if(element==current->element)
            return true;
        if(element < current->element)
            return containsAux(current->left,element);
        else
            return containsAux(current->right,element);
    }
    /**Método auxiliar para limpiar el árbol**/
    void clearAux(BSTNode<E>* current){
        if(current==nullptr)
            return;
        clearAux(current->left);
        clearAux(current->right);
        delete current;
    }
    /**Método auxiliar que devuelve todos los elementos del árbol**/
    void getElementsAux(BSTNode<E>*current, List<E>* elements){
        if(current==nullptr)
            return;
        getElementsAux(current->left,elements);
        elements->append(current->element);
        getElementsAux(current->right,elements);
    }
    /**Método que nos retorna el tamaño del árbol**/
    int getSizeAux(BSTNode<E>*current){
        if(current==nullptr)
            return 0;
        return 1+getSizeAux(current->left) + getSizeAux(current->right);
    }
    /**Método que realiza el rebalanceo en el lado izquierdo del árbol**/
    BSTNode<E>* rebalanceLeft(BSTNode<E>*current){
        int leftHeight = height(current->left);
        int rightHeight = height(current->right);
        if(leftHeight-rightHeight > 1){
            int llh = height(current->left->left);
            int lrh = height(current->left->right);
            if(llh >= lrh)
               return rotateRight(current);
            else{
                current->left = rotateLeft(current->left);
                return rotateRight(current);
            }
        }
        return current;
    }
     /**Método que realiza el rebalanceo en el lado derecho del árbol**/
    BSTNode<E>* rebalanceRight(BSTNode<E>*current){
        int rightHeight = height(current->right);
        int leftHeight = height(current->left);
        if(rightHeight-leftHeight > 1){
            int rrh = height(current->right->right);
            int rlh = height(current->right->left);
            if(rrh >= rlh)
               return rotateLeft(current);
            else{
                current->right = rotateRight(current->right);
                return rotateLeft(current);
            }
        }
        return current;
    }
     /**Método que realiza una rotación simple hacia la derecha**/
    BSTNode<E>* rotateRight(BSTNode<E>* current){
        if(current==nullptr)
            throw runtime_error("Can't rotate right on null pointer");
        if(current->left==nullptr)
            throw runtime_error("Can't rotate right with null left child.");
        BSTNode<E>*temp = current->left;
        current->left = temp->right;
        temp->right = current;
        return temp;
    }
    /**Método que realiza una rotación simple hacia la izquierda**/
    BSTNode<E>* rotateLeft(BSTNode<E>* current){
        if(current==nullptr)
            throw runtime_error("Can't rotate right on null pointer");
        if(current->right==nullptr)
            throw runtime_error("Can't rotate right with null left child.");
        BSTNode<E>*temp = current->right;
        current->right = temp->left;
        temp->left = current;
        return temp;
    }
    /***Método que retorna la altura del árbol**/
    int height(BSTNode<E>* current){
        if(current==nullptr)
            return 0;
        int leftHeight = height(current->left);
        int rightHeight = height(current->right);
        return (leftHeight > rightHeight ? leftHeight+1 : rightHeight+1);
    }
public:
    /**Constructor de la clase**/
    AVLTree(){
        root = nullptr;
    }
    /**Destructor de la clase**/
    ~AVLTree() {
        clear();
    }
    /**Método que inserta un elemento en el árbol**/
    void insert(E element){
        root = insertAux(root,element);
    }
    /**Método que permite encontrar un elemento en el árbol**/
    E find(E element){
        E result;
        result = findAux(root,element);
        return result;
    }
    /**Método que permite eliminar un elemento del árbol**/
    E remove(E element){
        E result;
        root = removeAux(root,element,&result);
        return result;
    }
    /**Método que limpia el árbol**/
    void clear(){
        clearAux(root);
        root = nullptr;
    }
    /**Método que retorna un puntero a una lista con los elementos del árbol**/
    List<E>* getElements(){
        List<E>* elements = new DLinkedList<E>();
        getElementsAux(root,elements);
        return elements;
    }
    /**Método que devuelve el tamaño del árbol**/
    int getSize(){
        return getSizeAux(root);
    }
    /**Método que devuelve si el árbol contiene o no un elemento**/
    bool contains(E element){
        return containsAux(root,element);
    }
};

#endif // AVLTREE_H
