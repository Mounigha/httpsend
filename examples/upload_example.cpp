#include <iostream>
#include <fstream>
#include <http_client.hpp>

void printUsage(const char* programName) {
    std::cout << "HTTP Send Library - File Upload Example\n";
    std::cout << "========================================\n\n";
    std::cout << "Usage:\n";
    std::cout << "  " << programName << " <file_path> [url]\n\n";
    std::cout << "Arguments:\n";
    std::cout << "  file_path    Path to the file to upload (required)\n";
    std::cout << "  url          Upload URL (optional, default: http://httpbin.org/post)\n\n";
    std::cout << "Examples:\n";
    std::cout << "  Windows:  " << programName << " ..\\2332_out.jpg\n";
    std::cout << "  Windows:  " << programName << " C:\\Users\\user\\photo.png http://httpbin.org/post\n";
    std::cout << "  Linux:    " << programName << " ../2332_out.jpg\n";
    std::cout << "  Linux:    " << programName << " /home/user/file.txt http://httpbin.org/post\n";
}

int main(int argc, char* argv[]) {
    // Check for help flag
    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
        printUsage(argv[0]);
        return 0;
    }

    // Check for command-line arguments
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    // Get file path from command line
    std::string filepath = argv[1];
    
    // Get URL from command line or use default
    std::string url = "http://httpbin.org/post";
    if (argc >= 3) {
        url = argv[2];
    }

    // Verify file exists
    std::ifstream file_check(filepath);
    if (!file_check.good()) {
        std::cerr << "ERROR: File not found or cannot be opened: " << filepath << "\n";
        std::cerr << "\nPlease check:\n";
        std::cerr << "  1. The file path is correct\n";
        std::cerr << "  2. The file exists\n";
        std::cerr << "  3. You have read permissions\n\n";
        std::cerr << "Use --help for usage information\n";
        return 1;
    }
    file_check.close();

    std::cout << "\nHTTP Send Library Example\n";
    std::cout << "========================\n\n";
    std::cout << "File:    " << filepath << std::endl;
    std::cout << "URL:     " << url << std::endl;
    std::cout << "Status:  Uploading...\n\n";

    // Create HTTP client
    httpsend::HttpClient client;

    // Upload the file
    auto response = client.uploadFile(url, filepath);

    // Check the response
    if (response.success) {
        std::cout << "========================================\n";
        std::cout << "[SUCCESS] Upload Successful!\n";
        std::cout << "========================================\n";
        std::cout << "HTTP Status Code: " << response.status_code << std::endl;
        std::cout << "Response URL:     " << response.url << std::endl;
        std::cout << "\nResponse Body (first 300 chars):\n";
        std::cout << response.raw_body.substr(0, 300);
        if (response.raw_body.length() > 300) {
            std::cout << "...\n";
        }
        std::cout << "\n";
        return 0;
    } else {
        std::cout << "========================================\n";
        std::cout << "[FAILED] Upload Failed!\n";
        std::cout << "========================================\n";
        std::cerr << "Error: " << response.error << std::endl;
        if (response.status_code > 0) {
            std::cerr << "HTTP Status Code: " << response.status_code << std::endl;
        }
        return 1;
    }
}