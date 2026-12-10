#include <articulos/validacionesArticulos.h>
#include <articulos/validacionesSemanticas.h>
#include <productos/productos.h>
#include <productos/validacionesProductos.h>
#include <productos/autenticacion.h>

bool articulos::validaciones::cantidadValida(const int &productoID, const int &cantidadProducto) {

    if (articulos::validacionesSemanticas::valorValido(cantidadProducto)) {

        productos::Producto nuevo;

        productos::gestorProducto gestor;

        gestor.buscarYObtenerProducto(productoID, nuevo);

        return (nuevo.cantidad >= cantidadProducto) ? true : false;

    } else {
        return false;
    }
}

bool articulos::validaciones::precioValido(const int &productoID, const float &precio) {

    if (articulos::validacionesSemanticas::valorValido(precio)) {

        productos::Producto nuevo;

        productos::gestorProducto gestor;

        gestor.buscarYObtenerProducto(productoID, nuevo);

        return (precio >= nuevo.costo) ? true : false;

    } else {
        return false;
    }
}

bool articulos::validaciones::validarArticulo(const Articulo &articulo) {

    bool productoExiste = productos::autenticacion::productoExiste(articulo.id);

    bool precioValido = articulos::validaciones::precioValido(articulo.id, articulo.precio);

    bool cantidadValida = articulos::validaciones::cantidadValida(articulo.id, articulo.cantidad);

    return productoExiste && precioValido && cantidadValida;
}
