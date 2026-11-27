#include <stdio.h>
#include <string.h>

#define MAX_FILA 300
#define MAX_ATENDIMENTOS 300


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


typedef struct {
    char codigoCategoria[5];
    char categoria[20];
    int numeroSenha;
    int atendido;
} Atendimento;


typedef struct {
    Atendimento registros[MAX_ATENDIMENTOS];
    int totalAtendimentos;
} Historico;


void inicializarHistorico(Historico *historico) {

    historico->totalAtendimentos = 0;

}


int consultarProximaSenha(Fila *fila) {

    Senha proxima;

    if (fila->qtdUrgentes > 0) {
        proxima = fila->urgentes[0];
    }

    else if (fila->qtdPreferenciais > 0) {
        proxima = fila->preferenciais[0];
    }

    else if (fila->qtdNormais > 0) {
        proxima = fila->normais[0];
    }

    else {
        printf("\nNao existem senhas aguardando!\n");
        return 0;
    }

    printf("\nProxima senha: %c%03d\n",
           proxima.codigoCategoria[0],
           proxima.numeroSenha);

    printf("Categoria: %s\n", proxima.categoria);

    return 1;

}


void removerSenhaDaFila(
    Senha fila[],
    int *quantidade,
    Senha *senha
) {

    *senha = fila[0];

    for (int i = 0; i < *quantidade - 1; i++) {
        fila[i] = fila[i + 1];
    }

    (*quantidade)--;

}


int registrarChamada(
    Fila *fila,
    Atendimento *atual,
    int *existeAtendimento
) {

    Senha senha;

    if (*existeAtendimento == 1) {
        printf("\nJa existe um paciente em atendimento!\n");
        return 0;
    }

    if (fila->qtdUrgentes > 0) {

        removerSenhaDaFila(
            fila->urgentes,
            &fila->qtdUrgentes,
            &senha
        );

    }

    else if (fila->qtdPreferenciais > 0) {

        removerSenhaDaFila(
            fila->preferenciais,
            &fila->qtdPreferenciais,
            &senha
        );

    }

    else if (fila->qtdNormais > 0) {

        removerSenhaDaFila(
            fila->normais,
            &fila->qtdNormais,
            &senha
        );

    }

    else {
        printf("\nNao existem pacientes aguardando!\n");
        return 0;
    }

    strcpy(atual->codigoCategoria, senha.codigoCategoria);
    strcpy(atual->categoria, senha.categoria);

    atual->numeroSenha = senha.numeroSenha;
    atual->atendido = 0;

    *existeAtendimento = 1;

    printf("\nPaciente chamado com sucesso!\n");

    printf("Senha: %c%03d\n",
           atual->codigoCategoria[0],
           atual->numeroSenha);

    return 1;

}


void identificarSenhaEmAtendimento(
    Atendimento *atual,
    int existeAtendimento
) {

    if (existeAtendimento == 0) {
        printf("\nNenhum paciente em atendimento!\n");
        return;
    }

    printf("\n====================================\n");
    printf("         EM ATENDIMENTO             \n");
    printf("====================================\n");

    printf("Senha: %c%03d\n",
           atual->codigoCategoria[0],
           atual->numeroSenha);

    printf("Categoria: %s\n", atual->categoria);

    printf("Status: Em atendimento\n");

    printf("====================================\n");

}


int finalizarAtendimento(
    Atendimento *atual,
    int *existeAtendimento,
    Historico *historico
) {

    if (*existeAtendimento == 0) {
        printf("\nNao existe atendimento para finalizar!\n");
        return 0;
    }

    if (historico->totalAtendimentos >= MAX_ATENDIMENTOS) {
        printf("\nLimite de atendimentos atingido!\n");
        return 0;
    }

    atual->atendido = 1;

    historico->registros[
        historico->totalAtendimentos
    ] = *atual;

    historico->totalAtendimentos++;

    printf("\nAtendimento finalizado com sucesso!\n");

    printf("Senha atendida: %c%03d\n",
           atual->codigoCategoria[0],
           atual->numeroSenha);

    *existeAtendimento = 0;

    return 1;

}


void atualizarFila(Fila *fila) {

    printf("\n====================================\n");
    printf("          FILA ATUALIZADA           \n");
    printf("====================================\n");

    printf("Urgentes aguardando: %d\n",
           fila->qtdUrgentes);

    printf("Preferenciais aguardando: %d\n",
           fila->qtdPreferenciais);

    printf("Normais aguardando: %d\n",
           fila->qtdNormais);

    printf("Total aguardando: %d\n",
           fila->qtdUrgentes +
           fila->qtdPreferenciais +
           fila->qtdNormais);

    printf("\nProxima senha:\n");

    consultarProximaSenha(fila);

    printf("====================================\n");

}


void exibirHistorico(Historico historico) {

    printf("\n====================================\n");
    printf("       HISTORICO DE ATENDIMENTOS    \n");
    printf("====================================\n");

    if (historico.totalAtendimentos == 0) {

        printf("Nenhum atendimento registrado.\n");

    }

    else {

        for (int i = 0; i < historico.totalAtendimentos; i++) {

            printf("\nSenha: %c%03d\n",
                   historico.registros[i].codigoCategoria[0],
                   historico.registros[i].numeroSenha);

            printf("Categoria: %s\n",
                   historico.registros[i].categoria);

            printf("Status: Atendido\n");

        }

    }

    printf("\nTotal de atendimentos: %d\n",
           historico.totalAtendimentos);

    printf("====================================\n");

}
