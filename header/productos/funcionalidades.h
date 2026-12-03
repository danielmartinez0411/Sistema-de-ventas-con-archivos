#pragma once
#include <string>
#include <productos/productos.h>

namespace productos{

    namespace funcionalidades{

        int obtenerIdConNombre(const std::string& nombreProducto);

        Producto obtenerProductoConNombre(const std::string& nombreProducto);


    }




}