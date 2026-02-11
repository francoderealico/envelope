#include <openssl/evp.h>
#include <openssl/pem.h>

#include <vector>
#include <fstream>



#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <iomanip>

namespace fs = std::filesystem;

// Custom function that processes each JPEG file
// You can modify this to do whatever you want (e.g., exiftool analysis, steganography check, etc.)
void processJpegFile(const std::string& filepath) {
    std::cout << "[+] Processing JPEG: " << filepath << std::endl;
    
    // Example actions:
   // std::cout << "    File size: " << std::filesystem::file_size(filepath) << " bytes" << std::endl;
   // std::cout << "    Last modified: " << std::filesystem::last_write_time(filepath) << std::endl;
    
    // Add your custom logic here, e.g.:
    // - Read file bytes
    // - Check for stego payloads
    // - Extract metadata
    // - Hash the file
    // FILE* f = fopen(filepath.c_str(), "rb"); /* your code */
    
    std::cout << "    [DONE]" << std::endl << std::endl;
}

// Función para Cifrar (Seal)
bool encrypt_hybrid(const std::string& in_file, const std::string& out_file, const std::string& pub_key_path) {
    // 1. Cargar Llave Pública RSA
    FILE* fp = fopen(pub_key_path.c_str(), "r");
    EVP_PKEY* pubKey = PEM_read_PUBKEY(fp, NULL, NULL, NULL);
    fclose(fp);

    // 2. Preparar Contexto y Variables
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    unsigned char* ek = (unsigned char*)malloc(EVP_PKEY_size(pubKey)); // Clave AES cifrada
    int eklen;
    unsigned char iv[EVP_MAX_IV_LENGTH];

    // Inicializar el sobre (Genera clave AES-256 interna)
    if (!EVP_SealInit(ctx, EVP_aes_256_cbc(), &ek, &eklen, iv, &pubKey, 1)) return false;

    // 3. Escribir metadatos necesarios para descifrar: eklen, ek e iv
    std::ofstream out(out_file, std::ios::binary);
    out.write((char*)&eklen, sizeof(int));
    out.write((char*)ek, eklen);
    out.write((char*)iv, EVP_MAX_IV_LENGTH);

    // 4. Cifrado del contenido por bloques
    std::ifstream in(in_file, std::ios::binary);
    unsigned char in_buf[4096], out_buf[4096 + EVP_MAX_BLOCK_LENGTH];
    int outlen;

    while (in.read((char*)in_buf, sizeof(in_buf)) || in.gcount() > 0) {
        EVP_SealUpdate(ctx, out_buf, &outlen, in_buf, in.gcount());
        out.write((char*)out_buf, outlen);
    }

    EVP_SealFinal(ctx, out_buf, &outlen);
    out.write((char*)out_buf, outlen);

    // Limpieza
    EVP_CIPHER_CTX_free(ctx);
    free(ek);
    return true;
}

// Función para Descifrar (Open)
bool decrypt_hybrid(const std::string& in_file, const std::string& out_file, const std::string& priv_key_path) {
    // 1. Cargar Llave Privada RSA
    FILE* fp = fopen(priv_key_path.c_str(), "r");
    EVP_PKEY* privKey = PEM_read_PrivateKey(fp, NULL, NULL, NULL);
    fclose(fp);

    // 2. Leer metadatos del archivo cifrado
    std::ifstream in(in_file, std::ios::binary);
    int eklen;
    in.read((char*)&eklen, sizeof(int));
    std::vector<unsigned char> ek(eklen);
    in.read((char*)ek.data(), eklen);
    unsigned char iv[EVP_MAX_IV_LENGTH];
    in.read((char*)iv, EVP_MAX_IV_LENGTH);

    // 3. Abrir el sobre (Descifra la clave AES con la RSA Privada)
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!EVP_OpenInit(ctx, EVP_aes_256_cbc(), ek.data(), eklen, iv, privKey)) return false;

    // 4. Descifrar contenido
    std::ofstream out(out_file, std::ios::binary);
    unsigned char in_buf[4096], out_buf[4096 + EVP_MAX_BLOCK_LENGTH];
    int outlen;

    while (in.read((char*)in_buf, sizeof(in_buf)) || in.gcount() > 0) {
        EVP_OpenUpdate(ctx, out_buf, &outlen, in_buf, in.gcount());
        out.write((char*)out_buf, outlen);
    }

    EVP_OpenFinal(ctx, out_buf, &outlen);
    out.write((char*)out_buf, outlen);

    EVP_CIPHER_CTX_free(ctx);
    return true;
}



int main(int argc, char* argv[]) {
    std::string startDir = ".";
    
    if (argc > 1) {
        startDir = argv[1];  // Optional: specify start directory
    }
    
    if (!std::filesystem::exists(startDir)) {
        std::cerr << "[-] Error: Directory '" << startDir << "' does not exist." << std::endl;
        return 1;
    }
    
    std::cout << "[*] Scanning directory: " << std::filesystem::absolute(startDir) << std::endl;
    std::cout << "[*] Looking for .jpg and .jpeg files..." << std::endl;
    
    int fileCount = 0;
    
    try {
        // Recursive directory traversal
        for (const auto& entry : std::filesystem::recursive_directory_iterator(startDir)) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                std::string filepath = entry.path().string();
                
                // Case-insensitive check for JPEG extensions
                std::string ext = entry.path().extension().string();
                if (ext == ".jpgc" || ext == ".jpegc" || 
                    ext == ".JPGc" || ext == ".JPEGc") {
                        std::string nuevopath = filepath;
                         std::string borrarpath = filepath;
                        nuevopath.erase(filepath.length() - 1);
                    //processJpegFile(filepath);
                    decrypt_hybrid(filepath, nuevopath,  "./private.pem");
                        // 1. Cargar Llave Pública RSA
                        const char* nombrearchivo = borrarpath.c_str();

                        if (remove(nombrearchivo) == 0) {
                            std::cout << "Archivo eliminado exitosamente." << std::endl;
                        } else {
                            perror("Error al eliminar el archivo");
                        }  
                    fileCount++;
                }
            }
        }
    } catch (const std::filesystem::filesystem_error& ex) {
        std::cerr << "[-] Filesystem error: " << ex.what() << std::endl;
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "[-] Unexpected error: " << ex.what() << std::endl;
        return 1;
    }
    
    std::cout << "[+] Scan complete. Processed " << fileCount << " JPEG files." << std::endl;
    return 0;
}
