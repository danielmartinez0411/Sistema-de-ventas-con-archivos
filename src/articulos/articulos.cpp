#include <articulos/articulos.h>
#include <articulos/persistencia.h>
#include <ventas/ventas.h>
#include <productos/productos.h>
#include <productos/validacionesProductos.h>
#include <ventas/validacionesVentas.h>
#include <articulos/validacionesArticulos.h>
#include <articulos/funcionalidades.h>

articulos::Articulo articulos::gestorArticulos::crearArticulo(const productos::Producto& producto,const ventas::Venta& venta, const int& can, const ESTADO& artEstado){
    
    if(productos::validaciones::validarProducto(producto) && ventas::validaciones::validarVenta(venta)){
        
        
        if(articulos::validaciones::cantidadValida(producto.id,can)){

            float precio = articulos::funcionalidades::devolverPrecioSegunEstado(artEstado,producto.id);

            float subTotal = can * precio;


            articulos::Articulo nuevoArticulo(producto,can,precio,subTotal,artEstado);
            articulos::persistencia::inicializarArchivo(venta.id);

            return nuevoArticulo;


        }



    }





    return articulos::Articulo{};
}


bool articulos::gestorArticulos::agregarArticuloAVenta(const ventas::Venta& venta, const articulos::Articulo& articulo){

    bool estado = false;


    if(ventas::validaciones::validarVenta(venta) && articulos::validaciones::validarArticulo(articulo)){


        if(articulos::persistencia::inicializarArchivo(venta.id)){

            if(articulos::persistencia::agregarArticuloAVenta(venta.id,articulo)){
                estado = true;
            }




        }



    }

    return estado;
}


void articulos::gestorArticulos::mostrarArticulos(const ventas::Venta& venta){


    if(ventas::validaciones::validarVenta(venta) && articulos::persistencia::inicializarArchivo(venta.id)){


        articulos::persistencia::mostrarArticulos(venta.id);


    }


     
}

void articulos::gestorArticulos::mostrarArticulos(const ventas::Venta& venta, const int& articuloID){

 
    if(ventas::validaciones::validarVenta(venta) && articulos::persistencia::inicializarArchivo(venta.id)){


        articulos::persistencia::mostrarArticulos(venta.id,articuloID);


    }


     
}
