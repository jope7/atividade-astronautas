#include "Astronauta.h"

Astronauta::Astronauta(std::string cpf, std::string nome, int idade) {
    this->cpf = cpf;
    this->nome = nome;
    this->idade = idade;
    this->vivo = true;
    this->disponivel = true;
}

