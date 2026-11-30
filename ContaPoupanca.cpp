#include "ContaPoupanca.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

ContaPoupanca::ContaPoupanca(
    const std::string& numero,
    const std::string& titular,
    double taxaJuros
)
    : Conta(numero, titular), taxaJuros(taxaJuros) {
    if (!std::isfinite(taxaJuros) || taxaJuros < 0.0) {
        throw std::invalid_argument("A taxa de juros nao pode ser negativa.");
    }
}

void ContaPoupanca::aplicarJuros() {
    const double juros = consultarSaldo() * taxaJuros;
    alterarSaldo(juros, "Aplicacao de juros", juros);
}

bool ContaPoupanca::sacar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0 || valor > consultarSaldo()) {
        return false;
    }

    alterarSaldo(-valor, "Saque", valor);
    return true;
}

void ContaPoupanca::exibirDados() const {
    Conta::exibirDados();
    std::cout << "Taxa de juros: " << taxaJuros << '\n';
}
