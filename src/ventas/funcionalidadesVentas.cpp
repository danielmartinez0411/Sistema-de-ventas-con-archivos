#include "ventas/funcionalidadesVentas.h"
#include "ventas/ventas.h"
#include "ventas/persistenciaVentas.h"
#include "ventas/serializacionVentas.h"
#include <string>
#include <fstream>


ventas::Venta ventas::funcionalidades::obtenerVentaConId(const int& ventaID){

    std::ifstream archivo("txt/ventas.txt");

    std::string linea;

    while(std::getline(archivo,linea)){

        ventas::Venta nuevo = ventas::serializacion::convertirLineaAVenta(linea);

        if(nuevo.id == ventaID){
            return nuevo;
        }


    }


    return ventas::Venta{};
}