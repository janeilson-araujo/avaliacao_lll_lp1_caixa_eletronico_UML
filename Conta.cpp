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

    alterarSaldo(valor, "Deposito", valor);
}

const std::string& Conta::consultarNumero() const noexcept {
    return numero;
}

const std::string& Conta::consultarTitular() const noexcept {
    return titular;
}

double Conta::consultarSaldo() const noexcept {
    return saldo;
}

const std::vector<Transacao>& Conta::consultarHistorico() const noexcept {
    return historico;
}

void Conta::exibirHistorico() const {
    std::cout << "Historico de transacoes:\n";
    for (const Transacao& transacao : historico) {
        std::cout << "- " << transacao.operacao
                  << ": " << transacao.valor
                  << " (saldo: " << transacao.saldoAposOperacao << ")\n";
    }
}

void Conta::exibirDados() const {
    std::cout << "Numero: " << numero << '\n'
              << "Titular: " << titular << '\n'
              << "Saldo: " << saldo << '\n';
}

void Conta::alterarSaldo(
    double variacao,
    const std::string& operacao,
    double valor
) {
    const double novoSaldo = saldo + variacao;
    if (!std::isfinite(variacao) || !std::isfinite(valor) ||
        valor < 0.0 || !std::isfinite(novoSaldo)) {
        throw std::overflow_error("A operacao resultaria em um saldo invalido.");
    }

    historico.push_back({operacao, valor, novoSaldo});
    saldo = novoSaldo;
}
