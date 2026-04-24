#include <iostream>
#include <string>
#include <stdexcept>

void connect_to_database() {
    // Internal configuration
    std::string db_host = "10.45.2.100"; 
    std::string db_user = "prod_admin";
    std::string db_pass = "SuperSecretPassword123";

    bool connection_failed = true; // Simulating a network failure

    if (connection_failed) {
        // VULNERABILITY: Packing sensitive credentials into the exception message
        throw std::runtime_error("Connection timed out to host " + db_host + 
                                 " using credentials: " + db_user + ":" + db_pass);
    }
}

int main() {
    try {
        connect_to_database();
        std::cout << "HTTP/1.1 200 OK\n";
        
    } catch (const std::exception& e) {
        // VULNERABILITY: Leaking the raw exception directly to the web client
        std::cout << "HTTP/1.1 500 Internal Server Error\n";
        std::cout << "Error Details: " << e.what() << "\n"; 
    }
    return 0;
}