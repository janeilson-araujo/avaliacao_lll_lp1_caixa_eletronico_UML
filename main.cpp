#include "ContaCorrente.h"
#include "ContaPoupanca.h"

#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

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

void exibirMenu() {
    std::cout << "\n=== Caixa Eletronico ===\n"
              << "1. Cadastrar conta corrente\n"
              << "2. Cadastrar conta poupanca\n"
              << "3. Depositar\n"
              << "4. Sacar\n"
              << "5. Consultar saldo\n"
              << "6. Aplicar juros na poupanca\n"
              << "7. Exibir historico\n"
              << "8. Exibir dados da conta\n"
              << "0. Sair\n";
}

void listarContas(const std::vector<std::unique_ptr<Conta>>& contas) {
    std::cout << "\nContas cadastradas:\n";
    for (std::size_t indice = 0; indice < contas.size(); ++indice) {
        std::cout << indice + 1 << ". "
                  << contas[indice]->consultarNumero() << " - "
                  << contas[indice]->consultarTitular() << '\n';
    }
}

Conta* selecionarConta(const std::vector<std::unique_ptr<Conta>>& contas) {
    if (contas.empty()) {
        std::cout << "Nenhuma conta cadastrada.\n";
        return nullptr;
    }

    listarContas(contas);
    int escolha;
    while (lerInteiro("Selecione o numero da conta: ", escolha)) {
        if (escolha >= 1 && static_cast<std::size_t>(escolha) <= contas.size()) {
            return contas[static_cast<std::size_t>(escolha - 1)].get();
        }
        std::cout << "Conta inexistente. Tente novamente.\n";
    }
    return nullptr;
}

bool numeroJaCadastrado(
    const std::vector<std::unique_ptr<Conta>>& contas,
    const std::string& numero
) {
    for (const std::unique_ptr<Conta>& conta : contas) {
        if (conta->consultarNumero() == numero) {
            return true;
        }
    }
    return false;
}

bool cadastrarContaCorrente(std::vector<std::unique_ptr<Conta>>& contas) {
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

    contas.push_back(std::make_unique<ContaCorrente>(numero, titular, limite));
    std::cout << "Conta corrente cadastrada.\n";
    return true;
}

bool cadastrarContaPoupanca(std::vector<std::unique_ptr<Conta>>& contas) {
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

    contas.push_back(std::make_unique<ContaPoupanca>(numero, titular, taxa));
    std::cout << "Conta poupanca cadastrada.\n";
    return true;
}

bool executarOperacao(int opcao, const std::vector<std::unique_ptr<Conta>>& contas) {
    Conta* conta = selecionarConta(contas);
    if (conta == nullptr) {
        return static_cast<bool>(std::cin);
    }

    if (opcao == 3) {
        double valor;
        if (!lerDouble("Valor do deposito: ", valor)) {
            return false;
        }
        if (valor <= 0.0) {
            std::cout << "O valor deve ser positivo.\n";
            return true;
        }
        try {
            conta->depositar(valor);
            std::cout << "Deposito realizado. Saldo atual: "
                      << conta->consultarSaldo() << '\n';
        } catch (const std::overflow_error& erro) {
            std::cout << "Nao foi possivel realizar o deposito: "
                      << erro.what() << '\n';
        }
    } else if (opcao == 4) {
        double valor;
        if (!lerDouble("Valor do saque: ", valor)) {
            return false;
        }
        if (conta->sacar(valor)) {
            std::cout << "Saque realizado. Saldo atual: "
                      << conta->consultarSaldo() << '\n';
        } else {
            std::cout << "Saque recusado. Verifique o valor e o saldo/limite.\n";
        }
    } else if (opcao == 5) {
        std::cout << "Saldo atual: " << conta->consultarSaldo() << '\n';
    } else if (opcao == 6) {
        auto* poupanca = dynamic_cast<ContaPoupanca*>(conta);
        if (poupanca == nullptr) {
            std::cout << "A aplicacao de juros so e permitida na poupanca.\n";
        } else {
            try {
                poupanca->aplicarJuros();
                std::cout << "Juros aplicados. Saldo atual: "
                          << poupanca->consultarSaldo() << '\n';
            } catch (const std::overflow_error& erro) {
                std::cout << "Nao foi possivel aplicar os juros: "
                          << erro.what() << '\n';
            }
        }
    } else if (opcao == 7) {
        conta->exibirHistorico();
    } else if (opcao == 8) {
        conta->exibirDados();
    }

    return true;
}

} // namespace

int main() {
    std::vector<std::unique_ptr<Conta>> contas;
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
            if (!cadastrarContaCorrente(contas)) {
                break;
            }
        } else if (opcao == 2) {
            if (!cadastrarContaPoupanca(contas)) {
                break;
            }
        } else if (opcao >= 3 && opcao <= 8) {
            if (!executarOperacao(opcao, contas)) {
                break;
            }
        } else {
            std::cout << "Opcao invalida.\n";
        }
    }

    std::cout << "Programa encerrado.\n";
    return 0;
}