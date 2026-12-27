#ifndef PROFESSOR_H
#define PROFESSOR_H

// Estrutura que representa um professor cadastrado
// no sistema ConectaTCC.

typedef struct Professor {

    // Identificador único do professor.
    // Não utilizaremos o nome como identificador,
    // pois podem existir professores com nomes iguais.
    int id;

    // Nome completo do professor.
    char nome[100];

} Professor;

#endif
