#pragma once
#include <string>
#include <iostream>
#include <productos/productos.h>
#include <ventas/ventas.h>

namespace articulos {

enum class CAMPO { cantidad, precio, estado };

enum class ESTADO { mayoreo, detalle, cancelado };

struct Articulo {
    int id;
    std::string nombreProducto;
    int cantidad;
    float precio;
    float subTotal;
    ESTADO estado;

    Articulo() {
        id = -1;
        nombreProducto = "";
        cantidad = 0;
        precio = 0;
        estado = ESTADO::cancelado;
    }

    Articulo(const productos::Producto &producto, const int &can, const float &prec,
             const float &subT, const ESTADO &artEstado) {
        id = producto.id;
        nombreProducto = producto.nombre;
        cantidad = can;
        precio = prec;
        subTotal = subT;
        estado = artEstado;
    }


    };

    class gestorArticulos {

      public:
        Articulo crearArticulo(const productos::Producto &producto, const ventas::Venta &venta,
                               const int &can, const ESTADO &artEstado);

        bool agregarArticuloAVenta(const ventas::Venta &venta, const Articulo &articulo);

        void mostrarArticulos(const ventas::Venta &venta);

        void mostrarArticulos(const ventas::Venta &venta, const int &articuloID);

        bool modificarArticuloEnVenta(const ventas::Venta &venta, const Articulo &articulo,
                                      const std::string &modificacion, const CAMPO &campo);

        bool eliminarArticuloEnVenta(const ventas::Venta &venta, const Articulo &articulo);
 

    };

};
