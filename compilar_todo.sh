#!/bin/bash

# Le decimos a Bash que aborte el script inmediatamente si algún 'make' falla
set -e

BASE_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"

echo "🚀 Iniciando limpieza y compilación total del proyecto..."

# Definimos el orden estricto: utils va primero sí o sí
MODULOS=("utils" "kernel_memory" "swap" "kernel_scheduler" "cpu" "io" "memory_stick")

for MODULO in "${MODULOS[@]}"; do
    echo "========================================"
    echo "🔨 Compilando módulo: $MODULO"
    echo "========================================"
    
    # Navegamos a la carpeta del módulo
    cd "$BASE_DIR/$MODULO"
    
    # Limpiamos binarios viejos y volvemos a compilar
    make clean
    make
    
    echo "✅ $MODULO compilado correctamente."
    echo ""
done

echo "🎉 ¡Proceso finalizado con éxito! Todos los binarios están actualizados y listos para ejecutar."
