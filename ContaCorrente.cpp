#include "ContaCorrente.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

ContaCorrente::ContaCorrente(
    const std::string& numero,
    const std::string& titular,
    double limiteChequeEspecial
)
    : Conta(numero, titular), limiteChequeEspecial(limiteChequeEspecial) {
    if (!std::isfinite(limiteChequeEspecial) || limiteChequeEspecial < 0.0) {
        throw std::invalid_argument("O limite do cheque especial nao pode ser negativo.");
    }
}

bool ContaCorrente::sacar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0) {
        return false;
    }

    const double saldoAposSaque = consultarSaldo() - valor;
    if (!std::isfinite(saldoAposSaque) || saldoAposSaque < -limiteChequeEspecial) {
        return false;
    }

    alterarSaldo(-valor, "Saque", valor);
    return true;
}

void ContaCorrente::exibirDados() const {
    Conta::exibirDados();
    std::cout << "Limite do cheque especial: " << limiteChequeEspecial << '\n';
}
