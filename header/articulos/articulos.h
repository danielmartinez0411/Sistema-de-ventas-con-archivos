#pragma once
#include <string>
#include <iostream>
#include <productos/productos.h>

namespace articulos{

    enum class CAMPO{
        cantidad,
        precio,
        estado
    };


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
        float subTotal;
        ESTADO estado;

            Articulo(){
                id = -1;
                nombreProducto = "";
                cantidad = 0;
                precio = 0;
                estado = ESTADO::cancelado;
            }


            Articulo(const productos::Producto& producto, const int& can, const float& prec, const float& subT, const ESTADO& artEstado){
                id = producto.id;
                nombreProducto = producto.nombre;
                cantidad = can;
                precio = prec;
                subTotal = subT;
                estado = artEstado;
            }


    };




}