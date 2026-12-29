# Cliente FTP concurrente en C

Cliente de FTP para Linux escrito en C con sockets y procesos, según el RFC 959. Sube y baja archivos en segundo plano: mientras una transferencia corre, la terminal sigue libre para otros comandos.

Lo hice para la materia Sistemas Distribuidos de la Escuela Politécnica Nacional.

## Cómo funciona

- **Una transferencia, un proceso:** cada `RETR` o `STOR` se ejecuta en un proceso hijo creado con `fork`, que abre su propia conexión de control, inicia sesión y negocia su canal de datos.
- **Modo pasivo y activo:** se elige con `MODE PASV` o `MODE PORT`, y se puede cambiar entre una transferencia y otra.
- **Sin procesos zombis acumulados:** el proceso padre recoge a los hijos terminados con `waitpid` y `WNOHANG`, sin bloquearse.

La transferencia usa a propósito un buffer de 128 bytes y una pausa corta, para que dos descargas simultáneas se puedan observar aun en `localhost`.

## Compilar

Necesitas Linux, `gcc` y `make`.

```bash
make CumbalM-clienteFTP
```

`make` sin argumentos crea además dos archivos de prueba de 5 MB.

## Usar

```bash
./CumbalM-clienteFTP localhost
```

El segundo argumento es el puerto, si no es el 21: `./CumbalM-clienteFTP 127.0.0.1 2121`.

| Comando | Qué hace |
|---|---|
| `LIST`, `PWD`, `CWD <dir>` | Ver archivos y moverse por el servidor |
| `MKD <dir>`, `RMD <dir>`, `DELE <archivo>` | Crear y eliminar |
| `STOR <archivo>` | Subir en segundo plano |
| `RETR <archivo>` | Descargar en segundo plano |
| `MODE PASV` o `MODE PORT` | Elegir el modo de datos |
| `QUIT` | Salir |

## Ver la concurrencia

Con un servidor local como `vsftpd`, que necesita `write_enable=YES` para aceptar subidas:

```text
ftp> MODE PASV
ftp> STOR archivo_cliente.bin
ftp> MODE PORT
ftp> RETR archivo_server.bin
```

En otra terminal, `ps aux | grep CumbalM` muestra tres procesos: el principal y uno por cada transferencia.

## Archivos

- `CumbalM-clienteFTP.c`: comandos, modos de datos y transferencias.
- `conexion.c`: conexión TCP con el servidor.
