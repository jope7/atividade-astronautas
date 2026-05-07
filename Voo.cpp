#include "Voo.h"

Voo::Voo(int codigo) {
    this->codigo = codigo;
    this->estado = Estado::Planejado;
}

std::string estadoParaTexto(Voo::Estado estado) {
    switch (estado) {
        case Voo::Estado::Planejado:
            return "Planejado";
        case Voo::Estado::EmCurso:
            return "Em curso";
        case Voo::Estado::Sucesso:
            return "Sucesso";
        case Voo::Estado::Explosao:
            return "Explosao";
    }
    return "Desconhecido";
}