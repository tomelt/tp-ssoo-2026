#include "swap.h"

FILE* archivoSwap = NULL;
uint32_t cantidadBloques = 0;

void inicializar_swap() {
    archivoSwap = fopen(valoresSwap.swapFilePath, "w+b");

    if (archivoSwap == NULL) {
        perror("Error creando archivo swap");
        exit(EXIT_FAILURE);
    }

    fseek(archivoSwap, valoresSwap.swapFileSize - 1, SEEK_SET);
    fputc('\0', archivoSwap);
    fflush(archivoSwap);

    cantidadBloques = valoresSwap.swapFileSize / valoresSwap.blockSize;
}

void destruir_swap() {
    if (archivoSwap != NULL)
        fclose(archivoSwap);
}

bool escribir_bloque(uint32_t numeroBloque, void* datos) {
    if (numeroBloque >= cantidadBloques)
        return false;

    long offset = numeroBloque * valoresSwap.blockSize;

    fseek(archivoSwap, offset, SEEK_SET);

    size_t escritos = fwrite(datos,1,valoresSwap.blockSize,archivoSwap);

    fflush(archivoSwap);

    return escritos == valoresSwap.blockSize;
}

bool leer_bloque(uint32_t numeroBloque, void* destino) {

    if (numeroBloque >= cantidadBloques)
        return false;

    long offset = numeroBloque * valoresSwap.blockSize;

    fseek(archivoSwap, offset, SEEK_SET);

    size_t leidos = fread(destino,1,valoresSwap.blockSize,archivoSwap);

    return leidos == valoresSwap.blockSize;
}