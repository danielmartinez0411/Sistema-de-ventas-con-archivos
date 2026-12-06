#pragma once
#include "articulos/articulos.h"
#include <string>

namespace articulos{


    namespace persistencia{

        bool inicializarArchivo(const int& ventaID);

        bool agregarArticuloAVenta(const int& ventaID,const Articulo& articulo);

        void mostrarArticulos(const int& ventaID);

        void mostrarArticulos(const int& ventaID,const int& articuloID);

        bool modificarArticuloArchivo(const int& ventaID,const int& articuloID, const std::string& modificacion, const CAMPO& campo);

        bool eliminarArticuloArchivo(const int& ventaID,const int& articuloID);

        bool validarExistencia(const int& ventaID,const int& articuloID);

        std::string modificarSwitch(const Articulo& articulo,const std::string& modificacion, const CAMPO& campo);
        

    }


}