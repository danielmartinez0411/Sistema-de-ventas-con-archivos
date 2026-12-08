#pragma once
#include <articulos/articulos.h>
#include <string>

namespace articulos {

namespace auxiliar {

articulos::ESTADO convertirTextoAEstado(const std::string &texto);

std::string convertirEstadoATexto(const articulos::ESTADO &estado);

std::string obtenerNombreArchivo(const int &ventaID);

} // namespace auxiliar

} // namespace articulos
