#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
   ¿Qué entra?    -> char *token (Palabra extraída de la línea de código)
   ¿Qué hace?     -> Compara el token contra un arreglo de palabras reservadas del lenguaje C.
   ¿Qué retorna?  -> int (1 si es palabra reservada, 0 si no lo es)
*/
int es_reservada(char *token) {
    const char *reservadas[] = {"int", "float", "char", "void", "if", "else", "while", "for", "return"};
    int total = 9;
    
    for (int i = 0; i < total; i++) {
        if (strcmp(token, reservadas[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char *token (Cadena extraída de la línea de código)
   ¿Qué hace?     -> Verifica si todos los caracteres del token son dígitos numéricos (o un punto decimal).
   ¿Qué retorna?  -> int (1 si es un número válido, 0 si no lo es)
*/
int es_numero(char *token) {
    int puntos = 0;
    int digitos = 0;
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '.') {
            puntos++;
            if (puntos > 1) return 0;
        } else if (token[i] >= '0' && token[i] <= '9') {
            digitos++;
        } else {
            return 0;
        }
    }
    return digitos > 0;
}

/*
   ¿Qué entra?    -> char *token (Cadena extraída de la línea de código)
   ¿Qué hace?     -> Valida si el token cumple con la regla de identificador (inicia con letra o '_', seguido de letras, números o '_').
   ¿Qué retorna?  -> int (1 si es identificador válido, 0 si no lo es)
*/
int es_identificador(char *token) {
    char c = token[0];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')) {
        return 0;
    }
    for (int i = 1; token[i] != '\0'; i++) {
        c = token[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) {
            return 0;
        }
    }
    return 1;
}

/*
   ¿Qué entra?    -> char *linea (Cadena de texto con una línea del archivo)
   ¿Qué hace?     -> Divide la línea en tokens y los clasifica en palabras reservadas, números, identificadores o errores léxicos.
   ¿Qué retorna?  -> void (No retorna ningún valor)
*/
void separar_tokens(char *linea) {
    char *token = strtok(linea, " \t\n\r");
    while (token != NULL) {
        if (es_reservada(token)) {
            printf("Palabra reservada: %s\n", token);
        } else if (es_numero(token)) {
            printf("Numero: %s\n", token);
        } else if (es_identificador(token)) {
            printf("Identificador: %s\n", token);
        } else {
            printf("Simbolo o token no reconocido: %s\n", token);
        }
        token = strtok(NULL, " \t\n\r");
    }
}

/*
   ¿Qué entra?    -> void (Ningún parámetro inicial)
   ¿Qué hace?     -> Abre el archivo codigo.txt y manda cada línea a la función separar_tokens.
   ¿Qué retorna?  -> int (0 al terminar con éxito, 1 si hay error de apertura)
*/
int main() {
    FILE *f = fopen("codigo.txt", "r");
    char buffer[100];

    if (!f) return 1;

    while (fgets(buffer, sizeof(buffer), f)) {
        separar_tokens(buffer);
    }

    fclose(f);
    return 0;
}

    fclose(f);
    return 0;
}
