typedef int TOKEN;

const char *Buffer(void);

TOKEN EsReservada(void);

char* tipoDeToken(TOKEN t);

TOKEN Scanner(void);

//agregamos un enum para mas expresividad en el codigo
typedef enum {
    TOKEN_ID = 4,
    TOKEN_CONSTANTE = 5,
    TOKEN_SUMA = 11,
    TOKEN_RESTA = 12,
    TOKEN_PARENIZQUIERDO = 6,
    TOKEN_PARENDERECHO = 7,
    TOKEN_COMA = 9,
    TOKEN_PUNTOYCOMA = 8,
    TOKEN_ASIGNACION = 10,
    TOKEN_FDT = 13,
    TOKEN_ERROR = -1,
    TOKEN_INICIO = 15, //valor arbitrario para la palabra reservada de inicio
    TOKEN_LEER = 16,
    TOKEN_FIN = 17,
    TOKEN_ESCRIBIR= 18
} TOKENS;



