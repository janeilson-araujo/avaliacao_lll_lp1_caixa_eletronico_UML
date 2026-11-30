#include "Conta.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

Conta::Conta(const std::string& numero, const std::string& titular)
    : numero(numero), titular(titular), saldo(0.0) {}

Conta::~Conta() {}

void Conta::depositar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0) {
        throw std::invalid_argument("O valor do deposito deve ser positivo.");
    }

    saldo += valor;
}

bool Conta::sacar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0) {
        return false;
    }

    saldo -= valor;
    return true;
}

double Conta::consultarSaldo() const {
    return saldo;
}

void Conta::exibirDados() const {
    std::cout << "Numero: " << numero << '\n'
              << "Titular: " << titular << '\n'
              << "Saldo: " << saldo << '\n';
}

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

ContaCorrente::~ContaCorrente() {}

bool ContaCorrente::sacar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0) {
        return false;
    }
    if (consultarSaldo() - valor < -limiteChequeEspecial) {
        return false;
    }

    return Conta::sacar(valor);
}

void ContaCorrente::exibirDados() const {
    std::cout << "Tipo: Conta Corrente\n";
    Conta::exibirDados();
    std::cout << "Limite do cheque especial: " << limiteChequeEspecial << '\n';
}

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

ContaPoupanca::~ContaPoupanca() {}

void ContaPoupanca::aplicarJuros() {
    const double juros = consultarSaldo() * taxaJuros;
    if (juros > 0.0) {
        depositar(juros);
    }
}

bool ContaPoupanca::sacar(double valor) {
    if (!std::isfinite(valor) || valor <= 0.0 || valor > consultarSaldo()) {
        return false;
    }

    return Conta::sacar(valor);
}

void ContaPoupanca::exibirDados() const {
    std::cout << "Tipo: Conta Poupanca\n";
    Conta::exibirDados();
    std::cout << "Taxa de juros: " << taxaJuros << '\n';
}
