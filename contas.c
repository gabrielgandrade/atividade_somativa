#include <stdio.h>
#include <string.h>

typedef struct {
    int numero;
    char nome[50];
    float saldo;
} Cliente;

void cadastrar(FILE *arq) {
    Cliente c;
    int pos;

    printf("Posicao: ");
    scanf("%d", &pos);

    printf("Numero da conta: ");
    scanf("%d", &c.numero);

    printf("Nome: ");
    scanf("%s", c.nome);

    printf("Saldo: ");
    scanf("%f", &c.saldo);

    fseek(arq, pos * sizeof(Cliente), SEEK_SET);
    fwrite(&c, sizeof(Cliente), 1, arq);

    printf("Cadastrado com sucesso!\n");
}

void consultar(FILE *arq) {
    Cliente c;
    int num;

    printf("Numero da conta: ");
    scanf("%d", &num);

    rewind(arq);
    while (fread(&c, sizeof(Cliente), 1, arq) == 1) {
        if (c.numero == num) {
            printf("Conta: %d\n", c.numero);
            printf("Nome: %s\n", c.nome);
            printf("Saldo: R$ %.2f\n", c.saldo);
            return;
        }
    }
    printf("Cliente nao encontrado.\n");
}

void atualizar(FILE *arq) {
    Cliente c;
    int num;
    long pos;

    printf("Numero da conta: ");
    scanf("%d", &num);

    rewind(arq);
    while (1) {
        pos = ftell(arq);
        if (fread(&c, sizeof(Cliente), 1, arq) != 1) break;
        if (c.numero == num) {
            printf("Saldo atual: R$ %.2f\n", c.saldo);
            printf("Novo saldo: ");
            scanf("%f", &c.saldo);
            fseek(arq, pos, SEEK_SET);
            fwrite(&c, sizeof(Cliente), 1, arq);
            printf("Saldo atualizado!\n");
            return;
        }
    }
    printf("Cliente nao encontrado.\n");
}

void encerrar(FILE *arq) {
    Cliente c;
    int num;
    long pos;

    printf("Numero da conta: ");
    scanf("%d", &num);

    rewind(arq);
    while (1) {
        pos = ftell(arq);
        if (fread(&c, sizeof(Cliente), 1, arq) != 1) break;
        if (c.numero == num) {
            c.numero = -1;
            fseek(arq, pos, SEEK_SET);
            fwrite(&c, sizeof(Cliente), 1, arq);
            printf("Conta encerrada.\n");
            return;
        }
    }
    printf("Cliente nao encontrado.\n");
}

void listar(FILE *arq) {
    Cliente c;
    int total = 0;

    printf("\n--- Lista de clientes ---\n");
    rewind(arq);
    while (fread(&c, sizeof(Cliente), 1, arq) == 1) {
        if (c.numero > 0) {
            printf("Conta: %d | Nome: %s | Saldo: R$ %.2f\n", c.numero, c.nome, c.saldo);
            total++;
        }
    }
    if (total == 0) {
        printf("Nenhum cliente cadastrado.\n");
    }
}

int main() {
    FILE *arq;
    int opcao;

    arq = fopen("contas.bin", "r+b");
    if (arq == NULL) {
        arq = fopen("contas.bin", "w+b");
    }

    do {
        printf("\n1. Cadastrar\n");
        printf("2. Consultar\n");
        printf("3. Atualizar saldo\n");
        printf("4. Encerrar conta\n");
        printf("5. Listar\n");
        printf("6. Reiniciar leitura\n");
        printf("7. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: atualizar(arq); break;
            case 4: encerrar(arq); break;
            case 5: listar(arq); break;
            case 6: rewind(arq); printf("Leitura reiniciada.\n"); break;
            case 7: printf("Saindo...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 7);

    fclose(arq);
    return 0;
}