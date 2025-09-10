#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>


using namespace std;

struct Carta {
    string naipe;
    string valor;
};

#define MAX_CARTAS 104

struct ListaEstatica {
    Carta itens[MAX_CARTAS];
    int tamanho;
};

void inicializarListaEstatica(ListaEstatica &lista) {
    lista.tamanho = 0;
}

bool inserirFim(ListaEstatica &lista, Carta c) {
    if (lista.tamanho >= MAX_CARTAS) return false;
    lista.itens[lista.tamanho++] = c;
    return true;
}

Carta removerPos(ListaEstatica &lista, int pos) {
    Carta removida = {"",""};
    if (pos < 0 || pos >= lista.tamanho) return removida;
    removida = lista.itens[pos];
    for (int i = pos; i < lista.tamanho - 1; i++) {
        lista.itens[i] = lista.itens[i+1];
    }
    lista.tamanho--;
    return removida;
}

struct NoSimples {
    Carta carta;
    NoSimples *prox;
};

struct ListaSimples {
    NoSimples *inicio;
};

void inicializarListaSimples(ListaSimples &lista) {
    lista.inicio = nullptr;
}

void inserirSimplesFim(ListaSimples &lista, Carta c) {
    NoSimples *novo = new NoSimples;
    novo->carta = c;
    novo->prox = nullptr;
    if (lista.inicio == nullptr) {
        lista.inicio = novo;
    } else {
        NoSimples *aux = lista.inicio;
        while (aux->prox != nullptr) aux = aux->prox;
        aux->prox = novo;
    }
}

Carta removerSimplesInicio(ListaSimples &lista) {
    Carta removida = {"",""};
    if (lista.inicio == nullptr) return removida;
    NoSimples *aux = lista.inicio;
    removida = aux->carta;
    lista.inicio = aux->prox;
    delete aux;
    return removida;
}

void imprimirMao(const string &nome, ListaSimples lista) {
    cout << nome << ": ";
    NoSimples *aux = lista.inicio;
    if (aux == nullptr) {
        cout << "Sem cartas";
    }
    while (aux != nullptr) {
        cout << aux->carta.valor << " de " << aux->carta.naipe;
        if (aux->prox != nullptr) cout << ", ";
        aux = aux->prox;
    }
    cout << endl;
}

struct NoDuplo {
    string jogada;
    NoDuplo *ant;
    NoDuplo *prox;
};

struct ListaDupla {
    NoDuplo *inicio;
    NoDuplo *fim;
};

void inicializarListaDupla(ListaDupla &lista) {
    lista.inicio = lista.fim = nullptr;
}

void inserirDuplaFim(ListaDupla &lista, string jogada) {
    NoDuplo *novo = new NoDuplo;
    novo->jogada = jogada;
    novo->ant = lista.fim;
    novo->prox = nullptr;
    if (lista.fim != nullptr) lista.fim->prox = novo;
    else lista.inicio = novo;
    lista.fim = novo;
}

void imprimirLog(ListaDupla lista) {
    cout << "\n=== LOG DAS RODADAS ===\n";
    NoDuplo *aux = lista.inicio;
    while (aux != nullptr) {
        cout << aux->jogada << endl;
        aux = aux->prox;
    }
}

struct Jogador {
    string nome;
    ListaSimples mao;
};

int valorCarta(string valor) {
    if (valor == "A") return 14, 1;
    if (valor == "J") return 11;
    if (valor == "Q") return 12;
    if (valor == "K") return 13;
    return stoi(valor);
}

