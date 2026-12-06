#include <articulos/validacionesArticulos.h>
#include <articulos/validacionesSemanticas.h>
#include <productos/productos.h>



bool articulos::validaciones::cantidadValida(const int& productoID, const int& cantidadProducto){

    if(articulos::validacionesSemanticas::valorValido(cantidadProducto)){

        productos::Producto nuevo;
    
        productos::gestorProducto gestor;
    
        gestor.buscarYObtenerProducto(productoID,nuevo);
    
        return (nuevo.cantidad >= cantidadProducto) ? true : false;

    }else{
        return false;
    }

}

bool articulos::validaciones::precioValido(const int& productoID, const float& precio){

    if(articulos::validacionesSemanticas::valorValido(precio)){

        productos::Producto nuevo;
    
        productos::gestorProducto gestor;
    
        gestor.buscarYObtenerProducto(productoID,nuevo);
    
        return(precio >= nuevo.costo) ? true : false; 


    }else{
        return false;
    }

}