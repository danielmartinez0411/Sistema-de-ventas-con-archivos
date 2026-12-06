#pragma once
#include "articulos/articulos.h"

namespace articulos{


    namespace validacionesSemanticas{

        template <class T>
        bool valorValido(const T& cantidad);

        bool estadoValido(const ESTADO& estado);

    }



}