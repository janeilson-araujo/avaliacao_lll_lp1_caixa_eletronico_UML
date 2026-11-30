#ifndef TRANSACAO_H
#define TRANSACAO_H

#include <string>

struct Transacao {
    std::string operacao;
    double valor;
    double saldoAposOperacao;
};

#endif
