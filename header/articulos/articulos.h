#pragma once
#include <string>
#include <iostream>

namespace articulos{

    enum class ESTADO{
        mayoreo,
        detalle,
        cancelado
    };



    struct Articulo{
        int id;
        std::string nombreProducto;
        int cantidad;
        float precio;
        ESTADO estado;

            Articulo(){
                id = -1;
                nombreProducto = "";
                cantidad = 0;
                precio = 0;
                estado = ESTADO::cancelado;
            }


    };




}