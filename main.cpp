#include "Conta.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct ContaCadastrada {
    std::string numero;
    std::string titular;
    std::unique_ptr<Conta> conta;
};

bool lerLinha(const std::string& prompt, std::string& linha) {
    std::cout << prompt;
    if (!std::getline(std::cin, linha)) {
        return false;
    }
    const std::size_t inicio = linha.find_first_not_of(" \t\r");
    const std::size_t fim = linha.find_last_not_of(" \t\r");
    linha = (inicio == std::string::npos) ? "" : linha.substr(inicio, fim - inicio + 1);
    return true;
}

bool lerTexto(const std::string& prompt, std::string& texto) {
    while (true) {
        if (!lerLinha(prompt, texto)) {
            return false;
        }
        if (!texto.empty()) {
            return true;
        }
        std::cout << "O campo nao pode ficar vazio.\n";
    }
}

template <typename T>
bool lerNumero(const std::string& prompt, T& valor) {
    std::string linha;
    while (true) {
        if (!lerLinha(prompt, linha)) {
            return false;
        }
        std::replace(linha.begin(), linha.end(), ',', '.');
        std::istringstream entrada(linha);
        if (entrada >> valor && (entrada >> std::ws).eof()) {
            return true;
        }
        std::cout << "Entrada invalida. Digite um numero.\n";
    }
}

bool numeroJaExiste(const std::vector<ContaCadastrada>& contas, const std::string& numero) {
    for (const ContaCadastrada& c : contas) {
        if (c.numero == numero) {
            return true;
        }
    }
    return false;
}

}

