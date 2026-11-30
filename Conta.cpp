#include "Conta.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

Conta::Conta(const std::string& numero, const std::string& titular)
    : numero(numero), titular(titular), saldo(0.0) {}

void Conta::depositar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0) {
        throw std::invalid_argument("O valor do deposito deve ser positivo.");
    }

    alterarSaldo(valor);
}

double Conta::consultarSaldo() const noexcept {
    return saldo;
}

void Conta::exibirDados() const {
    std::cout << "Numero: " << numero << '\n'
              << "Titular: " << titular << '\n'
              << "Saldo: " << saldo << '\n';
}

void Conta::alterarSaldo(double variacao) {
    if (!std::isfinite(variacao) || !std::isfinite(saldo + variacao)) {
        throw std::overflow_error("A operacao resultaria em um saldo invalido.");
    }

    saldo += variacao;
}
