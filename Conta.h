#ifndef CONTA_H
#define CONTA_H

#include <string>

class Conta {
public:
    Conta(const std::string& numero, const std::string& titular);
    virtual ~Conta();

    void depositar(double valor);
    virtual bool sacar(double valor) = 0;
    double consultarSaldo() const;
    virtual void exibirDados() const;

private:
    std::string numero;
    std::string titular;
    double saldo;
};

class ContaCorrente : public Conta {
public:
    ContaCorrente(
        const std::string& numero,
        const std::string& titular,
        double limiteChequeEspecial
    );
    ~ContaCorrente() override;

    bool sacar(double valor) override;
    void exibirDados() const override;

private:
    double limiteChequeEspecial;
};

class ContaPoupanca : public Conta {
public:
    ContaPoupanca(
        const std::string& numero,
        const std::string& titular,
        double taxaJuros
    );
    ~ContaPoupanca() override;

    void aplicarJuros();
    bool sacar(double valor) override;
    void exibirDados() const override;

private:
    double taxaJuros;
};

#endif
