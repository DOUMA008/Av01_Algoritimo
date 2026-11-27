#include <stdio.h>
#include <string.h>

#define MAX_FILA 300

typedef struct {
    char codigoCategoria[5];
    char categoria[20];
    int numeroSenha;
} Senha;


typedef struct {
    Senha urgentes[MAX_FILA];
    Senha preferenciais[MAX_FILA];
    Senha normais[MAX_FILA];

    int qtdUrgentes;
    int qtdPreferenciais;
    int qtdNormais;

} Fila;


void inicializarFila(Fila *fila) {

    fila->qtdUrgentes = 0;
    fila->qtdPreferenciais = 0;
    fila->qtdNormais = 0;

}


int adicionarSenha(Fila *fila, Senha senha) {

    if (senha.codigoCategoria[0] == 'U') {

        if (fila->qtdUrgentes >= MAX_FILA) {
            printf("Fila urgente cheia!\n");
            return 0;
        }

        fila->urgentes[fila->qtdUrgentes] = senha;
        fila->qtdUrgentes++;

    }

    else if (senha.codigoCategoria[0] == 'P') {

        if (fila->qtdPreferenciais >= MAX_FILA) {
            printf("Fila preferencial cheia!\n");
            return 0;
        }

        fila->preferenciais[fila->qtdPreferenciais] = senha;
        fila->qtdPreferenciais++;

    }

    else if (senha.codigoCategoria[0] == 'N') {

        if (fila->qtdNormais >= MAX_FILA) {
            printf("Fila normal cheia!\n");
            return 0;
        }

        fila->normais[fila->qtdNormais] = senha;
        fila->qtdNormais++;

    }

    else {
        printf("Categoria de senha invalida!\n");
        return 0;
    }

    return 1;

}


void removerPrimeiraSenha(
    Senha fila[],
    int *quantidade,
    Senha *senhaAtual
) {

    *senhaAtual = fila[0];

    for (int i = 0; i < *quantidade - 1; i++) {
        fila[i] = fila[i + 1];
    }

    (*quantidade)--;

}


int chamarProxima(Fila *fila, Senha *senhaAtual) {

    if (fila->qtdUrgentes > 0) {

        removerPrimeiraSenha(
            fila->urgentes,
            &fila->qtdUrgentes,
            senhaAtual
        );

        return 1;
    }

    else if (fila->qtdPreferenciais > 0) {

        removerPrimeiraSenha(
            fila->preferenciais,
            &fila->qtdPreferenciais,
            senhaAtual
        );

        return 1;
    }

    else if (fila->qtdNormais > 0) {

        removerPrimeiraSenha(
            fila->normais,
            &fila->qtdNormais,
            senhaAtual
        );

        return 1;
    }

    printf("Nao existem pacientes aguardando!\n");

    return 0;

}


void exibirFila(Senha fila[], int quantidade) {

    for (int i = 0; i < quantidade; i++) {

        printf("%c%03d - %s\n",
               fila[i].codigoCategoria[0],
               fila[i].numeroSenha,
               fila[i].categoria);

    }

}


void exibirPainel(
    Fila fila,
    Senha senhaAtual,
    int existeSenhaAtual
) {

    printf("\n");
    printf("====================================\n");
    printf("       PAINEL DE ATENDIMENTO        \n");
    printf("====================================\n");

    printf("\nSENHA ATUAL:\n");

    if (existeSenhaAtual) {

        printf("%c%03d\n",
               senhaAtual.codigoCategoria[0],
               senhaAtual.numeroSenha);

        printf("Categoria: %s\n",
               senhaAtual.categoria);

    } else {

        printf("Nenhuma senha chamada.\n");

    }

    printf("\nPROXIMAS SENHAS:\n");

    printf("\n--- URGENTES ---\n");
    exibirFila(fila.urgentes, fila.qtdUrgentes);

    printf("\n--- PREFERENCIAIS ---\n");
    exibirFila(fila.preferenciais,
               fila.qtdPreferenciais);

    printf("\n--- NORMAIS ---\n");
    exibirFila(fila.normais, fila.qtdNormais);

    printf("\nQUANTIDADE EM ESPERA:\n");

    printf("Urgentes: %d\n", fila.qtdUrgentes);

    printf("Preferenciais: %d\n",
           fila.qtdPreferenciais);

    printf("Normais: %d\n", fila.qtdNormais);

    printf("Total: %d\n",
           fila.qtdUrgentes +
           fila.qtdPreferenciais +
           fila.qtdNormais);

    printf("\n====================================\n");

}
