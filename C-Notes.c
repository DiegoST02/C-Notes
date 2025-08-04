/* 
Alumno: Soriano Toledo Diego
Grupo: 1392
Fecha de creacion: 01 de diciembre de 2023
Fecha de modificacion: 05 de diciembre de 2023
Programa: Bloc de notas (archivos de texto) por medio de listas dobles y manejo de archivos, para el uso diario de anotaciones, pendientes, etcÃ©tera.
*/


//Se incluyen las directivas al preprocesador
#include<stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <windows.h>

//Constantes simbÃ³licas
#define TRUE 1
#define FALSE 0
#define EXTENSION ".txt"

//Se define la estructura de la nota de texto
typedef struct nodo {
    char nombreNota[50];
    char contenidoNota[500];
    char nombreAutor[20];
    //FILETIME fechaCreacion; //Estructura para la fecha de creacion en Windows
    
	struct nodo *anterior; //Apuntador que apunta a una estructura nodo
	struct nodo *siguiente; //Apuntador que apunta a una estructura nodo   struct nodo *liga; //Apuntador que apunta a una estructura nodo
} tipoNodo; 
 
typedef tipoNodo *pNodo; //Apuntador de nombre pNodo que apunta a un tipoNodo


/* 
Nombre: menuOpciones
Descripcion: Permitir desplegar el menu, asi como leer la opcion indicada por el usuario y retornarla.
Parametros: 
	void
Devuelve: 
    opcion: Un entero con la opcion indicada del usuario.
*/
int menuOpciones()
{
    int opcion;
    do
    {
        printf("\n******* BIENVENIDO AL BLOC DE NOTAS! ******\n\n");
        printf("\n QUE DESEA HACER HOY?\n\n");
        
        printf("1. CREAR NOTA AL INICIO\n"); //Crea final
        printf("2. CREAR NOTA AL FINAL\n"); //Crea final
        printf("3. VER NOTAS DE FORMA ITERATIVA\n"); //Recorre itetarivo
        printf("4. VER NOTAS DE FORMA RECURSIVA\n"); //Recorre recursivo
        printf("5. VER NOTAS DE FORMA ITERATIVA INVERSA\n"); //Recorre iterativo inverso 
        printf("6. VER NOTAS DE FORMA RECURSIVA INVERSA\n"); //Recorre recursivo inverso
        printf("7. AGREGAR NUEVA NOTA\n"); //Insertar final
        printf("8. ELIMINAR LA PRIMERA NOTA\n"); // Elimina primera
        printf("9. ELIMINAR LA ULTIMA NOTA\n"); // Elimina ultima
        printf("10. ELIMINAR NOTA\n"); //Elimina elemento
        printf("11. LEER NOTA\n"); //Lectura de una nota
        printf("12. EDITAR NOTA\n"); //Modificar contenido de una nota
        printf("13. BUSCAR NOTA\n"); //Buscar elemento
        printf("14. ORDENAMIENTO POR FECHA DE CREACION\n"); //Ordenar
        printf("15. ORDENAMIENTO POR NOMBRE\n"); //Ordenar
        printf("0. SALIR\n");

        printf ("\n\n Seleccione una opcion: ");
        scanf ("%d", &opcion);

    } while (!opcion && opcion!=0);

    return opcion;
}


/*
Nombre: leerNombre
Descripcion: Permitir la lectura del nombre de la nota de texto.
ParÃ¡metros: 
    p: Un apuntador p por referencia del tipo pNodo
Devuelve: 
    Void
*/
void leerDatos(pNodo * p)
{
    printf("Introduce el nombre de la nota de texto: ");
    scanf(" %[^\n]", (*p)->nombreNota);
    printf("Escrita por: ");
    scanf(" %[^\n]", (*p)->nombreAutor);
    printf("Ingrese el contenido de la nota: ");
    scanf(" %[^\n]", (*p)->contenidoNota);
    printf("\n");
}

