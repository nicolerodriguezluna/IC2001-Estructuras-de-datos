#ifndef GRAFO_H
#define GRAFO_H
/**Includes necesarios para el funcionamiento de la clase.**/
#include "KVPair.h"
#include "LinkedList.h"
#include <cstdlib>
/**Clase Grafo.
La clase Grafo fue creada por Lucas y modificada por
los integrantes del equipo Jeffrey y Tamara.
**/
using namespace std;
class Grafo{
private:
    void operator =(const Grafo &other){}
    Grafo(const Grafo &other){}
    LinkedList<KVPair<int,int>> *listaConexiones;
    LinkedList<int>* listaAdyacencia;
    int filas;
    int columnas;
/**Método que permite llenar el grafo.**/
    void llenar(){
        int j = 0;
        while(j!=filas*columnas){
           for(int i = 1; i<columnas; i++){
                listaAdyacencia[j].append(j+1);
                j++;
                listaAdyacencia[j].append(j-1);
           }
           j++;
        }
        int h = 0;
        while(h!=columnas){
            int k = h;
            for(int i = 1; i<filas;i++){
                listaAdyacencia[k].append(k+columnas);
                k+=columnas;
                listaAdyacencia[k].append(k-columnas);
            }
            h++;
        }
    }
/**Método que permite llenar las conexiones del grafo.**/
    void llenarConexiones(){
        int j = 0;
        while(j!=filas*columnas){
           for(int i = 1; i<columnas; i++){
                KVPair<int,int> p(j, j+1);
                listaConexiones->append(p);
                j++;
           }
           j++;
        }
        int h = 0;
        while(h!=columnas){
            int k = h;
            for(int i = 1; i<filas;i++){
                KVPair<int,int> p3(k, k+columnas);
                listaConexiones->append(p3);
                k+=columnas;
            }
            h++;
        }
    }
/**Método que regula el algoritmo de Dijkstra.**/
    bool checkDefinitivos(bool*definitivos){
        for(int i = 0;i<filas*columnas;i++){
            if(!definitivos[i])
                return true;
        }
        return false;
    }
/**Método auxiliar del algoritmo de Dijkstra.**/
    int nuevoDefinitivo(bool*definitivos,int*distancias){
        int menor = 37757;
        int newStart = 0;
        for(int j = 0;j<filas*columnas;j++){
            if((!definitivos[j])&&menor>distancias[j]){
                menor = distancias[j];
                newStart = j;
            }
        }
        return newStart;
    }

public:
    int nodoActual;
    int nodoFinal;
    int objetosLaberinto;
    Grafo(int filas, int columnas){
        this->filas = filas;
        this->columnas = columnas;
        listaAdyacencia = new LinkedList<int>[filas*columnas];
        listaConexiones = new LinkedList<KVPair<int,int>>;
        llenar();
        llenarConexiones();
        nodoActual = 0;
        nodoFinal = (filas*columnas)-1;
        objetosLaberinto = 0;
    }
    ~Grafo(){
        delete [] listaAdyacencia;
        delete [] listaConexiones;
    }
/**Método que retorna las filas.**/
    int getFilas(){
        return filas;
    }
/**Método que retorna las columnas.**/
    int getColumnas(){
        return columnas;
    }
/**Método que imprime la lista de adyacencia.**/
    void printAdyacencia(){
       for(int i = 0;i<filas*columnas;i++){
        listaAdyacencia[i].print();
        }
    }
/**Método que imprime las conexiones.**/
    void printConexiones(){
       listaConexiones->print();
    }
/**Método que crea un grafo vacío.**/
    LinkedList<int>* crearVacia(){
        LinkedList<int>* listaVacia = new LinkedList<int>[filas*columnas];
        return listaVacia;
    }
/**Método auxiliar del algoritmo que genera los grafos DFS.**/
    LinkedList<int>* generarDFSAux(int start,LinkedList<int>*subgrafo,bool*visitados){
        visitados[start] = true;
        while(verifyNeighbor(visitados,start)){
            listaAdyacencia[start].goToPos(rand()%listaAdyacencia[start].getSize());
            int randomTwo = listaAdyacencia[start].getElement();
            if(!visitados[randomTwo]){
                subgrafo[start].append(randomTwo);
                subgrafo[randomTwo].append(start);
                generarDFSAux(randomTwo,subgrafo,visitados);
            }
        }
        return subgrafo;
    }
/**Método que genera un grafo a partir de DFS.**/
    LinkedList<int>* generarDFS(int start,LinkedList<int>*subgrafo){
        bool*visitados = new bool[filas*columnas];
        for(int i = 0;i<filas*columnas;i++){
            visitados[i] = false;
        }
        subgrafo = generarDFSAux(start,subgrafo,visitados);
        agregarArcos(subgrafo);
        return subgrafo;
    }
/**Método que verifica si algén vecino no ha sido visitado.**/
    bool verifyNeighbor(bool*visitados,int start){
        for(listaAdyacencia[start].goToStart();!listaAdyacencia[start].atEnd();listaAdyacencia[start].next()){
            if(!visitados[listaAdyacencia[start].getElement()])
                return true;
        }
        return false;
    }
/**Método de generación de BFS.**/
    LinkedList<int>*BFS(int start, LinkedList<int>*subgrafo){
        bool*visitados = new bool[filas*columnas];
        for(int i = 0;i<filas*columnas;i++){
            visitados[i] = false;
        }
        LinkedList<int>* nodeList = new LinkedList<int>;
        visitados[start] = true;
        nodeList->append(start);
        while(!nodeList->isEmpty()){
            for(listaAdyacencia[start].goToStart();!listaAdyacencia[start].atEnd();listaAdyacencia[start].next()){
                int nextNode = listaAdyacencia[start].getElement();
                if(!visitados[nextNode]){
                    visitados[nextNode] = true;
                    subgrafo[start].append(nextNode);
                    subgrafo[nextNode].append(start);
                    nodeList->append(nextNode);
                }
            }
            nodeList->goToPos(rand()%nodeList->getSize());
            start = nodeList->remove();
        }
        agregarArcos(subgrafo);
        return subgrafo;
    }
/**Método que implementa el algoritmo de Dijkstra.**/
    int*SPF(int start,LinkedList<int>*subgrafo){
        bool*definitivos = new bool[filas*columnas];
        int* rutas = new int[filas*columnas];
        int*distancias = new int[filas*columnas];
        for(int i = 0;i<filas*columnas;i++){
            distancias[i] = 37757;
        }
        for(int i = 0;i<filas*columnas;i++){
            definitivos[i] = false;
        }
        for(int i = 0;i<filas*columnas;i++){
            rutas[i] = start;
        }
        definitivos[start] = true;
        distancias[start] = 0;
        while(checkDefinitivos(definitivos)){
            for(subgrafo[start].goToStart();!subgrafo[start].atEnd();subgrafo[start].next()){
                int node = subgrafo[start].getElement();
                if(!definitivos[node]){
                    if(distancias[start]+1 < distancias[node]){
                        distancias[node] = distancias[start]+1;
                        rutas[node] = start;
                    }
                }
            }
            start = nuevoDefinitivo(definitivos,distancias);
            definitivos[start] = true;
        }
        return rutas;
    }
/**Método que retorna el tamaño de las listas de conexiones.**/
    int sizeConexiones(){
        return listaConexiones->getSize();
    }
/**Método que implementa el algoritmo de Kruskal.**/
    LinkedList<int>*Kruskal(LinkedList<int>*subgrafo){
        int*conjuntos = new int[filas*columnas];
        for(int i =0;i<filas*columnas;i++){
            conjuntos[i] = i;
        }
        while(!listaConexiones->isEmpty()){
            int indiceAleatorio = rand()%(listaConexiones->getSize());
            listaConexiones->goToPos(indiceAleatorio);
            KVPair<int,int>p = listaConexiones->getElement();
            int nodeOne = p.key;
            int nodeTwo = p.value;
            if(conjuntos[nodeOne]!=conjuntos[nodeTwo]){
                subgrafo[nodeOne].append(nodeTwo);
                subgrafo[nodeTwo].append(nodeOne);
                for(int i =0;i<filas*columnas;i++){
                    if(conjuntos[i]==nodeTwo){
                        conjuntos[i] = conjuntos[nodeOne];
                    }
                }
            }
            listaConexiones->remove();
        }
        agregarArcos(subgrafo);
        return subgrafo;
    }
/**Método que permite moverse a la derecha.**/
    void moverDerecha(LinkedList<int>*subgrafo){
        if(subgrafo[nodoActual].contains(nodoActual+1)){
            nodoActual += 1;
        }
    }
/**Método que permite moverse a la izquierda.**/
    void moverIzquierda(LinkedList<int>*subgrafo){
        if(subgrafo[nodoActual].contains(nodoActual-1)){
            nodoActual -= 1;
        }
    }
/**Método que permite moverse hacia abajo.**/
    void moverAbajo(LinkedList<int>*subgrafo){
        if(subgrafo[nodoActual].contains(nodoActual+columnas)){
            nodoActual += columnas;
        }
    }
/**Método que permite moverse hacia arriba.**/
    void moverArriba(LinkedList<int>*subgrafo){
        if(subgrafo[nodoActual].contains(nodoActual-columnas)){
            nodoActual -= columnas;
        }
    }
/**Método que genera una cantidad de objetos a partir de multiplicar la cantidad de nodos por un porcentaje (0.50).
    Crea un arreglo con el tamaño igual a la cantidad de nodos. Recorre el arreglo agregando falso por cada posición que
    representa al nodo. Luego obtiene nodos de manera aleatoria y los coloca en true para representar que en ese nodo
    existe un objeto**/
    bool*nodosConObjetos(){
        float cantidadNodos = filas*columnas;
        float porcentaje = 0.50;
        objetosLaberinto = (int)(cantidadNodos*porcentaje);
        int contador = 0;
        bool*objetosLista = new bool[filas*columnas];
        for(int i = 0;i<filas*columnas;i++){
            objetosLista[i] = false;
        }
        while(contador!=objetosLaberinto){
            int randNode = rand()%(filas*columnas);
            if(!objetosLista[randNode]){
                objetosLista[randNode] = true;
                contador++;
            }
        }
        return objetosLista;
    }

/**Método que retorna la cantidad de objetos que existen en el laberinto.
Devuelve el atributo privado utilizado con este objetivo**/

    int cantidadObjetos(){
        return this->objetosLaberinto;
    }
/**Método que agrega arcos extra al laberinto.**/
    void agregarArcos(LinkedList<int>*subgrafo){
        float porcentaje = 0.05;
        int arcosExtra = (int)(porcentaje*filas*columnas);
        int contador = 0;
        while(contador!=arcosExtra){
            int nodo = rand()%(filas*columnas);
            int pos = rand()%(listaAdyacencia[nodo].getSize());
            listaAdyacencia[nodo].goToPos(pos);
            int arc = listaAdyacencia[nodo].getElement();
            if(!subgrafo[nodo].contains(arc)){
                subgrafo[nodo].append(arc);
                subgrafo[arc].append(nodo);
                contador++;
            }
        }
    }


};

#endif // GRAFO_H
