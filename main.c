#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A inclusao de locale.h e setlocale() e mantida como precaucao para simbolos, mas
// o codigo foi limpo de acentos fortes para garantir a compatibilidade maxima.
#include <locale.h>

// --- I. DEFINICOES GLOBAIS ---

// Constantes
#define TAMANHO_FILA 5  // 5 pecas futuras na fila (Fila Circular)
#define TAMANHO_PILHA 3 // Capacidade maxima da pilha de reserva
#define NOME_MAX 20     // Tamanho maximo para o nome da peca

// Struct para representar uma Peca (Tetromino)
typedef struct {
    char nome[NOME_MAX];
} Peca;

// Struct da Fila Circular (FIFO - First In, First Out)
typedef struct {
    Peca dados[TAMANHO_FILA];
    int frente;
    int tras;
    int contador;
} Fila;

// Struct da Pilha (LIFO - Last In, First Out)
typedef struct {
    Peca dados[TAMANHO_PILHA];
    int topo;
} Pilha;

// Funcao auxiliar para criar pecas
Peca criarPeca(const char *nome) {
    Peca novaPeca;
    strncpy(novaPeca.nome, nome, NOME_MAX - 1);
    novaPeca.nome[NOME_MAX - 1] = '\0';
    return novaPeca;
}

// --- II. IMPLEMENTACAO DA FILA (PECAS FUTURAS) ---

void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->contador = 0;
}

int filaVazia(Fila *f) {
    return f->contador == 0;
}

int filaCheia(Fila *f) {
    return f->contador == TAMANHO_FILA;
}

int inserirFila(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("⚠️ Erro: Fila de pecas futuras cheia. Nao e possivel inserir.\n");
        return 0;
    }

    f->tras = (f->tras + 1) % TAMANHO_FILA;
    f->dados[f->tras] = p;
    f->contador++;
    return 1;
}

int removerFila(Fila *f, Peca *p) {
    if (filaVazia(f)) {
        printf("⚠️ Erro: Fila de pecas futuras vazia. Nao ha o que remover.\n");
        return 0;
    }

    *p = f->dados[f->frente];
    f->frente = (f->frente + 1) % TAMANHO_FILA;
    f->contador--;
    return 1;
}

void exibirFila(Fila *f) {
    if (filaVazia(f)) {
        printf("[ Fila de Pecas Futuras: VAZIA ]\n");
        return;
    }

    printf("[ Fila de Pecas Futuras (%d/%d): ", f->contador, TAMANHO_FILA);
    int i, j = f->frente;
    for (i = 0; i < f->contador; i++) {
        printf("%s", f->dados[j].nome);
        if (i < f->contador - 1) {
            printf(" -> ");
        }
        j = (j + 1) % TAMANHO_FILA;
    }
    printf(" ]\n");
}

// --- III. IMPLEMENTACAO DA PILHA (PECAS DE RESERVA) ---

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == TAMANHO_PILHA - 1;
}

int empilhar(Pilha *p, Peca peca) {
    if (pilhaCheia(p)) {
        printf("⚠️ Erro: Pilha de reserva cheia. Maximo de %d pecas reservadas.\n", TAMANHO_PILHA);
        return 0;
    }

    p->topo++;
    p->dados[p->topo] = peca;
    return 1;
}

int desempilhar(Pilha *p, Peca *peca) {
    if (pilhaVazia(p)) {
        printf("⚠️ Erro: Pilha de reserva vazia. Nenhuma peca para recuperar.\n");
        return 0;
    }

    *peca = p->dados[p->topo];
    p->topo--;
    return 1;
}

void exibirPilha(Pilha *p) {
    if (pilhaVazia(p)) {
        printf("[ Pilha de Reserva: VAZIA ]\n");
        return;
    }

    printf("[ Pilha de Reserva (%d/%d): ", p->topo + 1, TAMANHO_PILHA);
    int i;
    for (i = p->topo; i >= 0; i--) {
        printf("%s", p->dados[i].nome);
        if (i > 0) {
            printf(" <- ");
        }
    }
    printf(" ] (TOPO)\n");
}

// --- IV. FUNCOES DE INTEGRACAO (TROCA E REORGANIZACAO) ---

// Troca a peca da FRENTE da fila com a peca do TOPO da pilha
void trocarPecaFilaPilha(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("❌ Falha na Troca: A Fila OU a Pilha estao vazias. Ambas precisam ter pecas.\n");
        return;
    }

    Peca pecaFila = f->dados[f->frente];
    Peca pecaPilha = p->dados[p->topo];

    // Realiza a Troca
    f->dados[f->frente] = pecaPilha;
    p->dados[p->topo] = pecaFila;

    printf("\nTROCA REALIZADA COM SUCESSO!\n");
    printf("   - Peca '%s' (Fila) trocada com a Peca '%s' (Pilha).\n", pecaFila.nome, pecaPilha.nome);
}

