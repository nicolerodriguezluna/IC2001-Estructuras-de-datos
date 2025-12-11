/**Includes necesarios para el funcionamiento del main**/
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Grafo.h"
using namespace std;
/**
Instituto Tecnológico de Costa Rica.
Proyecto Programado 1 - Laberintos.
Integrantes: Jeffrey Leiva, Lucas Oviedo y Tamara Rodríguez.
**/
int main()
{
    int filas = 6;
    int columnas = 6;
    int tiempoPrimerNivel = 600;
    bool gameLoop = true;
    while(gameLoop){
        //Ventana
        sf::RenderWindow window(sf::VideoMode(450, 450), "Laberinto",sf::Style::Close | sf::Style::Resize);
        float largo = window.getSize().x;
        float ancho = window.getSize().y;

        //Creacion Grafo
        Grafo *Laberinto = new Grafo(columnas,filas);
        LinkedList<int>* grafo = Laberinto->crearVacia();
        int generarRandom = rand()%3;
        if(generarRandom==0)
           grafo =  Laberinto->generarDFS(rand()%(filas*columnas),grafo);
        if(generarRandom==1)
            grafo = Laberinto->BFS(rand()%(filas*columnas),grafo);
        if(generarRandom==2)
            grafo = Laberinto->Kruskal(grafo);
        bool*objetosLista = Laberinto->nodosConObjetos();
        int objetosLaberinto = Laberinto->cantidadObjetos();
        //Direcciones y distancias
        float largoCamino = (largo/filas)/3.f;
        float anchoCamino = (largo/columnas)/3.f;
        float distancia_x = largo/filas;
        float distancia_y = ancho/columnas;
        float origen_x = 0.0;
        float origen_y = 0.0;
        float origenConexionH_x = -largoCamino;
        float origenConexionH_y = -anchoCamino;
        float origenConexionV_x = -anchoCamino;
        float origenConexionV_y = -largoCamino;


        //Figuras
        sf::CircleShape*objetos = new sf::CircleShape[filas*columnas]; //Circulos para objetos
        sf::RectangleShape *rectangulos = new sf::RectangleShape[filas*columnas]; //Rectangulos
        sf::RectangleShape *conexionesLaberinto = new sf::RectangleShape[99999]; //Conexiones laberinto
        sf::RectangleShape conexionHorizontal(sf::Vector2f(distancia_x-largoCamino, anchoCamino)); //Conexiones horizontales
        sf::RectangleShape conexionVertical(sf::Vector2f(largoCamino,distancia_y-anchoCamino)); //Conexiones verticales
        sf::RectangleShape camino(sf::Vector2f(largoCamino,anchoCamino)); //Nodo (cuadros azules)
        sf::CircleShape points(largoCamino/4.f); //Objetos
        //Colores
        conexionHorizontal.setFillColor(sf::Color::Blue);
        conexionVertical.setFillColor(sf::Color::Blue);
        camino.setFillColor(sf::Color::Blue);
        points.setFillColor(sf::Color::Yellow);
        int pos = -1;
        int index = 0;
        for(int i = 0;i<filas;i++){
            for(int j = 0;j<columnas;j++){
                camino.setOrigin(sf::Vector2f(origen_x,origen_y));
                pos++;
                rectangulos[pos] = camino;
                if(objetosLista[pos]){
                    points.setOrigin(sf::Vector2f(origen_x,origen_y));
                    objetos[pos] = points;
                }
                if(grafo[pos].contains(pos+1)){ //Derecha
                    conexionHorizontal.setOrigin(origen_x - largoCamino, origen_y);
                    conexionesLaberinto[index] = conexionHorizontal;
                    index++;
                    }
                if(grafo[pos].contains(pos-1)){ //Izquierda
                    conexionHorizontal.setOrigin(origen_x + largoCamino, origen_y);
                    conexionesLaberinto[index] = conexionHorizontal;
                    index++;
                    }
                if(grafo[pos].contains(pos+filas)){ //Abajo
                    conexionVertical.setOrigin(origen_x, origen_y - anchoCamino);
                    conexionesLaberinto[index] = conexionVertical;
                    index++;
                    }
                if(grafo[pos].contains(pos-filas)){ //Arriba
                    conexionVertical.setOrigin(origen_x, origen_y + anchoCamino);
                    conexionesLaberinto[index] = conexionVertical;
                    index++;
                    }
                origen_x -= distancia_x;
                origenConexionH_x -= distancia_x;
                origenConexionV_x -= distancia_x;
            }
            origen_y -= distancia_y;
            origen_x = 0.0;
            origenConexionH_y -= distancia_y;
            origenConexionH_x = -50;
            //
            origenConexionV_y -= distancia_y;
            origenConexionV_x = -20;
        }
        window.clear();
        sf::Clock reloj;
        while (window.isOpen())
        {
            sf::Event evnt;
            while (window.pollEvent(evnt))
            {
                if(evnt.type)
                {
                    if(sf::Event::Closed){
                        window.close();
                        gameLoop = false;
                    }
                    if(sf::Event::Resized){
                        //std::cout << evnt.size.width << evnt.size.height << std::endl;
                    }
                }

            }
            sf::Time tiempo = reloj.getElapsedTime();
            if(tiempo.asSeconds()>tiempoPrimerNivel){
                gameLoop = false;
                window.close();
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)){
                Laberinto->moverIzquierda(grafo);
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
                Laberinto->moverDerecha(grafo);
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
                Laberinto->moverArriba(grafo);
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)){
                Laberinto->moverAbajo(grafo);
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C)){
                int segundos = 5;
                sf::Clock mostrarCamino;
                sf::Time segundosDos = mostrarCamino.getElapsedTime();
                while(segundosDos.asSeconds()<segundos){
                    int*rutaMasCorta = Laberinto->SPF(Laberinto->nodoActual,grafo);
                    bool* nodes = new bool[filas*columnas];
                    for(int i = 0;i<filas*columnas;i++){
                        nodes[i]= false;
                    }
                    int ending = Laberinto->nodoFinal;
                    while(ending!= Laberinto->nodoActual){
                        int node = rutaMasCorta[ending];
                        nodes[node] = true;
                        ending = node;
                    }
                    for(int i =0;i<99999;i++){
                    window.draw(conexionesLaberinto[i]);
                    }
                    for(int i = 0;i<filas*columnas;i++){
                        if(nodes[i]){
                            rectangulos[i].setFillColor(sf::Color::Magenta);
                        }
                        window.draw(rectangulos[i]);
                    }
                    window.display();
                    segundosDos = mostrarCamino.getElapsedTime();
                }
                mostrarCamino.restart();
                tiempoPrimerNivel-=5;

            }
            for(int i = 0;i<filas*columnas;i++){
                if(i==Laberinto->nodoActual&&objetosLista[i]){
                    objetosLista[i] = false;
                    objetosLaberinto--;
                }
                if(Laberinto->nodoActual==Laberinto->nodoFinal&&objetosLaberinto==0){
                    window.close();
                }
                if(i==Laberinto->nodoActual){
                    rectangulos[i].setFillColor(sf::Color::Red);
                }
                else{
                    rectangulos[i].setFillColor(sf::Color::Blue);
                }
            }
            for(int i =0;i<99999;i++){
                window.draw(conexionesLaberinto[i]);
            }
            for(int i =0;i<filas*columnas;i++){
                if(i==Laberinto->nodoFinal){
                    rectangulos[i].setFillColor(sf::Color::Cyan);
                }
                window.draw(rectangulos[i]);
                if(objetosLista[i])
                    window.draw(objetos[i]);
            }
            window.display();
            window.clear();

        }
        reloj.restart();
        tiempoPrimerNivel-=30;
        filas++;
        columnas++;
   }
}