int main() {
    std::vector<ContaCadastrada> contas;
    std::vector<std::string> historico;
    const std::string operacoes[] = {"deposito", "saque", "consulta de saldo", "aplicacao de juros"};

    std::cout << std::fixed << std::setprecision(2);

    while (true) {
        std::cout << "\n=== Caixa Eletronico ===\n"
                  << "1. Cadastrar conta corrente\n"
                  << "2. Cadastrar conta poupanca\n"
                  << "3. Depositar\n"
                  << "4. Sacar\n"
                  << "5. Consultar saldo\n"
                  << "6. Aplicar juros na poupanca\n"
                  << "7. Exibir dados das contas\n"
                  << "8. Exibir historico de transacoes\n"
                  << "0. Sair\n";
        int opcao;
        if (!lerNumero("Escolha uma opcao: ", opcao) || opcao == 0) {
            break;
        }

        std::ostringstream registro;
        registro << std::fixed << std::setprecision(2);

        if (opcao == 1 || opcao == 2) {
            const bool corrente = (opcao == 1);
            const std::string tipo = corrente ? "corrente" : "poupanca";
            std::string numero;
            std::string titular;
            double valor;

            if (!lerTexto("Numero da conta: ", numero)) {
                break;
            }
            if (numeroJaExiste(contas, numero)) {
                std::cout << "Ja existe uma conta com o numero " << numero << ".\n";
                registro << "Cadastro da conta " << tipo << " " << numero
                         << " recusado (numero ja existe)";
            } else {
                if (!lerTexto("Titular: ", titular)) {
                    break;
                }
                if (!lerNumero(corrente ? "Limite do cheque especial: R$ "
                                        : "Taxa de juros (ex.: 0.05 para 5%): ",
                               valor)) {
                    break;
                }

                if (valor < 0.0) {
                    std::cout << "O valor nao pode ser negativo.\n";
                    registro << "Cadastro da conta " << tipo << " " << numero
                             << " recusado (valor negativo)";
                } else {
                    std::unique_ptr<Conta> nova;
                    if (corrente) {
                        nova = std::make_unique<ContaCorrente>(numero, titular, valor);
                        registro << "Cadastro da conta corrente " << numero
                                 << " (limite R$ " << valor << ")";
                    } else {
                        nova = std::make_unique<ContaPoupanca>(numero, titular, valor);
                        registro << "Cadastro da conta poupanca " << numero
                                 << " (taxa " << valor * 100.0 << "%)";
                    }
                    contas.push_back({numero, titular, std::move(nova)});
                    std::cout << "Conta cadastrada.\n";
                }
            }
        } else if (opcao >= 3 && opcao <= 6) {
            const std::string& operacao = operacoes[opcao - 3];

            if (contas.empty()) {
                std::cout << "Nenhuma conta cadastrada.\n";
                registro << "Tentativa de " << operacao << ": nenhuma conta cadastrada";
            } else {
                std::cout << "\nContas:\n";
                for (std::size_t i = 0; i < contas.size(); ++i) {
                    std::cout << "[" << i + 1 << "] " << contas[i].numero
                              << " - " << contas[i].titular << '\n';
                }

                int indice;
                if (!lerNumero("Selecione a conta: ", indice)) {
                    break;
                }

                if (indice < 1 || indice > static_cast<int>(contas.size())) {
                    std::cout << "Conta inexistente.\n";
                    registro << "Tentativa de " << operacao << ": conta [" << indice
                             << "] inexistente";
                } else {
                    const ContaCadastrada& escolhida = contas[indice - 1];
                    Conta* conta = escolhida.conta.get();
                    registro << "Conta " << escolhida.numero << ": ";

                    if (opcao == 3) {
                        double valor;
                        if (!lerNumero("Valor do deposito: R$ ", valor)) {
                            break;
                        }
                        if (valor <= 0.0) {
                            std::cout << "O valor deve ser positivo.\n";
                            registro << "deposito de R$ " << valor << " recusado";
                        } else {
                            conta->depositar(valor);
                            std::cout << "Deposito realizado. Saldo atual: R$ "
                                      << conta->consultarSaldo() << '\n';
                            registro << "deposito de R$ " << valor;
                        }
                    } else if (opcao == 4) {
                        double valor;
                        if (!lerNumero("Valor do saque: R$ ", valor)) {
                            break;
                        }
                        if (conta->sacar(valor)) {
                            std::cout << "Saque realizado. Saldo atual: R$ "
                                      << conta->consultarSaldo() << '\n';
                            registro << "saque de R$ " << valor;
                        } else {
                            std::cout << "Saque recusado. Verifique o valor e o saldo/limite.\n";
                            registro << "saque de R$ " << valor << " recusado";
                        }
                    } else if (opcao == 5) {
                        std::cout << "Saldo atual: R$ " << conta->consultarSaldo() << '\n';
                        registro << "consulta de saldo";
                    } else {
                        ContaPoupanca* poupanca = dynamic_cast<ContaPoupanca*>(conta);
                        if (poupanca == nullptr) {
                            std::cout << "A aplicacao de juros so e permitida na poupanca.\n";
                            registro << "aplicacao de juros recusada (nao e poupanca)";
                        } else {
                            poupanca->aplicarJuros();
                            std::cout << "Juros aplicados. Saldo atual: R$ "
                                      << poupanca->consultarSaldo() << '\n';
                            registro << "aplicacao de juros";
                        }
                    }

                    registro << " (saldo: R$ " << conta->consultarSaldo() << ")";
                }
            }
        } else if (opcao == 7) {
            if (contas.empty()) {
                std::cout << "Nenhuma conta cadastrada.\n";
                registro << "Tentativa de exibicao dos dados: nenhuma conta cadastrada";
            } else {
                for (std::size_t i = 0; i < contas.size(); ++i) {
                    std::cout << "\n[" << i + 1 << "]\n";
                    contas[i].conta->exibirDados();
                }
                registro << "Exibicao dos dados das contas";
            }
        } else if (opcao == 8) {
            if (historico.empty()) {
                std::cout << "Nenhuma transacao registrada.\n";
            } else {
                std::cout << "\nHistorico de transacoes:\n";
                for (std::size_t i = 0; i < historico.size(); ++i) {
                    std::cout << i + 1 << ". " << historico[i] << '\n';
                }
            }
            continue;
        } else {
            std::cout << "Opcao invalida.\n";
            continue;
        }

        historico.push_back(registro.str());
    }

    std::cout << "\nPrograma encerrado.\n";
    return 0;
}