// Reorganiza a Fila e a Pilha, trocando N pecas
void reorganizarPecas(Fila *f, Pilha *p, int num_trocas) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("❌ Falha na Reorganizacao: A Fila OU a Pilha estao vazias.\n");
        return;
    }

    int i;
    int pecasTrocadas = 0;

    printf("\nINICIANDO REORGANIZACAO: Troca de parte da Fila com a Pilha...\n");

    int limite = num_trocas;
    if (limite > p->topo + 1) {
        limite = p->topo + 1;
    }
    if (limite > f->contador) {
        limite = f->contador;
    }

    for (i = 0; i < limite; i++) {
        int idxFila = (f->frente + i) % TAMANHO_FILA;
        int idxPilha = p->topo - i;

        Peca tempFila = f->dados[idxFila];
        Peca tempPilha = p->dados[idxPilha];

        f->dados[idxFila] = tempPilha;
        p->dados[idxPilha] = tempFila;

        pecasTrocadas++;
        printf("   - Troca %d: '%s' (Fila) <-> '%s' (Pilha)\n", i + 1, tempFila.nome, tempPilha.nome);
    }

    printf("✅ Reorganizacao Concluida. Total de %d pecas trocadas.\n", pecasTrocadas);
}

// Funcao para exibir o estado atual
void exibirEstado(Fila *f, Pilha *p) {
    printf("\n--- ESTADO ATUAL DO JOGO ---\n");
    exibirFila(f);
    exibirPilha(p);
    printf("---------------------------\n");
}

// --- V. FUNCAO PRINCIPAL (MAIN) ---

int main() {
    // Configura a localizacao para portugues para exibir caracteres de status (como '✅')
    setlocale(LC_ALL, "Portuguese");

    Fila filaPecas;
    Pilha pilhaReserva;
    Peca pecaAux; // Mantida, pois sera usada nas operacoes de remocao/troca.
    int opcao;

    // Inicializacao das estruturas
    inicializarFila(&filaPecas);
    inicializarPilha(&pilhaReserva);

    // Dados iniciais (simulacao)
    inserirFila(&filaPecas, criarPeca("I"));
    inserirFila(&filaPecas, criarPeca("J"));
    inserirFila(&filaPecas, criarPeca("L"));
    inserirFila(&filaPecas, criarPeca("O"));
    empilhar(&pilhaReserva, criarPeca("T"));

    printf("Bem-vindo ao Gerenciamento de Pecas do Tetris Stack!\n");

    do {
        exibirEstado(&filaPecas, &pilhaReserva);
        printf("\nMenu de Acoes:\n");
        printf("1. Jogar Proxima Peca (Remove da Fila)\n");
        printf("2. Reservar Peca (Pega da Fila e Empilha na Reserva)\n");
        printf("3. Recuperar Peca Reservada (Desempilha e Joga)\n");
        printf("4. Nova Peca (Insere na Fila)\n");
        printf("5. Trocar Peca da Fila com o Topo da Pilha (Simples)\n");
        printf("6. Reorganizar (Trocar N pecas entre Fila e Pilha)\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");

        // Limpa o buffer de entrada antes de ler a opcao
        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            opcao = -1;
        }

        switch (opcao) {
            case 1:
                if (removerFila(&filaPecas, &pecaAux)) {
                    printf("✅ Peca '%s' removida da fila e **JOGADA**.\n", pecaAux.nome);
                }
                break;

            case 2: {
                if (removerFila(&filaPecas, &pecaAux)) {
                    if (empilhar(&pilhaReserva, pecaAux)) {
                        printf("✅ Peca '%s' removida da fila e **RESERVADA** (Empilhada).\n", pecaAux.nome);
                    }
                }
                break;
            }
            case 3:
                if (desempilhar(&pilhaReserva, &pecaAux)) {
                    printf("✅ Peca '%s' **RECUPERADA** (Desempilhada) e JOGADA.\n", pecaAux.nome);
                }
                break;

            case 4: {
                char nome[NOME_MAX];
                printf("Digite o nome da nova peca (ex: I, Z): ");
                scanf("%s", nome);
                pecaAux = criarPeca(nome);
                if (inserirFila(&filaPecas, pecaAux)) {
                    printf("✅ Peca '%s' **INSERIDA** na fila de futuras.\n", pecaAux.nome);
                }
                break;
            }
            case 5:
                trocarPecaFilaPilha(&filaPecas, &pilhaReserva);
                break;

            case 6: {
                int n;
                printf("Quantas pecas (N) da Fila voce deseja trocar com a Pilha (max %d)? ", TAMANHO_PILHA);
                if (scanf("%d", &n) != 1) {
                    while (getchar() != '\n');
                    n = 0;
                    printf("Entrada invalida. Nenhuma troca realizada.\n");
                }
                reorganizarPecas(&filaPecas, &pilhaReserva, n);
                break;
            }
            case 0:
                printf("Saindo do simulador. Ate logo!\n");
                break;

            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    return 0;
}
