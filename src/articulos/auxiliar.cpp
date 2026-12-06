#include <articulos/auxiliar.h>
#include <articulos/articulos.h>
#include <string>

articulos::ESTADO articulos::auxiliar::convertirTextoAEstado(const std::string& texto){

    articulos::ESTADO estado;

    if(texto == "Mayoreo"){
        estado = ESTADO::mayoreo;
    }

    if(texto == "Detalle"){
        estado = ESTADO::detalle;
    }

    if(texto == "Cancelado"){
        estado = ESTADO::cancelado;
    }

    return estado;
}

std::string articulos::auxiliar::convertirEstadoATexto(const articulos::ESTADO& estado){

    std::string texto;


    switch(estado){

        case ESTADO::mayoreo :{

            texto = "Mayoreo";
            break;
        }

        case ESTADO::detalle :{

            texto = "Detalle";
            break;
        }

        case ESTADO::cancelado :{

            texto = "Cancelado";
            break;
        }


    }

    return texto;
}


std::string articulos::auxiliar::obtenerNombreArchivo(const int& ventaID){
    
    std::string texto;

    texto = "txt/ventas/venta" + std::to_string(ventaID) + ".txt";

    return texto;
}