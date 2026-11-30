#include "Conta.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct ContaCadastrada {
    std::string numero;
    std::unique_ptr<Conta> conta;
};

using Contas = std::vector<ContaCadastrada>;
using Historico = std::vector<std::string>;

bool lerInteiro(const std::string& mensagem, int& valor) {
    while (true) {
        std::cout << mensagem;
        std::string linha;
        if (!std::getline(std::cin, linha)) {
            return false;
        }

        std::istringstream entrada(linha);
        if (entrada >> valor) {
            entrada >> std::ws;
            if (entrada.eof()) {
                return true;
            }
        }

        std::cout << "Entrada invalida. Digite um numero inteiro.\n";
    }
}

bool lerDouble(const std::string& mensagem, double& valor) {
    while (true) {
        std::cout << mensagem;
        std::string linha;
        if (!std::getline(std::cin, linha)) {
            return false;
        }

        std::istringstream entrada(linha);
        if (entrada >> valor) {
            entrada >> std::ws;
            if (entrada.eof() && std::isfinite(valor)) {
                return true;
            }
        }

        std::cout << "Entrada invalida. Digite um numero valido.\n";
    }
}

bool lerTexto(const std::string& mensagem, std::string& texto) {
    while (true) {
        std::cout << mensagem;
        if (!std::getline(std::cin, texto)) {
            return false;
        }
        if (!texto.empty()) {
            return true;
        }
        std::cout << "O campo nao pode ficar vazio.\n";
    }
}

std::string formatarValor(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << valor;
    return saida.str();
}

void registrar(
    Historico& historico,
    const std::string& numero,
    const std::string& descricao
) {
    historico.push_back("Conta " + numero + ": " + descricao);
}

void exibirMenu() {
    std::cout << "\n=== Caixa Eletronico ===\n"
              << "1. Cadastrar conta corrente\n"
              << "2. Cadastrar conta poupanca\n"
              << "3. Depositar\n"
              << "4. Sacar\n"
              << "5. Consultar saldo\n"
              << "6. Aplicar juros na poupanca\n"
              << "7. Exibir historico de transacoes\n"
              << "8. Exibir dados da conta\n"
              << "0. Sair\n";
}

void exibirHistorico(const Historico& historico) {
    if (historico.empty()) {
        std::cout << "Nenhuma transacao registrada.\n";
        return;
    }

    std::cout << "\nHistorico de transacoes:\n";
    for (std::size_t indice = 0; indice < historico.size(); ++indice) {
        std::cout << indice + 1 << ". " << historico[indice] << '\n';
    }
}

ContaCadastrada* selecionarConta(Contas& contas) {
    if (contas.empty()) {
        std::cout << "Nenhuma conta cadastrada.\n";
        return nullptr;
    }

    std::cout << "\nContas cadastradas:\n";
    for (std::size_t indice = 0; indice < contas.size(); ++indice) {
        std::cout << indice + 1 << ". " << contas[indice].numero << '\n';
    }

    int escolha;
    while (lerInteiro("Selecione a conta: ", escolha)) {
        if (escolha >= 1 && static_cast<std::size_t>(escolha) <= contas.size()) {
            return &contas[static_cast<std::size_t>(escolha - 1)];
        }
        std::cout << "Conta inexistente. Tente novamente.\n";
    }
    return nullptr;
}

bool numeroJaCadastrado(const Contas& contas, const std::string& numero) {
    for (const ContaCadastrada& cadastrada : contas) {
        if (cadastrada.numero == numero) {
            return true;
        }
    }
    return false;
}

bool cadastrarContaCorrente(Contas& contas, Historico& historico) {
    std::string numero;
    std::string titular;
    double limite;
    if (!lerTexto("Numero da conta: ", numero) ||
        !lerTexto("Titular: ", titular) ||
        !lerDouble("Limite do cheque especial: ", limite)) {
        return false;
    }
    if (numeroJaCadastrado(contas, numero)) {
        std::cout << "Ja existe uma conta com esse numero.\n";
        return true;
    }
    if (limite < 0.0) {
        std::cout << "O limite nao pode ser negativo.\n";
        return true;
    }

    contas.push_back({numero, std::make_unique<ContaCorrente>(numero, titular, limite)});
    registrar(historico, numero,
              "cadastro de conta corrente (limite " + formatarValor(limite) + ")");
    std::cout << "Conta corrente cadastrada.\n";
    return true;
}

