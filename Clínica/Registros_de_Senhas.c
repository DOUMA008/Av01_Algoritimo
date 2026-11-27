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


void classificarPaciente(Paciente *paciente);


int lerSimOuNao(char pergunta[]) {

    int resposta;

    do {

        printf("%s (1-Sim / 0-Nao): ", pergunta);

        if (scanf("%d", &resposta) != 1) {

            printf("Entrada invalida! Digite 1 ou 0.\n");

            while (getchar() != '\n');

            resposta = -1;

        }

        else if (resposta != 0 && resposta != 1) {

            printf("Digite apenas 1 ou 0.\n");

        }

    } while (resposta != 0 && resposta != 1);

    return resposta;

}


int cadastrarPaciente(
    Paciente pacientes[],
    int *totalPacientes,
    int *proximoNormal,
    int *proximoPreferencial,
    int *proximoUrgente
) {

    Paciente novoPaciente;


    if (*totalPacientes >= MAX_PACIENTES) {

        printf("\nLimite de pacientes atingido!\n");
        return 0;

    }

    printf("\n====================================\n");
    printf("       CADASTRO DE PACIENTE         \n");
    printf("====================================\n");


    do {

        printf("Genero (M/F): ");
        scanf(" %c", &novoPaciente.genero);

        if (
            novoPaciente.genero != 'M' &&
            novoPaciente.genero != 'm' &&
            novoPaciente.genero != 'F' &&
            novoPaciente.genero != 'f'
        ) {

            printf("Genero invalido! Digite M ou F.\n");

        }

    } while (
        novoPaciente.genero != 'M' &&
        novoPaciente.genero != 'm' &&
        novoPaciente.genero != 'F' &&
        novoPaciente.genero != 'f'
    );


    if (novoPaciente.genero == 'm') {
        novoPaciente.genero = 'M';
    }

    if (novoPaciente.genero == 'f') {
        novoPaciente.genero = 'F';
    }


    do {

        printf("Idade: ");

        if (scanf("%d", &novoPaciente.idade) != 1) {

            printf("Idade invalida! Digite um numero inteiro.\n");

            while (getchar() != '\n');

            novoPaciente.idade = -1;

        }

        else if (novoPaciente.idade < 0) {

            printf("A idade nao pode ser negativa!\n");

        }

    } while (novoPaciente.idade < 0);


    if (novoPaciente.genero == 'F') {

        novoPaciente.gestante =
            lerSimOuNao("A paciente esta gestante?");

        novoPaciente.lactante =
            lerSimOuNao("A paciente e lactante?");

    }

    else {

        novoPaciente.gestante = 0;
        novoPaciente.lactante = 0;

    }


    novoPaciente.necessidadeEspecial =
        lerSimOuNao("Apresenta necessidade especial?");

    novoPaciente.obesidade =
        lerSimOuNao("Possui condicao de obesidade?");


    classificarPaciente(&novoPaciente);


    if (novoPaciente.codigoCategoria[0] == 'U') {

        novoPaciente.numeroSenha = *proximoUrgente;
        (*proximoUrgente)++;

    }

    else if (novoPaciente.codigoCategoria[0] == 'P') {

        novoPaciente.numeroSenha = *proximoPreferencial;
        (*proximoPreferencial)++;

    }

    else {

        novoPaciente.numeroSenha = *proximoNormal;
        (*proximoNormal)++;

    }


    pacientes[*totalPacientes] = novoPaciente;

    (*totalPacientes)++;


    printf("\n====================================\n");
    printf("       CADASTRO REALIZADO!          \n");
    printf("====================================\n");

    printf("Senha emitida: %c%03d\n",
           novoPaciente.codigoCategoria[0],
           novoPaciente.numeroSenha);

    printf("Categoria: %s\n", novoPaciente.categoria);

    printf("====================================\n");

    return 1;

}
