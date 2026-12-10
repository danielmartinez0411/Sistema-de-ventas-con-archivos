#include <articulos/funcionalidades.h>
#include <sstream>
#include <productos/retornar.h>

float articulos::funcionalidades::devolverPrecioSegunEstado(const ESTADO &estado,
                                                            const int &productoID) {

    float precio = 0;
    std::stringstream cambio;

    switch (estado) {

    case ESTADO::detalle: {

        cambio << productos::retornar::retornarPrecioDetalle(productoID);

        break;
    }

    case ESTADO::mayoreo: {
        cambio << productos::retornar::retornarPrecioMayoreo(productoID);
        break;
    }

    case ESTADO::cancelado: {

        cambio << 0;

        break;
    }
    }

    cambio >> precio;

    return precio;
}
