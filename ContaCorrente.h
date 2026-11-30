#ifndef CONTA_CORRENTE_H
#define CONTA_CORRENTE_H

#include "Conta.h"

class ContaCorrente : public Conta {
public:
    ContaCorrente(
        const std::string& numero,
        const std::string& titular,
        double limiteChequeEspecial
    );

    bool sacar(double valor) override;
    void exibirDados() const override;

private:
    double limiteChequeEspecial;
};

#endif