/*
Nombre: crearArchivoTexto
DescripciÃ³n: Crear un archivo de texto.
ParÃ¡metros:
    p: Apuntador a la estructura tipoNodo.
Devuelve:
    void
*/
void crearNotasTexto(pNodo p) 
{
    FILE *notaTexto;
    
    strcat(p->nombreNota, EXTENSION);
    
    notaTexto = fopen(p->nombreNota, "w"); // Abre el archivo en modo escritura

    if (notaTexto == NULL) 
    {
        fprintf(stderr, "No se pudo abrir el archivo %s.\n", p->nombreNota);
        return;
    }

    // Escribe la informaciÃ³n en el archivo
    fprintf(notaTexto, "Titulo: \n");
    fprintf(notaTexto, "%s \n", p->nombreNota);
    fprintf(notaTexto, "------------------------------------\n");
    fprintf(notaTexto, "Autor: \n");
    fprintf(notaTexto, "%s \n",  p->nombreAutor);
    fprintf(notaTexto, "------------------------------------\n");
    fprintf(notaTexto, "Contenido: \n");
    fprintf(notaTexto, "%s \n", p->contenidoNota);

    fclose(notaTexto); // Cierra el archivo despuÃ©s de escribir
    
    /*
    HANDLE hFile = CreateFile(p->nombreNota, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile != INVALID_HANDLE_VALUE) 
    {
        GetFileTime(hFile, NULL, NULL, &p->fechaCreacion);
        CloseHandle(hFile);
    }*/
}

/* 
Nombre: creaInicio
Descripcion: Permitir crear una lista de notas de texto y agregar las notas por el inicio.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void creaInicio(pNodo *P)
{
	pNodo Q;
	int opc;
	
	system("cls");
    printf("\n\t\t\tCREAR NOTA AL INICIO\n");
    
    *P = (pNodo) malloc (sizeof(tipoNodo));
    leerDatos(P);
    crearNotasTexto(*P);
    
    (*P)->anterior=NULL;
    (*P)->siguiente=NULL;
    
    
    do {
    	    Q = (pNodo) malloc (sizeof(tipoNodo));
    	    leerDatos(&Q);
    	    crearNotasTexto(Q);
    	
            Q->siguiente=*P;
            Q->anterior=NULL;
            (*P)->anterior=Q;
        
            *P=Q;

            printf("\nDesea agregar otro elemento 0/1\n");
            scanf("%d", &opc);
    } while (opc == 1); 
}


/* 
Nombre: creaFinal
Descripcion: Permitir crear una lista de notas de texto y agregar las listas por el final.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void creaFinal (pNodo *P)
{
	pNodo Q, T;
	int opc;
	
	system("cls");
    printf("\n\t\t\tCREAR NOTA AL FINAL\n");
    
    *P = (pNodo) malloc (sizeof(tipoNodo));
    leerDatos(P);
    crearNotasTexto(*P);
    
    (*P)->siguiente=NULL;
    (*P)->anterior=NULL;
    T=*P;

	do {
        	Q = (pNodo) malloc (sizeof(tipoNodo));
        	leerDatos(&Q);
        	crearNotasTexto(Q);
        	
            Q->siguiente=NULL;
            Q->anterior= T;
            T->siguiente=Q;
            
            T=Q;
            
            printf("\nDesea agregar otro elemento  0/1\n");
            scanf("%d", &opc);
    } while (opc == 1); 
}


/* 
Nombre: recorreIterativo
Descripcion: Imprimir las notas de texto de una lista iterativamente.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void recorreIterativo (pNodo P)
{
    pNodo Q;
    Q = P;
    
    system("cls");
    printf("\n\t\tVER NOTAS DE FORMA ITERATIVA\n");
    
	do {
	        printf("%s ", Q->nombreNota);
		    Q=Q->siguiente;
	   } while (Q != NULL);
}

/* 
Nombre: recorreIterativoInv
Descripcion: Imprimir las notas de texto de una lista iterativamente.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void recorreIterativoInv (pNodo P)
{
	pNodo Q;
	
	Q=P;
	
    	system("cls");
        printf("\n\t\tVER NOTAS DE FORMA ITERATIVA INVERSA\n");
    	while (Q->siguiente != NULL)
    	{
    		Q=Q->siguiente;
    	}
    
    	
    	do {
    		    printf("%s ", Q->nombreNota);
    
    		    Q=Q->anterior;
    	} while (Q != NULL);
}

/* 
Nombre:  recorreRecursivo
Descripcion: Imprimir las notas de texto de una lista recursivamente.
Parametros: 
    P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void recorreRecursivo (pNodo P)
{
	if (P!=NULL)
	{
		printf("%s ", P->nombreNota);
		recorreRecursivo(P->siguiente);
	}
}

/* 
Nombre: recorreRecursivoInv
Descripcion: Imprimir las notas de texto de una lista recursivamente de forma inversa.
Parametros: 
    P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve: 
    void
*/
void recorrecursivoInv (pNodo P)
{
	if (P!=NULL)
	{
		recorrecursivoInv(P->siguiente);
		printf("%s ", P->nombreNota);
	}
}

