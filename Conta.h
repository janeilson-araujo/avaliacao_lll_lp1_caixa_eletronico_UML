#ifndef CONTA_H
#define CONTA_H

#include <string>
#include <vector>

#include "Transacao.h"

class Conta {
public:
    Conta(const std::string& numero, const std::string& titular);
    virtual ~Conta() = default;

    void depositar(double valor);
    virtual bool sacar(double valor) = 0;
    const std::string& consultarNumero() const noexcept;
    const std::string& consultarTitular() const noexcept;
    double consultarSaldo() const noexcept;
    const std::vector<Transacao>& consultarHistorico() const noexcept;
    void exibirHistorico() const;
    virtual void exibirDados() const;

protected:
    void alterarSaldo(double variacao, const std::string& operacao, double valor);

private:
    std::string numero;
    std::string titular;
    double saldo;
    std::vector<Transacao> historico;
};

#endif
