#include <productos/autenticacion.h>
#include <productos/persistenciaProductos.h>
#include <productos/productos.h>


bool productos::autenticacion::productoExiste(const int& productoID){

    productos::Producto nuevo;

    productos::gestorProducto gestor;

    gestor.buscarYObtenerProducto(productoID,nuevo);

    return productos::persistencia::validarExistenciaProducto(nuevo.nombre);
}