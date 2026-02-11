echo "Generando llaves RSA de 2048 bits..."
openssl genrsa -out ./data/private.pem 2048 2>/dev/null
openssl rsa -in ./data/private.pem -pubout -out ./data/public.pem 2>/dev/null
