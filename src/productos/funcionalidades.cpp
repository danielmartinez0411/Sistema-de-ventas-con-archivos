#include <productos/productos.h>
#include <productos/funcionalidades.h>
#include <productos/serializacion.h>
#include <string>
#include <fstream>


int productos::funcionalidades::obtenerIdConNombre(const std::string& nombreProducto){

    std::ifstream archivo("txt/productos.txt");

    std::string linea;

    while(std::getline(archivo,linea)){

        productos::Producto nuevo = productos::serializacion::convertirLineaAProducto(linea);


        if(nuevo.nombre == nombreProducto){
            return nuevo.id;
        }


    }

    archivo.close();
    return -1;

}


productos::Producto productos::funcionalidades::obtenerProductoConNombre(const std::string& nombreProducto){

    int id = obtenerIdConNombre(nombreProducto);

    if(id != -1){

        productos::gestorProducto gestor;

        productos::Producto nuevo;

        gestor.buscarYObtenerProducto(id,nuevo);

        return nuevo;



    }else{
        return productos::Producto{};
    }



}