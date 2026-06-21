#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

struct Livro {
    string titulo;
    string autor;
    int ano;
    bool disponivel;
};

vector<Livro> biblioteca;

void cadastrarLivro() {
    Livro livro;

    cin.ignore();

    cout << "\nTitulo: ";
    getline(cin, livro.titulo);

    cout << "Autor: ";
    getline(cin, livro.autor);

    cout << "Ano de publicacao: ";
    cin >> livro.ano;

    livro.disponivel = true;

    biblioteca.push_back(livro);

    cout << "\nLivro cadastrado com sucesso!\n";
}

void listarLivros() {
    if (biblioteca.empty()) {
        cout << "\nNenhum livro cadastrado.\n";
        return;
    }

    cout << "LIVROS CADASTRADOS";

    for (int i = 0; i < biblioteca.size(); i++) {
        cout << "\nCodigo: " << i;
        cout << "\nTitulo: " << biblioteca[i].titulo;
        cout << "\nAutor: " << biblioteca[i].autor;
        cout << "\nAno: " << biblioteca[i].ano;
        cout << "\nStatus: ";

        if (biblioteca[i].disponivel)
            cout << "Disponivel";
        else
            cout << "Emprestado";

        cout <<endl;
    }
}

void buscarLivro() {
    cin.ignore();

    string busca;
    bool encontrado = false;

    cout << "\nDigite o titulo do livro: ";
    getline(cin, busca);

    for (int i = 0; i < biblioteca.size(); i++) {
        if (biblioteca[i].titulo == busca) {
            cout << "\nLivro encontrado!\n";
            cout << "Titulo: " << biblioteca[i].titulo << endl;
            cout << "Autor: " << biblioteca[i].autor << endl;
            cout << "Ano: " << biblioteca[i].ano << endl;

            if (biblioteca[i].disponivel)
                cout << "Status: Disponivel\n";
            else
                cout << "Status: Emprestado\n";

            encontrado = true;
        }
    }

    if (!encontrado)
        cout << "\nLivro nao encontrado.\n";
}

void emprestarLivro() {
    int codigo;

    listarLivros();

    cout << "\nDigite o codigo do livro: ";
    cin >> codigo;

    if (codigo >= 0 && codigo < biblioteca.size()) {

        if (biblioteca[codigo].disponivel) {
            biblioteca[codigo].disponivel = false;
            cout << "\nEmprestimo realizado com sucesso!\n";
        }
        else {
            cout << "\nLivro ja esta emprestado.\n";
        }

    } else {
        cout << "\nCodigo invalido.\n";
    }
}

void devolverLivro() {
    int codigo;

    listarLivros();

    cout << "\nDigite o codigo do livro: ";
    cin >> codigo;

    if (codigo >= 0 && codigo < biblioteca.size()) {

        if (!biblioteca[codigo].disponivel) {
            biblioteca[codigo].disponivel = true;
            cout << "\nLivro devolvido com sucesso!\n";
        }
        else {
            cout << "\nEste livro ja estava disponivel.\n";
        }

    } else {
        cout << "\nCodigo invalido.\n";
    }
}

void salvarArquivo() {
    ofstream arquivo("biblioteca.txt");

    if (!arquivo) {
        cout << "\nErro ao criar arquivo.\n";
        return;
    }

    for (int i = 0; i < biblioteca.size(); i++) {

        arquivo << biblioteca[i].titulo << ";";
        arquivo << biblioteca[i].autor << ";";
        arquivo << biblioteca[i].ano << ";";
        arquivo << biblioteca[i].disponivel << endl;

    }

    arquivo.close();

    cout << "\nDados salvos em biblioteca.txt\n";
}

int main() {

    int opcao;

    do {

        cout << "\BIBLIOTECA		\n";
        cout << "1 - Cadastrar livro\n";
        cout << "2 - Listar livros\n";
        cout << "3 - Buscar livro\n";
        cout << "4 - Emprestar livro\n";
        cout << "5 - Devolver livro\n";
        cout << "6 - Salvar em arquivo\n";
        cout << "7 - Sair\n";
        cout << "Escolha: ";
        cin >> opcao;

        switch(opcao) {

            case 1:
                cadastrarLivro();
                break;

            case 2:
                listarLivros();
                break;

            case 3:
                buscarLivro();
                break;

            case 4:
                emprestarLivro();
                break;

            case 5:
                devolverLivro();
                break;

            case 6:
                salvarArquivo();
                break;

            case 7:
                cout << "\nEncerrando sistema...\n";
                break;

            default:
                cout << "\nOpcao invalida.\n";
        }

    } while(opcao != 7);

    return 0;
}
