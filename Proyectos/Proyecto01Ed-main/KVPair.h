#ifndef KVPAIR_H
#define KVPAIR_H
/**
Clase implementada por Mauricio Avilés.
Es una estructura que almacena dos tipos de datos génericos.
Uno correspondiente a una llave y otra al valor de esa llave.
Esta clase se va utilizar en los diccionarios.
**/
using namespace std;

/**Definición de datos genéricos**/
template <typename K, typename V>
class KVPair{
/**Definición de atributos públicos**/
public:
    K key;
    V value;

    /**Constructor default**/
    KVPair(K key, V value){
        this->key = key;
        this->value = value;
    }
    /**Constructor sobrecargado**/
    KVPair (){}
    KVPair(K key){
        this->key = key;
    }
    /**Constructor de copia**/
    KVPair(const KVPair<K, V>& obj){
        key = obj.key;
        value = obj.value;
    }
    /**Constructor de asignación**/
    void operator =(const KVPair<K, V>& obj){
        key = obj.key;
        value = obj.value;
    }
    /**Comparador de igualdad**/
    bool operator ==(const KVPair<K,V>& obj){
        return (key==obj.key&&value==obj.value);

    }
    /**Comparador de diferencia**/
    bool operator !=(const KVPair<K,V>& obj){
        return key != obj.key;
    }
    /**Comparador menor e igual**/
    bool operator <=(const KVPair<K,V>& obj){
        return key <= obj.key;
    }
    /**Comparador menor**/
    bool operator <(const KVPair<K,V>& obj){
        return key < obj.key;
    }
    /**Comparador mayor e igual**/
    bool operator >=(const KVPair<K,V>& obj){
        return key >= obj.key;
    }
    /**Comparador mayor**/
    bool operator >(const KVPair<K,V>& obj){
        return key > obj.key;
    }
};
    /**Operador para permitir la impresión de datos KVPair**/
    template <typename K, typename V>
    ostream& operator <<(ostream& os, const KVPair<K, V>& p){
        os << "(" << p.key << ", " << p.value << ")";
        return os;
}

#endif // KVPAIR_H
