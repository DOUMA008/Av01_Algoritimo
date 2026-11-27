#include <stdio.h>
#include <string.h>

#define MAX_PACIENTES 300

typedef struct {
    char genero;
    int idade;
    int gestante;
    int lactante;
    int necessidadeEspecial;
    int obesidade;

    char codigoCategoria[5];
    char categoria[20];

    int numeroSenha;

} Paciente;


typedef struct {
    char codigoCategoria[5];
    char categoria[20];
    int numeroSenha;
} Senha;


typedef struct {
    Senha urgentes[300];
    Senha preferenciais[300];
    Senha normais[300];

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
    Atendimento registros[300];
    int totalAtendimentos;
} Historico;



void inicializarFila(Fila *fila);
int adicionarSenha(Fila *fila, Senha senha);
void exibirPainel(Fila fila, Senha senhaAtual, int existeSenhaAtual);

void inicializarHistorico(Historico *historico);
int consultarProximaSenha(Fila *fila);

int registrarChamada(
    Fila *fila,
    Atendimento *atual,
    int *existeAtendimento
);

void identificarSenhaEmAtendimento(
    Atendimento *atual,
    int existeAtendimento
);

int finalizarAtendimento(
    Atendimento *atual,
    int *existeAtendimento,
    Historico *historico
);

void atualizarFila(Fila *fila);
void exibirHistorico(Historico historico);

int cadastrarPaciente(
    Paciente pacientes[],
    int *totalPacientes,
    int *proximoNormal,
    int *proximoPreferencial,
    int *proximoUrgente
);


int main() {

    Paciente pacientes[MAX_PACIENTES];

    int totalPacientes = 0;

    int proximoNormal = 1;
    int proximoPreferencial = 1;
    int proximoUrgente = 1;

    Fila fila;
    inicializarFila(&fila);

    Historico historico;
    inicializarHistorico(&historico);

    Atendimento atendimentoAtual;
    int existeAtendimento = 0;

    int opcao;

    do {

        printf("\n====================================\n");
        printf("     SISTEMA DE SENHAS CLINICAS     \n");
        printf("====================================\n");

        printf("1 - Cadastrar paciente e emitir senha\n");
        printf("2 - Consultar proxima senha\n");
        printf("3 - Registrar chamada do paciente\n");
        printf("4 - Identificar senha em atendimento\n");
        printf("5 - Finalizar atendimento\n");
        printf("6 - Exibir painel de chamadas\n");
        printf("7 - Exibir historico de atendimentos\n");
        printf("0 - Sair\n");

        printf("====================================\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {

            printf("\nOpcao invalida!\n");

            while (getchar() != '\n');

            opcao = -1;

            continue;

        }

        switch (opcao) {

            case 1: {

                if (totalPacientes >= MAX_PACIENTES) {

                    printf("\nLimite de pacientes atingido!\n");
                    break;

                }

                if (
                    cadastrarPaciente(
                        pacientes,
                        &totalPacientes,
                        &proximoNormal,
                        &proximoPreferencial,
                        &proximoUrgente
                    )
                ) {

                    Paciente novoPaciente =
                        pacientes[totalPacientes - 1];

                    Senha novaSenha;

                    strcpy(
                        novaSenha.codigoCategoria,
                        novoPaciente.codigoCategoria
                    );

                    strcpy(
                        novaSenha.categoria,
                        novoPaciente.categoria
                    );

                    novaSenha.numeroSenha =
                        novoPaciente.numeroSenha;

                    adicionarSenha(&fila, novaSenha);

                }

                break;

            }


            case 2:

                consultarProximaSenha(&fila);

                break;


            case 3:

                registrarChamada(
                    &fila,
                    &atendimentoAtual,
                    &existeAtendimento
                );

                break;


            case 4:

                identificarSenhaEmAtendimento(
                    &atendimentoAtual,
                    existeAtendimento
                );

                break;


            case 5:

                if (
                    finalizarAtendimento(
                        &atendimentoAtual,
                        &existeAtendimento,
                        &historico
                    )
                ) {

                    atualizarFila(&fila);

                }

                break;


            case 6: {

                Senha senhaAtual = {0};

                if (existeAtendimento) {

                    strcpy(
                        senhaAtual.codigoCategoria,
                        atendimentoAtual.codigoCategoria
                    );

                    strcpy(
                        senhaAtual.categoria,
                        atendimentoAtual.categoria
                    );

                    senhaAtual.numeroSenha =
                        atendimentoAtual.numeroSenha;

                }

                exibirPainel(
                    fila,
                    senhaAtual,
                    existeAtendimento
                );

                break;

            }


            case 7:

                exibirHistorico(historico);

                break;


            case 0:

                printf("\nEncerrando o sistema...\n");

                break;


            default:

                printf("\nOpcao inexistente! Tente novamente.\n");

                break;

        }

    } while (opcao != 0);

    return 0;

}
