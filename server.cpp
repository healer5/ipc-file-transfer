#include <boost/asio.hpp>
#include <iostream>
#include <fstream>

using boost::asio::ip::tcp;

int main() {
    try {
        boost::asio::io_context io;

        tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 12345));
        std::cout << "Server started on port 12345...\n";

        tcp::socket socket(io);
        acceptor.accept(socket);

        std::cout << "Client connected\n";

        uint32_t filename_size;
        boost::asio::read(socket, boost::asio::buffer(&filename_size, sizeof(filename_size)));

        std::vector<char> filename_buf(filename_size);
        boost::asio::read(socket, boost::asio::buffer(filename_buf));
        std::string filename(filename_buf.begin(), filename_buf.end());

        uint64_t file_size;
        boost::asio::read(socket, boost::asio::buffer(&file_size, sizeof(file_size)));

        std::ofstream out("received_" + filename, std::ios::binary);
        if (!out) throw std::runtime_error("Cannot open output file");

        std::vector<char> buffer(4096);
        uint64_t total_read = 0;

        while (total_read < file_size) {
            size_t to_read = std::min<uint64_t>(buffer.size(), file_size - total_read);
            size_t len = socket.read_some(boost::asio::buffer(buffer.data(), to_read));

            out.write(buffer.data(), len);
            total_read += len;
        }

        std::cout << "File received successfully\n";

    } catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}