#include "articulos/persistencia.h"
#include <sstream>
#include <fstream>
#include "articulos/serializacion.h"
#include <string>
#include "articulos/auxiliar.h"
#include <articulos/validacionesArticulos.h>
#include <articulos/validacionesSemanticas.h>
#include <productos/retornar.h>
#include <cstdlib>

bool articulos::persistencia::inicializarArchivo(const int &ventaID) {

    bool estado = false;

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ofstream archivo(nombre);

    if (archivo.good()) {
        estado = true;
    }

    archivo.close();
    return estado;
}

bool articulos::persistencia::agregarArticuloAVenta(const int &ventaID, const Articulo &articulo) {

    bool estado = false;

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ofstream archivo(nombre);

    std::string linea = articulos::serializacion::convertirArticuloALinea(articulo);

    if (archivo << linea) {
        estado = true;
    }

    archivo.close();
    return estado;
}

void articulos::persistencia::mostrarArticulos(const int &ventaID) {

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ifstream archivo(nombre);

    std::string linea;

    while (std::getline(archivo, linea)) {

        articulos::Articulo nuevo = articulos::serializacion::convertirLineaArticulo(linea);

        std::cout << "ID: " << nuevo.id << std::endl;
        std::cout << "Nombre Producto: " << nuevo.nombreProducto << std::endl;
        std::cout << "Precio: " << nuevo.precio << std::endl;
        std::cout << "Cantidad: " << nuevo.cantidad << std::endl;
        std::cout << "Sub total: " << nuevo.subTotal << std::endl;
        std::cout << "Nombre Producto: " << articulos::auxiliar::convertirEstadoATexto(nuevo.estado)
                  << std::endl;
    }

    archivo.close();
}

void articulos::persistencia::mostrarArticulos(const int &ventaID, const int &articuloID) {

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ifstream archivo(nombre);

    std::string linea;

    while (std::getline(archivo, linea)) {

        articulos::Articulo nuevo = articulos::serializacion::convertirLineaArticulo(linea);

        if (nuevo.id == articuloID) {

            std::cout << "ID: " << nuevo.id << std::endl;
            std::cout << "Nombre Producto: " << nuevo.nombreProducto << std::endl;
            std::cout << "Precio: " << nuevo.precio << std::endl;
            std::cout << "Cantidad: " << nuevo.cantidad << std::endl;
            std::cout << "Sub total: " << nuevo.subTotal << std::endl;
            std::cout << "Nombre Producto: "
                      << articulos::auxiliar::convertirEstadoATexto(nuevo.estado) << std::endl;
        }
    }

    archivo.close();
}

bool articulos::persistencia::validarExistencia(const int &ventaID, const int &articuloID) {

    bool estado = false;

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ifstream archivo(nombre);

    std::string linea;

    while (std::getline(archivo, linea)) {

        articulos::Articulo nuevo = articulos::serializacion::convertirLineaArticulo(linea);

        if (nuevo.id == articuloID) {
            estado = true;
        }
    }

    archivo.close();
    return estado;
}

std::string articulos::persistencia::modificarSwitch(const Articulo &articulo,
                                                     const std::string &modificacion,
                                                     const CAMPO &campo) {

    std::stringstream ss;

    switch (campo) {

    case CAMPO::cantidad: {

        std::stringstream cambio(modificacion);

        int cantidad;

        cambio >> cantidad;

        if (articulos::validaciones::cantidadValida(articulo.id, cantidad)) {

            ss << articulo.id << "," << articulo.nombreProducto << "," << modificacion << ","
               << articulo.precio << "," << articulo.subTotal << ","
               << articulos::auxiliar::convertirEstadoATexto(articulo.estado) << "\n";
        }

        break;
    }

    case CAMPO::precio: {

        std::stringstream cambio(modificacion);

        float precio;

        cambio >> precio;

        if (articulos::validaciones::precioValido(articulo.id, precio)) {

            ss << articulo.id << "," << articulo.nombreProducto << "," << articulo.cantidad << ","
               << modificacion << "," << articulo.subTotal << ","
               << articulos::auxiliar::convertirEstadoATexto(articulo.estado) << "\n";
        }

        break;
    }

    case CAMPO::estado: {

        articulos::ESTADO nuevoEstado = articulos::auxiliar::convertirTextoAEstado(modificacion);

        if (articulos::validacionesSemanticas::estadoValido(nuevoEstado)) {
            ss << articulo.id << "," << articulo.nombreProducto << "," << articulo.cantidad << ","
               << articulo.precio << "," << articulo.subTotal << ","
               << articulos::auxiliar::convertirEstadoATexto(nuevoEstado) << "\n";
        }

        break;
    }
    }

    return ss.str();
}

bool articulos::persistencia::modificarArticuloArchivo(const int &ventaID, const int &articuloID,
                                                       const std::string &modificacion,
                                                       const CAMPO &campo) {

    bool estado = false;

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ifstream archivoOriginal(nombre);
    std::ofstream archivoCopia("txt/ventas/temporal.txt");

    std::string linea;

    while (std::getline(archivoOriginal, linea)) {

        articulos::Articulo nuevo = articulos::serializacion::convertirLineaArticulo(linea);

        if (nuevo.id != articuloID) {
            archivoCopia << linea << "\n";
        } else {
            archivoCopia << modificarSwitch(nuevo, modificacion, campo) << "\n";
        }
    }

    archivoCopia.close();
    archivoOriginal.close();

    if (std::remove(nombre.c_str()) == 0) {

        if (std::rename("txt/ventas/temporal.txt", nombre.c_str()) == 0) {
            return true;
        }
    }

    return false;
}

bool articulos::persistencia::eliminarArticuloArchivo(const int &ventaID, const int &articuloID) {

    std::string nombre = articulos::auxiliar::obtenerNombreArchivo(ventaID);

    std::ifstream archivoOriginal(nombre);
    std::ofstream archivoCopia("txt/ventas/temporal.txt");

    std::string linea;

    while (std::getline(archivoOriginal, linea)) {

        articulos::Articulo nuevo = articulos::serializacion::convertirLineaArticulo(linea);

        if (nuevo.id != articuloID) {
            archivoCopia << linea << "\n";
        }
    }

    archivoCopia.close();
    archivoOriginal.close();

    if (std::remove(nombre.c_str()) == 0) {

        if (std::rename("txt/ventas/temporal.txt", nombre.c_str()) == 0) {
            return true;
        }
    }

    return false;
}