/* 
Nombre: guardarInformacion
Descripcion: Guardar la informacion de las notas de texto en un archivo llamado datos_guardados
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void guardarInformacion(pNodo P) {
    pNodo Q;
    FILE *archivoGuardar = fopen("datos_guardados.txt", "w");

    if (archivoGuardar == NULL) 
    {
        fprintf(stderr, "No se pudo abrir el archivo para guardar la informaciÃ³n.\n");
        return;
    }
    
    Q = P;
    
    while (Q != NULL)
    {
        fprintf(archivoGuardar, "%s|%s|%s\n", Q->nombreNota, Q->nombreAutor, Q->contenidoNota);
        Q = Q->siguiente;
    }
    
    fclose(archivoGuardar);
}

/* 
Nombre: cargarInformacion
DescripciÃ³n: Carga la informaciÃ³n de las notas de texto desde el archivo "datos_guardados.txt" 
ParÃ¡metros: 
    P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void cargarInformacion(pNodo *P) {
    FILE *archivoCargar = fopen("datos_guardados.txt", "r");

    if (archivoCargar == NULL) 
    {
        //fprintf(stderr, "No se encontrÃ³ el archivo de datos guardados.\n");
        return;
    }

    while (!feof(archivoCargar)) 
    {
        pNodo Q = (pNodo)malloc(sizeof(tipoNodo));
        if (fscanf(archivoCargar, "%[^|]|%[^|]|%[^\n]\n", Q->nombreNota, Q->nombreAutor, Q->contenidoNota) != 3) 
        {
            free(Q);
            break; 
        }

        Q->anterior = NULL;
        Q->siguiente = *P;

        if (*P != NULL) 
        {
            (*P)->anterior = Q;
        }

        *P = Q;
    }

    fclose(archivoCargar);
}

/* 
Nombre: insertaFinal
Descripcion: Agregar una nota de texto al final de la lista.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void insertaFinal(pNodo P){
	
	system("cls");
    printf("\n\t\t\tAGREGAR NUEVA NOTA\n");
    
	pNodo Q, T;

	T=P;

	while (T->siguiente != NULL)
	{
        T=T->siguiente;
	}
    
    Q = (pNodo) malloc (sizeof(tipoNodo));
    leerDatos(&Q);
    crearNotasTexto(Q);
    
    Q->siguiente=NULL;
    Q->anterior=T;
    T->siguiente=Q;
    
    printf("\nLA NOTA SE HA AGREGADO CON EXITO\n");
    guardarInformacion(Q);
}


/* 
Nombre: eliminaPrimero
Descripcion: Eliminar la primera nota de texto de una lista.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo).
Devuelve:
    void
*/