bool verificarSequencia(ListaSimples mao) {
    int copas[13], espadas[13], ouros[13], paus[13];
    int qCopas = 0, qEspadas = 0, qOuros = 0, qPaus = 0;

    NoSimples *aux = mao.inicio;
    while (aux != nullptr) {
        int v = valorCarta(aux->carta.valor);
        string n = aux->carta.naipe;

        if (n == "Copas") copas[qCopas++] = v;
        else if (n == "Espadas") espadas[qEspadas++] = v;
        else if (n == "Ouros") ouros[qOuros++] = v;
        else if (n == "Paus") paus[qPaus++] = v;

        aux = aux->prox;
    }

    auto temSequencia = [](int cartas[], int qtd) {
        if (qtd < 3) return false;

        for (int i = 0; i < qtd - 1; i++) {
            for (int j = 0; j < qtd - i - 1; j++) {
                if (cartas[j] > cartas[j + 1]) {
                    int tmp = cartas[j];
                    cartas[j] = cartas[j + 1];
                    cartas[j + 1] = tmp;
                }
            }
        }

        int cont = 1;
        for (int i = 1; i < qtd; i++) {
            if (cartas[i] == cartas[i - 1] + 1) {
                cont++;
                if (cont >= 3) return true;
            } else {
                cont = 1;
            }
        }
        return false;
    };

    return temSequencia(copas, qCopas) ||
           temSequencia(espadas, qEspadas) ||
           temSequencia(ouros, qOuros) ||
           temSequencia(paus, qPaus);
}

void gerarBaralho(ListaEstatica &baralho) {
    string naipes[4] = {"Copas", "Espadas", "Ouros", "Paus"};
    string valores[13] = {"A","2","3","4","5","6","7","8","9","10","J","Q","K"};

    for (int b = 0; b < 2; b++) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 13; j++) {
                Carta c = {naipes[i], valores[j]};
                inserirFim(baralho, c);
            }
        }
    }
}

void distribuirCartas(ListaEstatica &baralho, Jogador jogadores[], int numJogadores, int cartasPorJogador) {
    for (int i = 0; i < cartasPorJogador; i++) {
        for (int j = 0; j < numJogadores; j++) {
            int pos = rand() % baralho.tamanho;
            Carta c = removerPos(baralho, pos);
            inserirSimplesFim(jogadores[j].mao, c);
        }
    }
}

bool jogarRodada(Jogador &jogador, ListaEstatica &baralho, ListaDupla &log) {
    Carta descartada = removerSimplesInicio(jogador.mao);

    Carta comprada = {"",""};
    if (baralho.tamanho > 0) {
        int pos = rand() % baralho.tamanho;
        comprada = removerPos(baralho, pos);
        inserirSimplesFim(jogador.mao, comprada);
    }

    string jogada = jogador.nome + " descartou " + descartada.valor + " de " + descartada.naipe;
    if (comprada.naipe != "") {
        jogada += " e comprou " + comprada.valor + " de " + comprada.naipe;
    }
    inserirDuplaFim(log, jogada);
    cout << jogada << endl;

    return verificarSequencia(jogador.mao);
}

int main() {
    srand((unsigned)time(0));

    int numJogadores = 4;
    int cartasPorJogador = 6;

    ListaEstatica baralho;
    inicializarListaEstatica(baralho);
    gerarBaralho(baralho);

    Jogador jogadores[numJogadores];
    jogadores[0].nome = "Joao";
    jogadores[1].nome = "Isa";
    jogadores[2].nome = "Yago";
    jogadores[3].nome = "Ana";

    for (int i = 0; i < numJogadores; i++) {
        inicializarListaSimples(jogadores[i].mao);
    }

    distribuirCartas(baralho, jogadores, numJogadores, cartasPorJogador);

    ListaDupla log;
    inicializarListaDupla(log);

    bool acabou = false;
    string vencedor = "";

    for (int r = 0; r < 20 && !acabou; r++) {
        cout << "\n=== Rodada " << (r+1) << " ===\n";

        cout << "\nMaos dos jogadores:\n";
        for (int j = 0; j < numJogadores; j++) {
            imprimirMao(jogadores[j].nome, jogadores[j].mao);
        }

        string pausa;
        cout << "\nPressione ENTER para continuar...\n";
        getline(cin, pausa);

        for (int j = 0; j < numJogadores; j++) {
            if (jogarRodada(jogadores[j], baralho, log)) {
                vencedor = jogadores[j].nome;
                acabou = true;
                break;
            }
        }
    }

    if (vencedor != "") {
        cout << "\nVencedor: " << vencedor << " venceu com uma sequencia\n";
    } else {
        cout << "\nO jogo terminou sem vencedor\n";
    }

    cout << "\n=== LOG FINAL ===\n";
    imprimirLog(log);

    return 0;
}
