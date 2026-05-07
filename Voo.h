#pragma once
#include <string>
#include <vector>

class Voo {
public:
    enum class Estado {
        Planejado,
        EmCurso,
        Sucesso,
        Explosao
    };

    int codigo;
    std::vector<std::string> cpfsPassageiros;
    Estado estado;

    Voo(int codigo);
};

std::string estadoParaTexto(Voo::Estado estado);