void eliminaPrimero (pNodo *P){
	pNodo Q;
	system("cls");
    printf("\n\t\tELIMINAR LA PRIMERA NOTA\n");
	Q=*P;
	

    	if (Q->siguiente != NULL)
    	{
    		*P=Q->siguiente;
    		(*P)->anterior=NULL;
    	} 
    	else 
    	{
    		*P=NULL;
    	}
    	
    	remove(Q->nombreNota);
    	free(Q);
    	
    	printf("\nLA NOTA DE TEXTO HA SIDO ELIMINADA CON EXITO\n");
    	guardarInformacion(*P);
}

/* 
Nombre:  eliminaUltimo
Descripcion: Eliminar la ultima nota de texto de una lista.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void eliminaUltimo (pNodo *P){
	pNodo Q,T;
	system("cls");
    printf("\n\t\tELIMINAR LA ULTIMA NOTA\n");
    

    	if ((*P)->siguiente==NULL)
    	{
    		free(P);
    		*P=NULL;
    	} 
    	else 
    	{
    		Q=*P;
    		while (Q->siguiente != NULL)
    		{
    			T=Q;
    			Q=Q->siguiente;
    		}
    		T->siguiente=NULL;
    		
    		remove(Q->nombreNota);
    		free(Q);
    	}
    	printf("\nLA NOTA DE TEXTO HA SIDO ELIMINADA CON EXITO\n");
    	guardarInformacion(*P);
}


/* 
Nombre: eliminaX
Descripcion: Eliminar una nota de texto mediante una referencia de una lista.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void eliminaX (pNodo *P){
	pNodo Q, T;
	int BAND=TRUE;	
    char ref[50];

    system("cls");
    printf("\n\t\tELIMINAR NOTA\n");
    
	Q=*P;

    printf("\nIngresa la referencia: ");
    scanf(" %[^\n]", ref);
    strcat(ref, EXTENSION);
    	
    while (strcmp(ref, Q->nombreNota) != 0 && BAND == TRUE)
    {
        if (Q->siguiente != NULL)
        {
    		T=Q;
    		Q=Q->siguiente;
    	} else {
    			BAND=FALSE;
    		}
    }
    if (BAND==FALSE)
    {
    	    printf("El elemento no fue encontrado");
    }
    else 
    {
        remove(Q->nombreNota);
    	    
    	if (*P==Q)
    	{
    		*P=Q->siguiente;
    		(*P)->anterior= NULL;
    	} 
    	else 
    	{
    		T->siguiente=Q->siguiente;
    		(Q->siguiente)->anterior=T;
    	}
    	free(Q);
    }
        printf("\nLA NOTA DE TEXTO HA SIDO ELIMINADA CON EXITO\n");
    	guardarInformacion(*P);
}

/*
Nombre: leerNotaTexto
DescripciÃ³n: Lee el contenido de un archivo de texto con base en la referencia del archivo.
ParÃ¡metros:
    void
Devuelve:
    void
*/
void leerNotaTexto()
{
    FILE* notaTexto;
    char ref[50];
    char buffer[1000];
    
    system("cls");
    printf("\n\t\t\tLEER NOTA DE TEXTO\n");
    printf("Ingresa la referencia del archivo: ");
    scanf(" %[^\n]", ref);
    
    strcat(ref, EXTENSION);
    notaTexto = fopen(ref, "r");
    
    if(notaTexto == NULL)
    {
        printf("No es posible abrir %s para lectura.\n", ref);
    }
    else
    {
        while (fgets(buffer, sizeof(buffer), notaTexto) != NULL)
        {
	        printf("%s", buffer) ;
		} 
    }
    
    fclose(notaTexto);
}

