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
    std::cout << "    File size: " << std::filesystem::file_size(filepath) << " bytes" << std::endl;
    std::cout << "    Last modified: " << std::filesystem::last_write_time(filepath) << std::endl;
    
    // Add your custom logic here, e.g.:
    // - Read file bytes
    // - Check for stego payloads
    // - Extract metadata
    // - Hash the file
    // FILE* f = fopen(filepath.c_str(), "rb"); /* your code */
    
    std::cout << "    [DONE]" << std::endl << std::endl;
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
                if (ext == ".jpg" || ext == ".jpeg" || 
                    ext == ".JPG" || ext == ".JPEG") {
                    
                    processJpegFile(filepath);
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
