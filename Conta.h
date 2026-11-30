#ifndef CONTA_H
#define CONTA_H

#include <string>

class Conta {
public:
    Conta(const std::string& numero, const std::string& titular);
    virtual ~Conta() = default;

    void depositar(double valor);
    virtual bool sacar(double valor) = 0;
    double consultarSaldo() const noexcept;
    virtual void exibirDados() const;

protected:
    void alterarSaldo(double variacao);

private:
    std::string numero;
    std::string titular;
    double saldo;
};

#endif
