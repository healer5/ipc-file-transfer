#include <boost/asio.hpp>
#include <iostream>
#include <fstream>

using boost::asio::ip::tcp;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: client <file>\n";
        return 1;
    }

    std::string filename = argv[1];

    try {
        std::ifstream file(filename, std::ios::binary);
        if (!file) throw std::runtime_error("Cannot open file");

        file.seekg(0, std::ios::end);
        uint64_t file_size = file.tellg();
        file.seekg(0);

        boost::asio::io_context io;
        tcp::socket socket(io);
        socket.connect(tcp::endpoint(boost::asio::ip::make_address("127.0.0.1"), 12345));

        uint32_t filename_size = static_cast<uint32_t>(filename.size());
        boost::asio::write(socket, boost::asio::buffer(&filename_size, sizeof(filename_size)));

        boost::asio::write(socket, boost::asio::buffer(filename));

        boost::asio::write(socket, boost::asio::buffer(&file_size, sizeof(file_size)));

        std::vector<char> buffer(4096);

        while (file) {
            file.read(buffer.data(), buffer.size());
            std::streamsize bytes = file.gcount();

            if (bytes > 0) {
                boost::asio::write(socket, boost::asio::buffer(buffer.data(), bytes));
            }
        }

        std::cout << "File sent successfully\n";

    } catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}