#ifndef FILEDRIVER_H
#define FILEDRIVER_H

/**Includes necesarios para el funcionamiento de la clase**/
#include <fstream>
#include <ostream>
#include <stdexcept>
#include "DLinkedList.h"
#include "Trie.h"
#include <regex>
#include "MaxHeap.h"
#include "ArrayList.h"

using namespace std;
/**Clase fileDriver
La clase fileDriver fue creada por Lucas y modificada por los integrantes del equipo
**/
class fileDriver{
private:
    /**Atributos privados de la clase fileDriver**/
    void operator =(const fileDriver &other){} //asignacion
    fileDriver(const fileDriver &other){} //copia

    List<string>* fileLines;
    Trie* allWords;
    fstream file; //inicializar nuestro file
    string name; //nombre del documento
    Trie *ignorar;

public:
    /**Constructor de la clase , recibe el nombre del archivo **/
    fileDriver(string name){
        this->name = name; //this, es el que tenemos "propio"
        allWords = new Trie();
        fileLines = new ArrayList<string>(100000);
        ignorar = new Trie();
    }
    /**Destructor de la clase**/
    ~fileDriver(){
        delete fileLines;
        delete ignorar;
        delete allWords;
    }

    /**Método que retorna un string pasado a minúscula**/
    string pasarAMinuscula(string word){
        string newWord = "";
        for(unsigned int i =0; i<word.length();i++){
            if(!isspace(word[i])&&isalpha(word[i])){
                char c = tolower(word[i]);
                newWord+=c;
            }
        }
        return newWord;
    }
    /**Método que lee y almacena todo el documento en el Trie allWords**/
    void readAllDoc(){
        fstream archivo;
        archivo.open(name);
        string linea;
        string ArchiveName;
        while(!archivo){
            cout << "El archivo indicado no se encuentra" << endl;
            cout << "Porfavor ingrese un nombre de archivo" << endl;
            cin >> ArchiveName;
            this->name = ArchiveName;
            archivo.open(name);
        }
        int j = 0;
        while(getline(archivo, linea)){
            fileLines->append(linea);
            regex reg("[\\- \\? _ ¿ ¡ !\\{ \\} \\( \\) \\+ \\. \\, \\; \\\\\\\\ 0123456789 \\: \\<<]");
            linea = regex_replace(linea,reg, " ");
            istringstream iss(linea);
            for(string linea; iss>>linea;){
                linea = pasarAMinuscula(linea);
                if(!(linea=="")){
                    allWords->insert(linea,j);
                }
            }
            j++;
        }
      archivo.close();
     }

    /**Método que permite realizar la consulta de una palabra, imprime en pantalla
    los número de línea y la línea original en donde aparece la palabra**/
    void allLines(string word){
        if(!allWords->containsWord(word)){
            cout << "No se encuentra la palabra" << endl;
        }else{
            List<int>* lineNumbers = allLinesNums(word);
            DLinkedList<string>* linesWithNumbers = new DLinkedList<string>();
            for(lineNumbers->goToStart();!lineNumbers->atEnd();lineNumbers->next()){
                fileLines->goToPos(lineNumbers->getElement());
                int x = lineNumbers->getElement()+1;
                string s = to_string(x);
                cout << "#"+s+": "+fileLines->getElement() << endl;;
            }
            delete linesWithNumbers;
        }
    }
    /**Método que retorna un puntero a una lista de enteros con los números de línea donde se encuentra
    una palabra**/
    List<int>* allLinesNums(string word){
        return allWords->getAllLinesNums(word);
    }
    /**Método que se encarga de cargar las líneas a ignorar en el Trie ignorar**/
    void procesarIgnorar(){
        string linea;
        fstream archivo;
        archivo.open("ignorar.txt");
        while(getline(archivo,linea)){
            ignorar->insert(linea);
        }
        archivo.close();
    }
    /**Método que permite desplegar el top de palabras solicitado por el usuario**/
    void verTop(int n){
        MaxHeap<string, int> *top = new MaxHeap<string, int>();
        List<string> *words;
        words = allWords->getMatches("");
        for (words->goToStart();!words->atEnd(); words->next()){
            List<int>* lines = allWords->getAllLinesNums(words->getElement());
            int size = lines->getSize();
            if(!ignorar->containsWord(words->getElement())){
                top->insert(words->getElement(), size);
            }
        }
        if (n > top->getSize()){
            cout << "El número consultado es mayor que el top actual." << endl;
        }else{
            for (int i = 0; i < n; i++){
            cout << i+1 << ". " << top->removeFirst() << endl;
        }
        }
        delete top;
    }

    /**Método que imprime en pantalla las palabras que empiezan por el prefijo consultado.
    Imprime el número de línea y la línea original en el texto por cada palabra que empiece por el prefijo.
    Imprime la cantidad de veces que aparece la palabra **/
    void getPrefixMatches(string word){
         List<KVPair<string,TrieNode*>>* matching = allWords->getMatchesTwo(word);
         for(matching->goToStart();!matching->atEnd();matching->next()){
            KVPair<string,TrieNode*> element = matching->getElement();
            string line = element.key;
            TrieNode * p = element.value;
            List<int>* ap = p->getLinesNumbers();
            cout << "La palabra: " << line << " aparece " << ap->getSize() << " veces" << endl;
            for(ap->goToStart();!ap->atEnd();ap->next()){
                fileLines->goToPos(ap->getElement());
                int x = ap->getElement()+1;
                cout << "Línea # " << x << ":  " <<  fileLines->getElement() << endl;
            }

        }
        if(matching->getSize() == 0)
            cout << "No hay palabras con ese prefijo" << endl;
        delete matching;
    }

    /**Método que consulta las palabras por medio de la cantidad de letras especificada por el usuario,imprime
    en pantalla la palabra y la cantidad de veces que aparece**/
    void getLetterNumMatches(int numLetters){
         List<KVPair<string,int>>* matching = allWords->wordsPerNum(numLetters);
         for(matching->goToStart();!matching->atEnd();matching->next()){
            KVPair<string,int> element = matching->getElement();
            string line = element.key;
            int p = element.value;
            cout << "La palabra: " << line << " aparece " << p << " veces." << endl;
        }
         if(matching->getSize() == 0)
            cout << "No hay palabras con esa cantidad de letras" << endl;
        delete matching;
    }

    /**Método que agrega una palabra a Ignorar al trie de ignorar y al txt original**/
    void agregarPalabraIgnorar(string word){
        if(!ignorar->containsWord(word)){
            word = pasarAMinuscula(word);
            fstream archivo;
            ignorar->insert(word);
            archivo.open("ignorar.txt",ios::out | ios::app);
            archivo << "\n"+word;
            archivo.close();
        }else{
            cout << "La palabra ya se encuentra entre las palabras ignoradas" << endl;
        }
    }

    /**Método que borra una palabra del trie de ignorar y del txt original**/
    void borrarPalabraIgnorar(string word){
        bool exist = ignorar->containsWord(word);
        if(exist){
            word = pasarAMinuscula(word);
            ignorar->remove(word);
            List<string>*words = ignorar->getMatches("");
            fstream archivo;
            archivo.open("ignorar.txt",ios::out | ios::trunc);
            for(words->goToStart();!words->atEnd();words->next()){
                archivo << words->getElement()+"\n";
            }
            archivo.close();
            delete words;
        }else{
            cout << "La palabra no existe en el archivo ignorar.txt" << endl;
        }
    }


};

#endif // FILEDRIVER_H

