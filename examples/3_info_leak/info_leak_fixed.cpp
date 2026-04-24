#include <iostream>
#include <string>
#include <stdexcept>

void connect_to_database() {
    std::string db_host = "10.45.2.100"; 
    std::string db_user = "prod_admin";
    std::string db_pass = "SuperSecretPassword123";

    bool connection_failed = true;

    if (connection_failed) {
        // Log the sensitive details internally for the dev team
        std::cerr << "[CRITICAL LOG] DB Connection failed! Host: " << db_host 
                  << " | User: " << db_user << "\n";

        // Throw a safe, generic exception that contains zero sensitive data
        throw std::runtime_error("Service temporarily unavailable.");
    }
}

int main() {
    try {
        connect_to_database();
        std::cout << "HTTP/1.1 200 OK\n";
        
    } catch (const std::exception& e) {
        // Now, this is safe to print because e.what() has been sanitized at the source
        std::cout << "HTTP/1.1 500 Internal Server Error\n";
        std::cout << "Error: " << e.what() << "\n"; 
    }
    return 0;
}