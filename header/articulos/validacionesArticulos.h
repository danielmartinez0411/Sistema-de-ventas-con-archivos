#pragma once
#include <articulos/articulos.h>
#include <productos/productos.h>

namespace articulos {

namespace validaciones {

bool cantidadValida(const int &productoID, const int &cantidadProducto);

bool precioValido(const int &productoID, const float &precio);

bool validarArticulo(const Articulo &articulo);

}

}