/*
Nombre: editarContenido
DescripciÃ³n: Permite editar el contenido de una nota.
ParÃ¡metros:
    contenido: Contenido actual de la nota.
Devuelve:
    void
*/
void editarContenido(char *contenido) {
    printf("Contenido actual:\n%s\n", contenido);
    printf("Ingrese el nuevo contenido de la nota (presione Enter para dejarlo igual):\n");

    // Leer directamente el nuevo contenido
    getchar(); // Consumir el Enter anterior
    fgets(contenido, 500, stdin);

    // Eliminar el salto de lÃ­nea final, si estÃ¡ presente
    size_t longitud = strlen(contenido);
    if (longitud > 0 && contenido[longitud - 1] == '\n') {
        contenido[longitud - 1] = '\0';
    }
}

/* 
Nombre: modificarNota
DescripciÃ³n: Permitir modificar el contenido de una nota de texto mediante una referencia.
ParÃ¡metros: 
    P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void modificarNota(pNodo *P) {
    char ref[50];
    char nuevoContenido[500];

    system("cls");
    printf("\n\t\tEDITAR NOTA DE TEXTO\n");
    printf("Ingresa la referencia del archivo a modificar: ");
    scanf(" %[^\n]", ref);
    strcat(ref, EXTENSION);

    // Buscar la nota en la lista
    pNodo Q = *P;
    while (Q != NULL && strcmp(Q->nombreNota, ref) != 0) {
        Q = Q->siguiente;
    }

    if (Q == NULL) {
        printf("La nota no se encuentra en la lista.\n");
        return;
    }

    printf("Nombre del autor: %s\n", Q->nombreAutor);

    //printf("Contenido actual de la nota:\n%s\n", Q->contenidoNota);
    editarContenido(Q->contenidoNota); // Modificar el contenido de la nota

    // Guardar la informaciÃ³n en el archivo especÃ­fico
    FILE *notaTexto = fopen(ref, "w");
    if (notaTexto == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo %s para escritura.\n", ref);
        return;
    }

    fprintf(notaTexto, "Titulo: \n");
    fprintf(notaTexto, "%s \n", Q->nombreNota);
    fprintf(notaTexto, "------------------------------------\n");
    fprintf(notaTexto, "Autor: \n");
    fprintf(notaTexto, "%s \n", Q->nombreAutor);
    fprintf(notaTexto, "------------------------------------\n");
    fprintf(notaTexto, "Contenido: \n");
    fprintf(notaTexto, "%s \n", Q->contenidoNota);

    fclose(notaTexto);

    // Actualizar el archivo de datos_guardados
    guardarInformacion(*P);

    printf("La nota ha sido modificada exitosamente.\n");
}

/* 
Nombre: buscarRecursivo
Descripcion: Buscar una nota de texto en una lista de forma recursiva.
Parametros: 
	P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
	ref: Nota de texto a buscar
*/
void buscarRecursivo(pNodo P, char * ref){
    
	if(P != NULL)
	{
		if (strcmp(P->nombreNota, ref) == 0)
		{
			printf("La nota fue encontrada\n");
		}
		else
		{
			buscarRecursivo(P->siguiente, ref);
		}
	}
	else
	{
		printf("La nota no se encuentra en la lista\n");
	}
}

/* 
Nombre: ordenarNotasFecha
DescripciÃ³n: Ordenar las notas de texto en la lista con base a la fecha de creacion.
ParÃ¡metros: 
    P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void ordenarNotasFecha(pNodo *P)
{
    pNodo actual, siguiente;
    tipoNodo temp;
    
    system("cls");
    printf("\n\t\t\tORDENAMIENTO POR FECHA DE CREACION\n");
    /*
    if (*P == NULL)
        return;
    
    for (actual = *P; actual->siguiente != NULL; actual = actual->siguiente) 
    {
        for (siguiente = actual->siguiente; siguiente != NULL; siguiente = siguiente->siguiente) 
        {
            if (CompareFileTime(&actual->fechaCreacion, &siguiente->fechaCreacion) > 0) 
            {
                // Intercambiar nodos
                temp = *actual;
                *actual = *siguiente;
                *siguiente = temp;
            }
        }
    }

    guardarInformacion(*P);
    printf("\nSE HA ORDENADO EXITOSAMENTE\n"); */
    
}

