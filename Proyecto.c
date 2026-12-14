#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
   ¿Qué entra?    -> const char *linea (Cadena de texto correspondiente a una línea del archivo)
   ¿Qué hace?     -> Revisa si la línea está vacía o contiene únicamente espacios, tabuladores o saltos de línea.
   ¿Qué retorna?  -> int (1 si la línea está vacía, 0 si tiene algún otro carácter)
*/
int es_linea_vacia(const char *linea) {
    for (int i = 0; linea[i] != '\0'; i++) {
        char c = linea[i];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            return 0;
        }
    }
    return 1;
}

/*
   ¿Qué entra?    -> char c (Carácter individual de la línea de código)
   ¿Qué hace?     -> Identifica si el carácter es un delimitador que debe separarse como token propio.
   ¿Qué retorna?  -> int (1 si es delimitador separable, 0 si no lo es)
*/
int es_delimitador_aislado(char c) {
    const char delims[] = {';', ',', ':', '(', ')', '{', '}', '[', ']'};
    int total = 9;
    for (int i = 0; i < total; i++) {
        if (c == delims[i]) {
            return 1;
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char c (Carácter individual de la línea de código)
   ¿Qué hace?     -> Indica si el carácter puede iniciar o formar parte de un operador simple o doble.
   ¿Qué retorna?  -> int (1 si es carácter de operador, 0 si no lo es)
*/
int es_caracter_operador(char c) {
    const char ops[] = {'=', '+', '-', '*', '/', '<', '>', '!', '&', '|'};
    int total = 10;
    for (int i = 0; i < total; i++) {
        if (c == ops[i]) {
            return 1;
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char a, char b (Dos caracteres consecutivos de la línea de código)
   ¿Qué hace?     -> Verifica si ambos caracteres forman un operador compuesto de dos símbolos válido.
   ¿Qué retorna?  -> int (1 si forman operador doble válido, 0 si no lo es)
*/
int es_operador_doble_par(char a, char b) {
    const char *operadores_dobles[] = {"==", "!=", "<=", ">=", "++", "--", "&&", "||"};
    int total = 8;
    char par[3] = {a, b, '\0'};

    for (int i = 0; i < total; i++) {
        if (strcmp(par, operadores_dobles[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char *token (Palabra extraída de la línea de código)
   ¿Qué hace?     -> Compara el token contra un arreglo de palabras reservadas del lenguaje C.
   ¿Qué retorna?  -> int (1 si es palabra reservada, 0 si no lo es)
*/
int es_reservada(char *token) {
    const char *reservadas[] = {
        "int", "float", "char", "void", "if", "else", "while", "for",
        "return", "do", "switch", "case", "break", "continue", "struct", "const"
    };
    int total = 16;

    for (int i = 0; i < total; i++) {
        if (strcmp(token, reservadas[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char *token (Cadena extraída de la línea de código)
   ¿Qué hace?     -> Verifica si el token es un número entero, decimal, hexadecimal (0x/0X) o en notación científica.
   ¿Qué retorna?  -> int (1 si es un número válido, 0 si no lo es)
*/
int es_numero(char *token) {
    if (strlen(token) > 2 && token[0] == '0' && (token[1] == 'x' || token[1] == 'X')) {
        for (int i = 2; token[i] != '\0'; i++) {
            char c = token[i];
            int es_hex = (c >= '0' && c <= '9') ||
                         (c >= 'a' && c <= 'f') ||
                         (c >= 'A' && c <= 'F');
            if (!es_hex) {
                return 0;
            }
        }
        return 1;
    }

    int puntos = 0;
    int exponentes = 0;
    int digitos_base = 0;
    int digitos_exp = 0;
    int i = 0;

    while (token[i] != '\0') {
        char c = token[i];
        if (c == 'e' || c == 'E') {
            if (exponentes > 0 || digitos_base == 0) {
                return 0;
            }
            exponentes++;
            i++;
            if (token[i] == '+' || token[i] == '-') {
                i++;
            }
            if (token[i] == '\0') {
                return 0;
            }
            continue;
        }

        if (exponentes == 0) {
            if (c == '.') {
                puntos++;
                if (puntos > 1) return 0;
            } else if (c >= '0' && c <= '9') {
                digitos_base++;
            } else {
                return 0;
            }
        } else {
            if (c >= '0' && c <= '9') {
                digitos_exp++;
            } else {
                return 0;
            }
        }
        i++;
    }

    if (exponentes > 0 && digitos_exp == 0) {
        return 0;
    }

    return digitos_base > 0;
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
   ¿Qué entra?    -> char *token (Cadena extraída de la línea de código)
   ¿Qué hace?     -> Comprueba si el token es un operador simple/doble o delimitador reconocido.
   ¿Qué retorna?  -> int (1 si es operador o delimitador válido, 0 si no lo es)
*/
int es_operador(char *token) {
    const char *operadores_dobles[] = {"==", "!=", "<=", ">=", "++", "--", "&&", "||"};
    int total_dobles = 8;

    for (int i = 0; i < total_dobles; i++) {
        if (strcmp(token, operadores_dobles[i]) == 0) {
            return 1;
        }
    }

    if (strlen(token) != 1) {
        return 0;
    }

    const char simbolos[] = {'=', '+', '-', '*', '/', ';', ',', ':', '(', ')', '{', '}', '[', ']', '<', '>'};
    int total = 16;

    for (int i = 0; i < total; i++) {
        if (token[0] == simbolos[i]) {
            return 1;
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char *token (Cadena extraída de la línea de código)
   ¿Qué hace?     -> Verifica si el token inicia y termina con comillas dobles formando una cadena literal.
   ¿Qué retorna?  -> int (1 si es cadena válida entre comillas, 0 si no lo es)
*/
int es_cadena(char *token) {
    size_t len = strlen(token);
    if (len >= 2 && token[0] == '"' && token[len - 1] == '"') {
        return 1;
    }
    return 0;
}

/*
   ¿Qué entra?    -> char *token (Cadena extraída de la línea de código)
   ¿Qué hace?     -> Verifica si el token es un carácter literal simple ('a') o secuencia de escape válida ('\n', '\t', etc.).
   ¿Qué retorna?  -> int (1 si es carácter literal válido, 0 si no lo es)
*/
int es_caracter(char *token) {
    size_t len = strlen(token);
    if (len == 3 && token[0] == '\'' && token[2] == '\'' && token[1] != '\'' && token[1] != '\\') {
        return 1;
    }
    if (len == 4 && token[0] == '\'' && token[1] == '\\' && token[3] == '\'') {
        char esc = token[2];
        const char escapes[] = {'n', 't', 'r', '\\', '\'', '"', '0'};
        for (int i = 0; i < 7; i++) {
            if (esc == escapes[i]) {
                return 1;
            }
        }
    }
    return 0;
}

/*
   ¿Qué entra?    -> char *linea (Cadena de texto con una línea del archivo), int num_linea (Número de línea actual),
                     int *en_comentario_bloque (Bandera de estado para comentarios /* ... *\/),
                     int *c_res, int *c_num, int *c_id, int *c_op, int *c_cad, int *c_chr, int *c_com, int *c_err
   ¿Qué hace?     -> Ignora comentarios '//' y '/* ... *\/', atiende directivas '#', extrae literales, operadores y tokens.
   ¿Qué retorna?  -> void (No retorna ningún valor)
*/
void separar_tokens(char *linea, int num_linea, int *en_comentario_bloque,
                    int *c_res, int *c_num, int *c_id, int *c_op, int *c_cad, int *c_chr, int *c_com, int *c_err) {
    int i = 0;
    while (linea[i] != '\0') {
        if (*en_comentario_bloque) {
            if (linea[i] == '*' && linea[i + 1] == '/') {
                *en_comentario_bloque = 0;
                (*c_com)++;
                i += 2;
                continue;
            }
            i++;
            continue;
        }

        if (linea[i] == '/' && linea[i + 1] == '/') {
            (*c_com)++;
            break;
        }

        if (linea[i] == '/' && linea[i + 1] == '*') {
            *en_comentario_bloque = 1;
            i += 2;
            continue;
        }

        while (linea[i] == ' ' || linea[i] == '\t' || linea[i] == '\n' || linea[i] == '\r') {
            i++;
        }
        if (linea[i] == '\0') break;

        if (linea[i] == '#') {
            printf("[Linea %d] Directiva de preprocesador: %s", num_linea, &linea[i]);
            if (linea[i + 1] != '\0' && linea[strlen(linea) - 1] != '\n') {
                printf("\n");
            }
            break;
        }

        char token[256];
        int idx = 0;

        if (es_delimitador_aislado(linea[i])) {
            token[idx++] = linea[i++];
            token[idx] = '\0';
            printf("[Linea %d] Operador/Delimitador: %s\n", num_linea, token);
            (*c_op)++;
        } else if (es_caracter_operador(linea[i])) {
            if (linea[i + 1] != '\0' && es_operador_doble_par(linea[i], linea[i + 1])) {
                token[idx++] = linea[i++];
                token[idx++] = linea[i++];
                token[idx] = '\0';
                printf("[Linea %d] Operador/Delimitador: %s\n", num_linea, token);
                (*c_op)++;
            } else {
                token[idx++] = linea[i++];
                token[idx] = '\0';
                if (es_operador(token)) {
                    printf("[Linea %d] Operador/Delimitador: %s\n", num_linea, token);
                    (*c_op)++;
                } else {
                    printf("[Linea %d] Error lexico / token no reconocido: %s\n", num_linea, token);
                    (*c_err)++;
                }
            }
        } else if (linea[i] == '"') {
            token[idx++] = linea[i++];
            while (linea[i] != '\0' && linea[i] != '\n' && linea[i] != '\r') {
                if (linea[i] == '\\' && linea[i + 1] != '\0' && linea[i + 1] != '\n' && linea[i + 1] != '\r') {
                    token[idx++] = linea[i++];
                    token[idx++] = linea[i++];
                    continue;
                }
                token[idx++] = linea[i];
                if (linea[i] == '"') {
                    i++;
                    break;
                }
                i++;
            }
            token[idx] = '\0';

            if (es_cadena(token)) {
                printf("[Linea %d] Cadena: %s\n", num_linea, token);
                (*c_cad)++;
            } else {
                printf("[Linea %d] Error lexico / cadena sin cerrar: %s\n", num_linea, token);
                (*c_err)++;
            }
        } else if (linea[i] == '\'') {
            token[idx++] = linea[i++];
            while (linea[i] != '\0' && linea[i] != '\n' && linea[i] != '\r') {
                if (linea[i] == '\\' && linea[i + 1] != '\0' && linea[i + 1] != '\n' && linea[i + 1] != '\r') {
                    token[idx++] = linea[i++];
                    token[idx++] = linea[i++];
                    continue;
                }
                token[idx++] = linea[i];
                if (linea[i] == '\'') {
                    i++;
                    break;
                }
                i++;
            }
            token[idx] = '\0';

            if (es_caracter(token)) {
                printf("[Linea %d] Caracter: %s\n", num_linea, token);
                (*c_chr)++;
            } else {
                printf("[Linea %d] Error lexico / caracter invalido: %s\n", num_linea, token);
                (*c_err)++;
            }
        } else {
            while (linea[i] != '\0' && linea[i] != ' ' && linea[i] != '\t' &&
                   linea[i] != '\n' && linea[i] != '\r' && linea[i] != '"' && linea[i] != '\'' &&
                   !es_delimitador_aislado(linea[i]) && !es_caracter_operador(linea[i])) {
                if (linea[i] == '/' && (linea[i + 1] == '/' || linea[i + 1] == '*')) {
                    break;
                }
                token[idx++] = linea[i++];
            }
            token[idx] = '\0';

            if (strlen(token) == 0) continue;

            if (es_reservada(token)) {
                printf("[Linea %d] Palabra reservada: %s\n", num_linea, token);
                (*c_res)++;
            } else if (es_numero(token)) {
                printf("[Linea %d] Numero: %s\n", num_linea, token);
                (*c_num)++;
            } else if (es_identificador(token)) {
                printf("[Linea %d] Identificador: %s\n", num_linea, token);
                (*c_id)++;
            } else if (es_operador(token)) {
                printf("[Linea %d] Operador/Delimitador: %s\n", num_linea, token);
                (*c_op)++;
            } else {
                printf("[Linea %d] Error lexico / token no reconocido: %s\n", num_linea, token);
                (*c_err)++;
            }
        }
    }
}

/*
   ¿Qué entra?    -> int argc (Cantidad de argumentos), char *argv[] (Arreglo de argumentos de línea de comandos)
   ¿Qué hace?     -> Abre el archivo indicado o codigo.txt por defecto, procesa las líneas y muestra el resumen.
   ¿Qué retorna?  -> int (0 al terminar con éxito, 1 si hay error de apertura)
*/
int main(int argc, char *argv[]) {
    const char *archivo = (argc > 1) ? argv[1] : "codigo.txt";
    FILE *f = fopen(archivo, "r");
    char buffer[256];
    int num_linea = 0;
    int lineas_vacias = 0;
    int en_comentario_bloque = 0;
    int c_res = 0, c_num = 0, c_id = 0, c_op = 0, c_cad = 0, c_chr = 0, c_com = 0, c_err = 0;

    if (!f) {
        printf("Error al abrir %s\n", archivo);
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), f)) {
        num_linea++;
        if (es_linea_vacia(buffer)) {
            lineas_vacias++;
            continue;
        }
        separar_tokens(buffer, num_linea, &en_comentario_bloque,
                       &c_res, &c_num, &c_id, &c_op, &c_cad, &c_chr, &c_com, &c_err);
    }

    if (en_comentario_bloque) {
        printf("[Linea %d] Error lexico / comentario multilinea sin cerrar\n", num_linea);
        c_err++;
    }

    fclose(f);

    int total_tokens = c_res + c_num + c_id + c_op + c_cad + c_chr;

    printf("\n--- Resumen del analisis lexico (%s) ---\n", archivo);
    printf("Lineas procesadas: %d\n", num_linea);
    printf("Lineas vacias: %d\n", lineas_vacias);
    printf("Palabras reservadas: %d\n", c_res);
    printf("Numeros: %d\n", c_num);
    printf("Identificadores: %d\n", c_id);
    printf("Operadores/Delimitadores: %d\n", c_op);
    printf("Cadenas: %d\n", c_cad);
    printf("Caracteres: %d\n", c_chr);
    printf("Comentarios: %d\n", c_com);
    printf("Total de tokens validos: %d\n", total_tokens);
    printf("Errores lexicos: %d\n", c_err);

    return 0;
}