bool cadastrarContaPoupanca(Contas& contas, Historico& historico) {
    std::string numero;
    std::string titular;
    double taxa;
    if (!lerTexto("Numero da conta: ", numero) ||
        !lerTexto("Titular: ", titular) ||
        !lerDouble("Taxa de juros (ex.: 0.05 para 5%): ", taxa)) {
        return false;
    }
    if (numeroJaCadastrado(contas, numero)) {
        std::cout << "Ja existe uma conta com esse numero.\n";
        return true;
    }
    if (taxa < 0.0) {
        std::cout << "A taxa nao pode ser negativa.\n";
        return true;
    }

    contas.push_back({numero, std::make_unique<ContaPoupanca>(numero, titular, taxa)});
    registrar(historico, numero, "cadastro de conta poupanca (taxa " + formatarValor(taxa) + ")");
    std::cout << "Conta poupanca cadastrada.\n";
    return true;
}

bool executarOperacao(int opcao, Contas& contas, Historico& historico) {
    ContaCadastrada* selecionada = selecionarConta(contas);
    if (selecionada == nullptr) {
        return static_cast<bool>(std::cin);
    }

    Conta& conta = *selecionada->conta;
    const std::string& numero = selecionada->numero;

    if (opcao == 3) {
        double valor;
        if (!lerDouble("Valor do deposito: ", valor)) {
            return false;
        }
        if (valor <= 0.0) {
            std::cout << "O valor deve ser positivo.\n";
            registrar(historico, numero,
                      "deposito de " + formatarValor(valor) + " recusado (valor invalido)");
            return true;
        }
        conta.depositar(valor);
        std::cout << "Deposito realizado. Saldo atual: " << conta.consultarSaldo() << '\n';
        registrar(historico, numero,
                  "deposito de " + formatarValor(valor) +
                  " (saldo: " + formatarValor(conta.consultarSaldo()) + ")");
    } else if (opcao == 4) {
        double valor;
        if (!lerDouble("Valor do saque: ", valor)) {
            return false;
        }
        if (conta.sacar(valor)) {
            std::cout << "Saque realizado. Saldo atual: " << conta.consultarSaldo() << '\n';
            registrar(historico, numero,
                      "saque de " + formatarValor(valor) +
                      " (saldo: " + formatarValor(conta.consultarSaldo()) + ")");
        } else {
            std::cout << "Saque recusado. Verifique o valor e o saldo/limite.\n";
            registrar(historico, numero,
                      "saque de " + formatarValor(valor) +
                      " recusado (saldo: " + formatarValor(conta.consultarSaldo()) + ")");
        }
    } else if (opcao == 5) {
        std::cout << "Saldo atual: " << conta.consultarSaldo() << '\n';
        registrar(historico, numero,
                  "consulta de saldo (saldo: " + formatarValor(conta.consultarSaldo()) + ")");
    } else if (opcao == 6) {
        auto* poupanca = dynamic_cast<ContaPoupanca*>(&conta);
        if (poupanca == nullptr) {
            std::cout << "A aplicacao de juros so e permitida na poupanca.\n";
            registrar(historico, numero, "aplicacao de juros recusada (nao e poupanca)");
        } else {
            const double saldoAnterior = poupanca->consultarSaldo();
            poupanca->aplicarJuros();
            const double rendimento = poupanca->consultarSaldo() - saldoAnterior;
            std::cout << "Juros aplicados. Saldo atual: " << poupanca->consultarSaldo() << '\n';
            registrar(historico, numero,
                      "aplicacao de juros de " + formatarValor(rendimento) +
                      " (saldo: " + formatarValor(poupanca->consultarSaldo()) + ")");
        }
    } else if (opcao == 8) {
        conta.exibirDados();
        registrar(historico, numero, "exibicao de dados da conta");
    }

    return true;
}

}

int main() {
    std::cout << std::fixed << std::setprecision(2);

    Contas contas;
    Historico historico;
    int opcao;

    while (true) {
        exibirMenu();
        if (!lerInteiro("Escolha uma opcao: ", opcao)) {
            break;
        }
        if (opcao == 0) {
            break;
        }
        if (opcao == 1) {
            if (!cadastrarContaCorrente(contas, historico)) {
                break;
            }
        } else if (opcao == 2) {
            if (!cadastrarContaPoupanca(contas, historico)) {
                break;
            }
        } else if (opcao == 7) {
            exibirHistorico(historico);
        } else if ((opcao >= 3 && opcao <= 6) || opcao == 8) {
            if (!executarOperacao(opcao, contas, historico)) {
                break;
            }
        } else {
            std::cout << "Opcao invalida.\n";
        }
    }

    std::cout << "Programa encerrado.\n";
    return 0;
}
