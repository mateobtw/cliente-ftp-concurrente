/* conexion.c - conexión TCP a un servidor y salida con mensaje de error */

#include <netdb.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/* Muestra un mensaje de error con formato y termina el programa. */
int errexit(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    exit(1);
}

/*
 * Abre una conexión TCP hacia host:service (nombre o número de puerto).
 * Usa IPv4 porque el cliente negocia los datos con PASV y PORT.
 * Devuelve el socket conectado, o -1 si no se pudo conectar.
 */
int connectTCP(const char *host, const char *service)
{
    struct addrinfo pistas, *lista, *dir;
    int s = -1;

    memset(&pistas, 0, sizeof(pistas));
    pistas.ai_family = AF_INET;
    pistas.ai_socktype = SOCK_STREAM;

    int error = getaddrinfo(host, service, &pistas, &lista);
    if (error != 0) {
        fprintf(stderr, "No se pudo resolver %s:%s: %s\n", host, service,
                gai_strerror(error));
        return -1;
    }

    for (dir = lista; dir != NULL; dir = dir->ai_next) {
        s = socket(dir->ai_family, dir->ai_socktype, dir->ai_protocol);
        if (s < 0)
            continue;
        if (connect(s, dir->ai_addr, dir->ai_addrlen) == 0)
            break;
        close(s);
        s = -1;
    }

    freeaddrinfo(lista);
    return s;
}
