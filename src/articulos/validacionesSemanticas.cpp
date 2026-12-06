#include <articulos/validacionesSemanticas.h>
#include <articulos/articulos.h>


template <class T>
bool articulos::validacionesSemanticas::valorValido(const T& cantidad){


    return (cantidad > 0) ? true : false;
}

bool articulos::validacionesSemanticas::estadoValido(const ESTADO& estado){
    return (estado == ESTADO::detalle || estado == ESTADO::mayoreo) ? true : false;
}