#include "Conta.h"

#include <iomanip>
#include <iostream>

Conta::Conta(const std::string& numero, const std::string& titular)
    : numero(numero), titular(titular), saldo(0.0) {}

Conta::~Conta() {}

void Conta::depositar(double valor) {
    if (valor > 0.0) {
        saldo += valor;
    }
}

bool Conta::sacar(double valor) {
    if (valor <= 0.0) {
        return false;
    }
    saldo -= valor;
    return true;
}

double Conta::consultarSaldo() const {
    return saldo;
}

void Conta::exibirDados() const {
    std::cout << std::fixed << std::setprecision(2)
              << "Numero: " << numero << '\n'
              << "Titular: " << titular << '\n'
              << "Saldo: R$ " << saldo << '\n';
}

ContaCorrente::ContaCorrente(
    const std::string& numero,
    const std::string& titular,
    double limiteChequeEspecial
)
    : Conta(numero, titular), limiteChequeEspecial(limiteChequeEspecial) {}

ContaCorrente::~ContaCorrente() {}

bool ContaCorrente::sacar(double valor) {
    if (valor <= 0.0 || consultarSaldo() - valor < -limiteChequeEspecial) {
        return false;
    }

    return Conta::sacar(valor);
}

void ContaCorrente::exibirDados() const {
    Conta::exibirDados();
    std::cout << "Limite do cheque especial: R$ " << limiteChequeEspecial << '\n';
}

ContaPoupanca::ContaPoupanca(
    const std::string& numero,
    const std::string& titular,
    double taxaJuros
)
    : Conta(numero, titular), taxaJuros(taxaJuros) {}

ContaPoupanca::~ContaPoupanca() {}

void ContaPoupanca::aplicarJuros() {
    depositar(consultarSaldo() * taxaJuros);
}

bool ContaPoupanca::sacar(double valor) {
    if (valor <= 0.0 || valor > consultarSaldo()) {
        return false;
    }

    return Conta::sacar(valor);
}

void ContaPoupanca::exibirDados() const {
    Conta::exibirDados();
    std::cout << "Taxa de juros: " << taxaJuros * 100.0 << "%\n";
}
