#!/bin/bash

# 1. Limpiar archivos previos
rm -f private.pem public.pem original.dat cifrado.bin recuperado.dat crypter

# 2. Compilar el programa C++
echo "Compilando programa..."
g++ -o crypter crypter.cpp -lcrypto
if [ $? -ne 0 ]; then echo "Error de compilación"; exit 1; fi

# 3. Generar llaves RSA usando OpenSSL
echo "Generando llaves RSA de 2048 bits..."
openssl genrsa -out private.pem 2048 2>/dev/null
openssl rsa -in private.pem -pubout -out public.pem 2>/dev/null

# 4. Crear un archivo de prueba grande (10MB de basura aleatoria)
echo "Creando archivo de prueba (10MB)..."
dd if=/dev/urandom of=foto.jpg bs=1M count=10 2>/dev/null

# 5. Ejecutar Cifrado y Descifrado
echo "Iniciando proceso híbrido..."
./crypter

# 6. Verificar integridad
echo "------------------------------------"
echo "Verificando integridad de los datos:"
MD5_ORIGINAL=$(md5sum foto.jpg  | awk '{print $1}')
MD5_RECUPERADO=$(md5sum foto_recuperada.jpg | awk '{print $1}')

echo "MD5 Original:   $MD5_ORIGINAL"
echo "MD5 Recuperado: $MD5_RECUPERADO"

if [ "$MD5_ORIGINAL" == "$MD5_RECUPERADO" ]; then
    echo -e "\033[0;32mSUCCESS: Los archivos son idénticos.\033[0m"
else
    echo -e "\033[0;31mERROR: Los archivos NO coinciden.\033[0m"
fi
