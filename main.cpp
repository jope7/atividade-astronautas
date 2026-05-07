#include <iostream>
#include <string>
#include <vector>

#include "Astronauta.h"
#include "Voo.h"

using namespace std;

vector<Astronauta> astronautas;
vector<Voo> voos;

// funcoes de busca

int encontrarAstronauta(string cpf) {
    for (size_t i = 0; i < astronautas.size(); i++) {
        if (astronautas[i].cpf == cpf) {
            return i;
        }
    }
    return -1;
}

int encontrarVoo(int codigo) {
    for (size_t i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

// funcoes para cada comando

void cadastrarAstronauta() {
    string cpf, nome;
    int idade;

    cin >> cpf >> idade;
    getline(cin >> ws, nome);

    if (encontrarAstronauta(cpf) != -1) {
        cout << "Erro, Astronuta com CPF " << cpf << " ja cadastrado!" << endl;
    } else {
        astronautas.push_back(Astronauta(cpf, nome, idade));
        cout << "Astronauta " << nome << " cadastrado com sucesso!" << endl;
    }
}

void cadastrarVoo() {
    int codigo;
    cin >> codigo;

    if (encontrarVoo(codigo) != -1) {
        cout << "Erro, Voo com codigo " << codigo << " ja cadastrado!" << endl;
    } else {
        voos.push_back(Voo(codigo));
        cout << "Voo " << codigo << " cadastrado com sucesso!" << endl;
    }
}

void addAstronauta() {
    string cpf;
    int codigo;
    cin >> cpf >> codigo;

    int idxAstro = encontrarAstronauta(cpf);
    int idxVoo = encontrarVoo(codigo);

    if (idxAstro == -1) {
        cout << "Erro, Astronauta " << cpf << " nao cadastrado." << endl;
    } else if (idxVoo == -1) {
        cout << "Erro, Voo " << codigo << " nao cadastrado." << endl;
    } else if (voos[idxVoo].estado != Voo::Estado::Planejado) {
        cout << "Erro, Voo " << codigo << " nao esta planejado." << endl;
    } else if (!astronautas[idxAstro].vivo) {
        cout << "Erro, Astronauta " << astronautas[idxAstro].nome << " (" << cpf << ") esta morto." << endl;
    } else {
        bool jaExiste = false;
        for (size_t i = 0; i < voos[idxVoo].cpfsPassageiros.size(); i++) {
            if (voos[idxVoo].cpfsPassageiros[i] == cpf) {
                jaExiste = true;
                break;
            }
        }

        if (jaExiste) {
            cout << "Erro, Astronauta " << astronautas[idxAstro].nome << " (" << cpf << ") ja adicionado a este voo" << endl;
        } else {
            voos[idxVoo].cpfsPassageiros.push_back(cpf);
            cout << "Astronauta " << astronautas[idxAstro].nome << " (" << cpf << ") adicionado ao voo com sucesso" << endl;
        }
    }
}

void removerAstronauta() {
    string cpf;
    int codigo;
    cin >> cpf >> codigo;

    int idxAstro = encontrarAstronauta(cpf);
    int idxVoo = encontrarVoo(codigo);

    if (idxAstro == -1) {
        cout << "Erro, Astronauta " << cpf << " nao cadastrado" << endl;
    } else if (idxVoo == -1) {
        cout << "Erro, Voo " << codigo << " nao cadastrado" << endl;
    } else if (voos[idxVoo].estado != Voo::Estado::Planejado) {
        cout << "Erro, voo " << codigo << " nao planejado" << endl;
    } else {
        int idxPassageiro = -1;
        for (size_t i = 0; i < voos[idxVoo].cpfsPassageiros.size(); i++) {
            if (voos[idxVoo].cpfsPassageiros[i] == cpf) {
                idxPassageiro = i;
                break;
            }
        }

        if (idxPassageiro == -1) {
            cout << "Erro, Astronauta " << cpf << " nao esta neste voo." << endl;
        } else {
            voos[idxVoo].cpfsPassageiros.erase(voos[idxVoo].cpfsPassageiros.begin() + idxPassageiro);
            cout << "Astronauta " << astronautas[idxAstro].nome << " (" << cpf << ") removido do voo com sucesso." << endl;
        }
    }
}

void lancarVoo(){
    int codigo;
    cin >> codigo;

    int idxVoo = encontrarVoo(codigo);

    if (idxVoo == -1) {
        cout << "Erro, Voo nao cadastrado" << endl;
    } else if (voos[idxVoo].estado != Voo::Estado::Planejado) {
        cout << "Erro, Voo nao planejado" << endl;
    } else if (voos[idxVoo].cpfsPassageiros.size() == 0) {
        cout << "Erro, Voo sem astronautas" << endl;
    } else {
        bool todosProntos = true;

        for (size_t i = 0; i < voos[idxVoo].cpfsPassageiros.size(); i++) {
            int idxAstro = encontrarAstronauta(voos[idxVoo].cpfsPassageiros[i]);
            if (!astronautas[idxAstro].vivo || !astronautas[idxAstro].disponivel) {
                todosProntos = false;
                break;
            }
        }

        if (!todosProntos) {
            cout << "Erro, Nem todos os astronautas estao prontos para o voo" << endl;
        } else {
            voos[idxVoo].estado = Voo::Estado::EmCurso;
        }

        for (size_t i = 0; i < voos[idxVoo].cpfsPassageiros.size(); i++) {
            int idxAstro = encontrarAstronauta(voos[idxVoo].cpfsPassageiros[i]);
            astronautas[idxAstro].disponivel = false;
        }

        cout << "Voo lancado com sucesso!" << endl;
    }
}

void explodirVoo() {
    int codigo;
    cin >> codigo;

    int idxVoo = encontrarVoo(codigo);

    if (idxVoo == -1) {
        cout << "Erro, Voo nao cadastrado" << endl;
    } else if (voos[idxVoo].estado != Voo::Estado::EmCurso) {
        cout << "Erro, Voo nao esta em curso" << endl;
    } else {
        voos[idxVoo].estado = Voo::Estado::Explosao;
    }

    for (size_t i = 0; i < voos[idxVoo].cpfsPassageiros.size(); i++) {
        int idxAstro = encontrarAstronauta(voos[idxVoo].cpfsPassageiros[i]);
        astronautas[idxAstro].vivo = false;
        astronautas[idxAstro].disponivel = false;
    }

    cout << "Voo explodiu" << endl;
}

void finalizarVoo(){
    int codigo;
    cin >> codigo;

    int idxVoo = encontrarVoo(codigo);

    if (idxVoo == -1) {
        cout << "Erro, Voo nao cadastrado" << endl;
    } else if (voos[idxVoo].estado != Voo::Estado::EmCurso) {
        cout << "Erro, Voo nao esta em curso" << endl;
    } else {
        voos[idxVoo].estado = Voo::Estado::Sucesso;
    }

    for (size_t i = 0; i < voos[idxVoo].cpfsPassageiros.size(); i++) {
        int idxAstro = encontrarAstronauta(voos[idxVoo].cpfsPassageiros[i]);
        astronautas[idxAstro].disponivel = true;
    }

    cout << "Voo finalizado com sucesso!" << endl;
}

void listarVoos() {
            
    Voo::Estado estados[] = {
        Voo::Estado::Planejado,
        Voo::Estado::EmCurso,
        Voo::Estado::Sucesso,
        Voo::Estado::Explosao
    };

    for (size_t estadoAtual = 0; estadoAtual < 4; estadoAtual++) {
        for (size_t i = 0; i < voos.size(); i++) {
            if (voos[i].estado == estados[estadoAtual]) {
                cout << "Voo " << voos[i].codigo << " - Estado: " << estadoParaTexto(estados[estadoAtual]) << endl;

                if (voos[i].cpfsPassageiros.empty()) {
                    cout << " - Sem passageiros" << endl;
                } else {
                    for (size_t p = 0; p < voos[i].cpfsPassageiros.size(); p++) {
                        int idxAstro = encontrarAstronauta(voos[i].cpfsPassageiros[p]);
                        cout << " - " << astronautas[idxAstro].cpf << " - " << astronautas[idxAstro].nome << endl;
                    }
                }
            }
        }
    }
}

void listarMortos() {
    bool encontrouMorto = false;

    cout << " - Astronautas Mortos: " << endl;

    for (size_t i = 0; i < astronautas.size(); i++) {
        if (!astronautas[i].vivo) {
            encontrouMorto = true;

            cout << " - CPF: " << astronautas[i].cpf << " - Nome: " << astronautas[i].nome << endl;
            cout << "   Voos: ";

            for (size_t v = 0; v < voos.size(); v++) {
                if (voos[v].estado == Voo::Estado::Explosao) {
                    for (size_t k = 0; k < voos[v].cpfsPassageiros.size(); k++) {
                        if (voos[v].cpfsPassageiros[k] == astronautas[i].cpf) {
                            cout << voos[v].codigo << " ";
                            break;
                        }
                    }
                }
            }
            cout << endl;
        }
    }

    if (!encontrouMorto) {
        cout << " - Nenhum astronauta morto encontrado." << endl;
    }

}

// main

int main() {
    string comando;

    while (cin >> comando) {
        if (comando == "FIM") {
            break;
        }
        if (comando == "CADASTRAR_ASTRONAUTA") {
            cadastrarAstronauta();
        } else if (comando == "CADASTRAR_VOO") {
            cadastrarVoo();
        } else if (comando == "ADICIONAR_ASTRONAUTA") {
            addAstronauta();
        } else if (comando == "REMOVER_ASTRONAUTA") {
            removerAstronauta();
        } else if (comando == "LANCAR_VOO") {
            lancarVoo();
        } else if (comando == "EXPLODIR_VOO") {
            explodirVoo();
        } else if (comando == "FINALIZAR_VOO") {
            finalizarVoo();
        } else if (comando == "LISTAR_VOOS") {
            listarVoos();
        } else if (comando == "LISTAR_MORTOS") {
            listarMortos();
        }
    }

    return 0;
}