/* 
Nombre: ordenarNotasNombre
DescripciÃ³n: Ordena las notas de texto en la lista con base al nombre de la nota.
ParÃ¡metros: 
    P: Apuntador al primer elemento de la lista (apuntador a una estructura tipoNodo). 
Devuelve:
    void
*/
void ordenarNotasNombre(pNodo *P) {
    pNodo nodoActual, nodoSiguiente, temp;
    int BAND;
    

    
    do {
        BAND = FALSE;
        nodoActual = *P;

        while (nodoActual->siguiente != NULL) {
            nodoSiguiente = nodoActual->siguiente;

            if (strcmp(nodoActual->nombreNota, nodoSiguiente->nombreNota) > 0) {
                // Intercambiar los nodos
                if (nodoActual == *P) {
                    // Si el nodo actual es el primero
                    nodoActual->siguiente = nodoSiguiente->siguiente;
                    nodoSiguiente->siguiente = nodoActual;
                    nodoActual->anterior = nodoSiguiente;
                    nodoSiguiente->anterior = NULL;
                    *P = nodoSiguiente;
                } else {
                    // Si el nodo actual no es el primero
                    nodoActual->anterior->siguiente = nodoSiguiente;
                    nodoSiguiente->anterior = nodoActual->anterior;
                    nodoActual->siguiente = nodoSiguiente->siguiente;
                    nodoSiguiente->siguiente = nodoActual;
                    nodoActual->anterior = nodoSiguiente;
                }

                temp = nodoActual;
                nodoActual = nodoSiguiente;
                nodoSiguiente = temp;

                BAND = TRUE;
            }

            nodoActual = nodoActual->siguiente;
        }
    } while (BAND);
    
    printf("\nEL ORDENAMIENTO HA SIDO EXITOSO\n");
    guardarInformacion(*P);
}


//Funcion principal main
int main(){
	pNodo P = NULL;
	int X;
	int op;
	char ref[20];
	
	cargarInformacion(&P);
	
	    do {
        op = menuOpciones();

        switch(op)
        {
            case 1:
                creaInicio(&P);
                break;

            case 2:
                creaFinal(&P);
                break;
            
            case 3:
                recorreIterativo(P);
                break;
                
            case 4:
                system("cls");
                printf("\n\t\tVER NOTAS DE FORMA RECURSIVA\n");
                recorreRecursivo(P);
                break;
            
            case 5:
                recorreIterativoInv(P);
                break;
            
            case 6:
                system("cls");
                printf("\n\t\tVER NOTAS DE FORMA RECURSIVA INVERSA\n");
                recorrecursivoInv(P);
                break;
            
            case 7:
                insertaFinal(P);
                break;
                
            case 8:
                eliminaPrimero(&P);
                break;

            case 9:
                eliminaUltimo(&P);
                break;
            
            case 10:
                eliminaX(&P);
                break;
            
            case 11:
                leerNotaTexto();
                break;
                
            case 12:
                modificarNota(&P);
                break;
                
            case 13:
                system("cls");
                printf("\n\t\tBUSCAR NOTA\n");
                printf("\nIngresa la referencia: ");
                scanf("%s", ref);
                strcat(ref, EXTENSION);
				buscarRecursivo(P, ref);
                break;
                
            case 14:
                ordenarNotasFecha(&P);
                break;
                
            case 15: 
                ordenarNotasNombre(&P);
                break;
            
            case 0:
                guardarInformacion(P);
                system("cls");
                printf("\nHa salido del bloc de notas.\n");
                break;

            default:
                if(op != 0)
                    printf("\nOpcion invalida. Ingrese otra opcion.\n");
                break;
        }
    } while(op != 0);
	
	return 0;
	
}
