# Sistema de Gerenciamento de Senhas

## Sobre o projeto

Este projeto foi desenvolvido como atividade do curso de Análise e Desenvolvimento de Sistemas (ADS), utilizando a linguagem C.

A ideia é criar um sistema para organizar as senhas de atendimento de uma clínica, facilitando o controle dos pacientes e a ordem em que eles serão atendidos.

O sistema permite cadastrar pacientes, gerar senhas automaticamente e organizar as filas de acordo com as prioridades de atendimento.

## O que o sistema faz?

- Cadastra os pacientes e suas informações.
- Identifica automaticamente a categoria de atendimento.
- Gera senhas para cada paciente.
- Organiza as filas de acordo com a prioridade.
- Permite consultar a próxima senha.
- Registra a chamada dos pacientes.
- Mostra qual paciente está em atendimento.
- Permite finalizar os atendimentos.
- Atualiza a fila após cada atendimento.
- Guarda o histórico dos atendimentos realizados.

## Classificação das senhas

O sistema possui três categorias de atendimento:

| Categoria | Código | Prioridade |
|---|---|---|
| Normal | N | Pacientes sem prioridade especial. |
| Preferencial | P | Gestantes, lactantes, pessoas com necessidades especiais, pessoas com obesidade, mulheres a partir de 60 anos e homens a partir de 65 anos. |
| Urgente | U | Pacientes com mais de 80 anos. |

A ordem de atendimento é: urgente, preferencial e normal.

Dentro de cada categoria, os pacientes são chamados pela ordem em que receberam suas senhas.

## Organização dos arquivos

Para facilitar o desenvolvimento, o projeto foi dividido em cinco arquivos:

- **main.c:** responsável pelo menu principal e pela integração do sistema.
- **classificacao_senhas.c:** realiza a classificação dos pacientes.
- **painel_chamadas.c:** organiza as filas e mostra o painel de chamadas.
- **registro_atendimentos.c:** controla as chamadas, finaliza os atendimentos e registra o histórico.
- **registro_senhas.c:** realiza o cadastro dos pacientes e a emissão das senhas.

## Tecnologias e conceitos utilizados

- Linguagem C.
- Funções.
- Structs.
- Vetores.
- Condições (if e else).
- Estruturas de repetição.
- Modularização.

## Como compilar e executar

Para compilar o projeto utilizando o GCC, abra o terminal na pasta onde estão os arquivos e execute:

```bash
gcc main.c classificacao_senhas.c painel_chamadas.c registro_atendimentos.c registro_senhas.c -o sistema
```

Depois, para executar no Windows:

```bash
sistema.exe
```

Também é possível utilizar um compilador online que permita trabalhar com vários arquivos em C.

## Objetivo do trabalho

Com esse projeto, colocamos em prática os conteúdos estudados durante o curso, principalmente a criação de funções, a organização do código em módulos e o uso de estruturas de dados em linguagem C.
