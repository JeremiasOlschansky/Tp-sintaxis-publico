#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "scanner.h"

#define TAMANIO_BUFFER 20

typedef int ESTADO;

char _buffer[TAMANIO_BUFFER+1];
int  _pos = 0;


int _linea = 1;    // Contador de líneas para ubicar erorres

void LimpiarBuffer(void) {
    _pos = 0; // reinicio la posicion del buffer
    memset(_buffer, '\0', sizeof(_buffer)); 
}

void AgregarCaracter(int caracter) {
    if (_pos < TAMANIO_BUFFER){ 
        _buffer[_pos++] = caracter;
    }
}

const char *Buffer(void) {
    _buffer[_pos] = '\0';
    return _buffer;
}

char* tipoDeToken(TOKEN t){
    if (t == TOKEN_INICIO || t == TOKEN_ESCRIBIR || t == TOKEN_LEER || t == TOKEN_FIN) {
        return "PALABRA RESERVADA";
    } else if (t == TOKEN_ID) {
        return "IDENTIFICADOR";
    } else if (t == TOKEN_CONSTANTE) {
        return "CONSTANTE";
    } else if (t == TOKEN_SUMA) {
        return "OPERADOR SUMA";
    } else if (t == TOKEN_RESTA) {
        return "OPERADOR RESTA";
    } else if (t == TOKEN_PARENIZQUIERDO) {
        return "PARENTESIS IZQUIERDO";
    } else if (t == TOKEN_PARENDERECHO) {
        return "PARENTESIS DERECHO";
    } else if (t == TOKEN_COMA) {
        return "COMA";
    } else if (t == TOKEN_PUNTOYCOMA) {
        return "PUNTO Y COMA";
    } else if (t == TOKEN_ASIGNACION) {
        return "OPERADOR DE ASIGNACION";
    } else if (t == TOKEN_ERROR) {
        return "ERROR";
    }
}


TOKEN EsReservada(void) { 
    if (strcmp(_buffer, "inicio") == 0) return TOKEN_INICIO;
    if (strcmp(_buffer, "escribir") == 0) return TOKEN_ESCRIBIR;
    if (strcmp(_buffer, "leer") == 0) return TOKEN_LEER;
    if (strcmp(_buffer, "fin") == 0) return TOKEN_FIN;   
    return TOKEN_ID;
}


int ObtenerColumna(int simbolo) {
    if (isalpha(simbolo)) { // No reconoce 'ñ' ni 'Ñ'
        return 0;
    } else if (isdigit(simbolo)) {
        return 1;
    } else if (simbolo == '+') {
        return 2;
    } else if (simbolo == '-') {
        return 3;
    } else if (simbolo == '(') {
        return 4;
    } else if (simbolo == ')') {
        return 5;
    } else if (simbolo == ',') {
        return 6;
    } else if (simbolo == ';') {
        return 7;
    } else if (simbolo == ':') {
        return 8;
    } else if (simbolo == '=') {
        return 9;
    } else if (simbolo == -1) {
        return 10;
    } else if (isspace(simbolo)) {
        return 11;
    }   

    return 12;
}


ESTADO Transicion(ESTADO estado, int simbolo) {
    static ESTADO TT[16][14] = {


  /*      L   D   +   -   (   )   ,   ;   :   =  fdt  sp otro
      ------------------------------------------------------  */
        { 1,  3,  5,  6,  7,  8,  9, 10, 11, 14, 13,  0, 14},     // Estado 0- inicial 
        { 1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2, 2},     // Estado 1 identificadores
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 2+ aceptacion identificadores 
        { 4,  3,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4, 4},     // Estado 3 numeros
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 4+ aceptacion numeros 
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 5+ aceptacion suma
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 6+ aceptacion resta
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 7+ aceptacion parenizq
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 8+ aceptacion parender
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 9+ aceptacion coma
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 10+ aceptacion punto y coma
        {99, 99, 99, 99, 99, 99 ,99, 99, 99, 12, 99, 99, 99},     // Estado 11 :
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 12+ aceptacion asignacion
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 13+ aceptacion fdt
        {15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15},     // Estado 14 entradas no validas
        {99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99},     // Estado 15+ estado aceptacion entradas no validas
                                                                  // Estado 99 (relleno)
    };

    int columna = ObtenerColumna(simbolo);
    return TT[estado][columna];
}

void ReportarError(const char *mensaje){
    printf("Error: %s en linea %d\n", mensaje, _linea);
}

TOKEN Scanner(void) {
    TOKEN token = 0;
    int c, pos = 0; 
    ESTADO estado = 0; 
    LimpiarBuffer();

    while (c=getchar()) {
        //para el error
        if(c == '\n'){ 
            _linea++;
            continue;
        }


        estado = Transicion(estado, c); 
        switch (estado) {
            case 1:
            case 3:
                AgregarCaracter(c);
                break;
            case 2:
                ungetc(c, stdin);
                token = EsReservada();
                return token;
            case 4:
                ungetc(c, stdin);
                return TOKEN_CONSTANTE; /* CONSTANTE */
            case 5:
                AgregarCaracter(c);
                return TOKEN_SUMA; /* SUMA */
            case 6:
                AgregarCaracter(c);
                return TOKEN_RESTA; /* RESTA */
            case 7:
                AgregarCaracter(c);
                return TOKEN_PARENIZQUIERDO;  /* PARENIZQUIERDO */
            case 8:
                AgregarCaracter(c);
                return TOKEN_PARENDERECHO;  /* PARENDERECHO */
            case 9:
                AgregarCaracter(c);
                return TOKEN_COMA;  /* COMA */
            case 10:
                AgregarCaracter(c);
                return TOKEN_PUNTOYCOMA;  /* PUNTOYCOMA */
            case 11:
                AgregarCaracter(c);
                break;
            case 12:
                AgregarCaracter(c);
                return TOKEN_ASIGNACION; /* ASIGNACION ":="*/
            case 13:
                return TOKEN_FDT; /* FDT */
            case 14:    /*Manejo de Errores*/
                AgregarCaracter(c);
                break; 
            case 15: 
                ungetc(c, stdin);
                ReportarError("Entrada no valida");
                return TOKEN_ERROR; /* ERROR */ 
        }

    }

}
