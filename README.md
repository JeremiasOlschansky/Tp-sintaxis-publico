# SSL Micro Scanner

Scanner para el lenguaje Micro como está definido en el libro del profesor Muchnik de Sintaxis y Semántica de los Lenguajes

## Integrantes del grupo

| Nombre      | Apellido       | 
| ----------- |----------------|
| Francisco   | Bosi           |
| Lucas       | Seijas         | 
| Matias      | Hoz            | 
| Jeremias    | Olschansky     | 
| Tomas       | Cabrera Roman  | 
| Camila      | Mesa Acevedo   | 
| Ignacio     | de la Orden    |
| Gabriel     | Navarro        |
| Abel        | Vergara        |

## Fecha de Entrega: ```31/10/2024```

## Instrucciones para compilar
## Compilador
Para la resolución del tp, se instaló de manera sencilla [MinGW].
### ¿Qué es MinGW?
> MinGW (Minimalist GNU for Windows), anteriormente conocido como MinGW32, es una implementación de los compiladores GCC para la plataforma Win32, que permite migrar la capacidad de este compilador en entornos Windows. 
 ### 1. Instalar MinGW
Para proceder con la instalación, se debe ejecutar **como administrador** el `.exe` descargado. 

![Imagen](https://imgs.search.brave.com/jtttpYsrzt9FuF4f5WrYYOkDUl1TROsDW70hxaiv3S0/rs:fit:500:0:0/g:ce/aHR0cDovL3d3dy5j/b2RlYmluZC5jb20v/d3AtY29udGVudC91/cGxvYWRzLzIwMTYv/MTIvbWluZ3ctb24t/aW5zdGFsbGF0aW9u/LXNldHVwLWNvbXBs/ZXRlLWNsaWNrLWNv/bnRpbnVlLnBuZw)

Continuar hasta llegar a la pantalla de selección de componentes. Seleccionar
para instalar:
- Mingw32-base
- Mingw32-gcc-g++

![Imagen2](https://imgs.search.brave.com/W3rUn3iZAI1GZVNlWRuphcomk2Fbn9f-mdF5F4qaNFU/rs:fit:500:0:0/g:ce/aHR0cHM6Ly93d3cu/ZmRpLnVjbS5lcy9w/cm9mZXNvci9sdWlz/L2ZwL2RldnRvb2xz/L2NwcC9taW5ndy1p/bnN0YWxsMWIuanBn)
### 2. Añadir una Variable de Entorno

Para poder compilar C/C++ desde una terminal, se debe añadir una variable de entorno a Windows (en mi caso).
Esto se pude hacer de manera sencilla siguiendo [este video].


## Como correr el Makefile
#### Para compilar el archivo, es necesario dirigirnos a la carpeta "Scanner" y correr los siguientes comandos

## En sistemas Unix 

```Bash
make all
make test
```
    

## En sistemas **Windows**
```Bash
mingw32-make all
mingw32-make test
mingw32-make clean

```

## Diagrama de transición

<a href="https://ibb.co/RDP5SZv"><img src="https://i.ibb.co/crtmvMg/Untitled-Diagram-page-0001-2.jpg" alt="Untitled-Diagram-page-0001-2" border="0"></a>

## Qué cambios hicimos y por **qué**


### Cambios en el makefile:
****
    mmc:
        Cambiamos scanner.o por scanner.c para que se pueda compilar
        scanner.o -> scanner.c

    test:
        Cambiamos en los test ./mcc por mcc para su uso en windows
        Además, le cambiamos los .micro a las pruebas para volverlas archivos de texto
        test.error-lex.micro -> test_error
        test.ok.micr -> test_ok

    clean:
        modificamos el clean para su funcionamiento en un SO Windows

### Cambios en main.c:
    Agregamos la función "tipoDeToken" para poder mostrar por pantalla de la siguiente manera
    token <- tipoToken

### Cambios en scanner.c:
    Incluimos a "<string.h>" para poder usar la función "strcmp" para la identificacion de las palabras reservadas

    Agregamos las variables para poder identificar linea del error en cuestion:
        _linea

    Completamos las funciones:
        -LimpiarBuffer 
            Retorna la posición del buffer a 0
            Vacía el buffer, reemplazando su contenido por \0
        -AgregarCaracter
            Verificamos si hay espacio en el buffer en caso de que si se agrega el caracter al mismo
        -EsReservada
            Chequea si el contenido del buffer de tipo CHARACTER es o no palabra reservada
        -Transicion
            Agregamos la tabla de transicion para que muestre el resultado esperado  

    Creamos las funciones:
        -tipoDeToken
            identifica los tipos de tokens para mostrarlos correctamente en pantalla
        -ReportarError
            Busca la posicion del error y la muestra por pantalla

    Scanner:
        Reemplazamos las respuestas por sus equivalentes en un enum "TOKENS" que se encuentre en scanner.h

        Creamos un estado "14" para manejar los errores


### Cambios en scanner.h:
    Se agregaron:
        1 enum "TOKENS"
        1 funcion "tipoDeToken"

### Cambios de nombres de archivos:
    Se cambió los nombres de los archivos de los test de:
    test.error-lex.micro -> test_error
    test.ok.micr -> test_ok 

## IMPORTANTE
**El código proporcionado NO FUNCIONA en caso de agregar el caracter 'ñ' o 'Ñ'**,
las mismas las tomamos como caracter desconocido
```Bash
scanner.c:71:40: warning: multi-character character constant [-Wmultichar]
    if (isalpha(simbolo) || simbolo == 'Ã±' || simbolo == 'Ã'')
```

## Resultados obtenidos
```Bash
    mmc < test_ok
    inicio <- PALABRA RESERVADA
    leer <- PALABRA RESERVADA
    ( <- PARENTESIS IZQUIERDO
    a <- IDENTIFICADOR
    ) <- PARENTESIS DERECHO
    ; <- PUNTO Y COMA
    bb <- IDENTIFICADOR
    := <- OPERADOR DE ASIGNACION
    a <- IDENTIFICADOR
    + <- OPERADOR SUMA
    3 <- CONSTANTE
    ; <- PUNTO Y COMA
    cc <- IDENTIFICADOR
    := <- OPERADOR DE ASIGNACION
    bb <- IDENTIFICADOR
    + <- OPERADOR SUMA
    31 <- CONSTANTE
    ; <- PUNTO Y COMA
    dd <- IDENTIFICADOR
    := <- OPERADOR DE ASIGNACION
    321 <- CONSTANTE
    + <- OPERADOR SUMA
    432 <- CONSTANTE
    ; <- PUNTO Y COMA
    escribir <- PALABRA RESERVADA
    ( <- PARENTESIS IZQUIERDO
    cc <- IDENTIFICADOR
    , <- COMA
    dd <- IDENTIFICADOR
    ) <- PARENTESIS DERECHO
    ; <- PUNTO Y COMA
    fin <- PALABRA RESERVADA


    mmc < test_error
    1 <- CONSTANTE
    nicio <- IDENTIFICADOR
    le <- IDENTIFICADOR
    Error: Entrada no valida en linea 2
    _ <- ERROR
    er <- IDENTIFICADOR
    ( <- PARENTESIS IZQUIERDO
    a <- IDENTIFICADOR
    ) <- PARENTESIS DERECHO
    ; <- PUNTO Y COMA
    Error: Entrada no valida en linea 3
    @ <- ERROR
    := <- OPERADOR DE ASIGNACION
    a <- IDENTIFICADOR
    + <- OPERADOR SUMA
    3 <- CONSTANTE
    ; <- PUNTO Y COMA
    escribir <- PALABRA RESERVADA
    ( <- PARENTESIS IZQUIERDO
    a <- IDENTIFICADOR
    , <- COMA
    dd <- IDENTIFICADOR
    ) <- PARENTESIS DERECHO
    ; <- PUNTO Y COMA
    f <- IDENTIFICADOR
    Error: Entrada no valida en linea 5
    " <- ERROR
    n <- IDENTIFICADOR
```
Definimos la gramática léxica de la siguiente manera, permitiendo que el nivel léxico reconozca que '1' es una constante válida e "nicio" es un identificador válido.
En la siguiente etapa, el analizador sintáctico debería detectar una construcción <constante <identificador que no podría interpretar, por lo tanto, esta sería descartada. Así, los resultados serían los siguientes:
### Antes
```Bash
    Error: Entrada no valida en linea 1
    1->1nicio
```
### Ahora

```Bash
    1 <- CONSTANTE
    nicio <- IDENTIFICADOR
```


[Mingw]: (http://sourceforge.net/projects/mingw/)
[este video]: (https://www.youtube.com/watch?v=GEZLjRSY_m8&t=180s)
