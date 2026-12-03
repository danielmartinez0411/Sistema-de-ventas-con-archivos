#include <articulos/articulos.h>
#include <string>

namespace articulos{

    namespace serializacion{

        articulos::Articulo convertirLineaArticulo(const std::string& linea);

        std::string convertirArticuloALinea(const Articulo& articulo);

    }



}