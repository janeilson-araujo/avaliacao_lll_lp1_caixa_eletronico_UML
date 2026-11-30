#ifndef CONTA_POUPANCA_H
#define CONTA_POUPANCA_H

#include "Conta.h"

class ContaPoupanca : public Conta {
public:
    ContaPoupanca(
        const std::string& numero,
        const std::string& titular,
        double taxaJuros
    );

    void aplicarJuros();
    bool sacar(double valor) override;
    void exibirDados() const override;

private:
    double taxaJuros;
};

#endif
