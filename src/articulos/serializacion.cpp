#include <articulos/serializacion.h>
#include <sstream>
#include <productos/autenticacion.h>
#include <productos/funcionalidades.h>
#include <articulos/articulos.h>
#include <articulos/auxiliar.h>
#include <string>


articulos::Articulo articulos::serializacion::convertirLineaArticulo(const std::string& linea){


    std::stringstream ss(linea);

    std::string campoId,campoPrecio,campoSubTotal,campoNombre,campoEstado, campoCantidad;

    int id = 0, can = 0;
    float precio = 0, subTotal = 0;

    std::getline(ss,campoId,',');
    std::getline(ss,campoNombre,',');
    std::getline(ss,campoCantidad,',');
    std::getline(ss,campoPrecio,',');
    std::getline(ss,campoSubTotal,',');
    std::getline(ss,campoEstado);

    std::stringstream cambio;

    cambio << campoId << " " << campoCantidad << " " << campoPrecio << " " << campoSubTotal;

    cambio >> id >> can >> precio >> subTotal;

    articulos::ESTADO estado = articulos::auxiliar::convertirTextoAEstado(campoEstado);


    productos::Producto nuevoProducto = productos::funcionalidades::obtenerProductoConNombre(campoNombre);


    articulos::Articulo nuevo(id,nuevoProducto,can,precio,subTotal,estado);

    return nuevo;
}


std::string articulos::serializacion::convertirArticuloALinea(const Articulo& articulo){


    std::stringstream ss;

    ss << articulo.id << "," << articulo.nombreProducto << "," << articulo.cantidad << "," << articulo.precio << "," << articulo.subTotal << "," << articulos::auxiliar::convertirEstadoATexto(articulo.estado) << "\n";


    return ss.str();

}