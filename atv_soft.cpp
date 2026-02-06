#include <iostream>
#include <vector>
#include <ctime>
#include <memory>
using namespace std;


class Cliente {
public:
    string nome;
    string cpf;
    string endereco;

    Cliente(string n, string c, string e) : nome(n), cpf(c), endereco(e) {}
};


class Conta_Comum {
protected:
    long nro_conta;
    time_t dt_abertura;
    time_t dt_encerramento;
    int situacao;
    double saldo = 0;
    int senha;
    Cliente* titular;

public:
    Conta_Comum(Cliente* cli) : titular(cli) {}

    virtual long abrir_Conta(int senha_) {
        nro_conta = rand() % 1000000;
        dt_abertura = time(nullptr);
        situacao = 1;
        senha = senha_;
        saldo = 0;
        return nro_conta;
    }

    virtual int realizar_Saque(double valor) {
        if (situacao == 1 && saldo >= valor) {
            saldo -= valor;
            return 1;
        }
        return 0;
    }

    virtual int realizar_Deposito(double valor) {
        if (situacao == 1) {
            saldo += valor;
            return 1;
        }
        return 0;
    }

    virtual void encerrar_Conta() {
        dt_encerramento = time(nullptr);
        situacao = 0;
    }

    bool validar_Senha(int senha_) {
        return senha == senha_;
    }

    void exibir_Dados() {
        cout << "\nConta: " << nro_conta
             << "\nTitular: " << titular->nome
             << "\nSaldo: R$" << saldo
             << "\nSituacao: " << (situacao ? "Ativa" : "Encerrada") << endl;
    }

    virtual ~Conta_Comum() {}
};


class Conta_Especial : public Conta_Comum {
private:
    double limite_conta;

public:
    Conta_Especial(Cliente* cli) : Conta_Comum(cli) {}

    long abrir_Conta(int senha_, double limite) {
        Conta_Comum::abrir_Conta(senha_);
        limite_conta = limite;
        return nro_conta;
    }

    int realizar_Saque(double valor) override {
        if (situacao == 1 && (saldo + limite_conta) >= valor) {
            saldo -= valor;
            return 1;
        }
        return 0;
    }

    double juros_Conta(double taxa) {
        return saldo * taxa;
    }
};


class Conta_Poupanca : public Conta_Comum {
private:
    time_t dt_aniversario;

public:
    Conta_Poupanca(Cliente* cli) : Conta_Comum(cli) {}

    void setAniversario(time_t data) {
        dt_aniversario = data;
    }

    double rends_Conta(time_t data, double taxa) {
        return saldo * taxa;
    }
};


int main() {
    srand(time(nullptr));
    vector<unique_ptr<Conta_Comum>> contas;
    vector<Cliente*> clientes;

    int opcao;
    do {
        cout << "\n=== MENU BANCARIO ===\n";
        cout << "1. Criar Conta Comum\n";
        cout << "2. Criar Conta Especial\n";
        cout << "3. Criar Conta Poupanca\n";
        cout << "4. Depositar\n";
        cout << "5. Sacar\n";
        cout << "6. Exibir Dados\n";
        cout << "7. Encerrar Conta\n";
        cout << "0. Sair\n";
        cout << "Escolha: ";
        cin >> opcao;

        if (opcao >= 1 && opcao <= 3) {
            string nome, cpf, endereco;
            int senha;
            cout << "Nome: "; cin.ignore(); getline(cin, nome);
            cout << "CPF: "; getline(cin, cpf);
            cout << "Endereco: "; getline(cin, endereco);
            cout << "Senha: "; cin >> senha;

            Cliente* cli = new Cliente(nome, cpf, endereco);
            clientes.push_back(cli);

            if (opcao == 1) {
                auto conta = make_unique<Conta_Comum>(cli);
                conta->abrir_Conta(senha);
                contas.push_back(move(conta));
            } else if (opcao == 2) {
                double limite;
                cout << "Limite da conta: R$"; cin >> limite;
                auto conta = make_unique<Conta_Especial>(cli);
                conta->abrir_Conta(senha, limite);
                contas.push_back(move(conta));
            } else {
                auto conta = make_unique<Conta_Poupanca>(cli);
                conta->abrir_Conta(senha);
                conta->setAniversario(time(nullptr));
                contas.push_back(move(conta));
            }

            cout << "Conta criada com sucesso\n";
        }

        else if (opcao == 4 || opcao == 5 || opcao == 6 || opcao == 7) {
            long nro;
            int senha;
            cout << "Numero da conta: "; cin >> nro;
            cout << "Senha: "; cin >> senha;

            bool encontrada = false;
            for (auto& conta : contas) {
                if (conta->validar_Senha(senha)) {
                    encontrada = true;
                    if (opcao == 4) {
                        double valor;
                        cout << "Valor do deposito: R$"; cin >> valor;
                        conta->realizar_Deposito(valor);
                    } else if (opcao == 5) {
                        double valor;
                        cout << "Valor do saque: R$"; cin >> valor;
                        if (!conta->realizar_Saque(valor))
                            cout << "Saldo insuficiente ou conta inativa.\n";
                    } else if (opcao == 6) {
                        conta->exibir_Dados();
                    } else {
                        conta->encerrar_Conta();
                        cout << "Conta encerrada.\n";
                    }
                    break;
                }
            }
            if (!encontrada) cout << "Conta nao encontrada ou senha invalida.\n";
        }

    } while (opcao != 0);


    for (auto cli : clientes) delete cli;

    cout << "Sistema encerrado.\n";
    return 0;
}
