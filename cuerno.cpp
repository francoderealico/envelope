// Example: Read first 100 bytes
std::ifstream file(filepath, std::ios::binary);
char buffer[100];
file.read(buffer, 100);
// Check JPEG magic bytes: FF D8 FF
if (buffer[0] == (char)0xFF && buffer[1] == (char)0xD8) {
    std::cout << "    Valid JPEG header confirmed." << std::endl;
}
