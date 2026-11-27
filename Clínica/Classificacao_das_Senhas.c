#include <stdio.h>
#include <string.h>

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


void classificarPaciente(Paciente *paciente) {

    if (paciente->idade > 80) {

        strcpy(paciente->codigoCategoria, "U001");
        strcpy(paciente->categoria, "Urgente");

    }

    else if (
        paciente->gestante == 1 ||
        paciente->lactante == 1 ||
        paciente->necessidadeEspecial == 1 ||
        paciente->obesidade == 1 ||
        (paciente->genero == 'F' &&
         paciente->idade >= 60) ||
        (paciente->genero == 'M' &&
         paciente->idade >= 65)
    ) {

        strcpy(paciente->codigoCategoria, "P001");
        strcpy(paciente->categoria, "Preferencial");

    }

    else {

        strcpy(paciente->codigoCategoria, "N001");
        strcpy(paciente->categoria, "Normal");

    }

}
